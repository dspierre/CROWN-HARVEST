#include "MoteurJeu.h"

#include <algorithm>
#include <cmath>
#include <vector>

#include "BuildingData.h"
#include "EnemyBalance.h"
#include "TowerPlacementRule.h"
#include "raymath.h"
#include "SpellGameController.h"

namespace {

class FreeTowerPlacementRule final : public TowerPlacementRule {
public:
    [[nodiscard]] bool AllowsFreePlacement() const override {
        return true;
    }
};

TowerType MapBuildingToTowerType(BuildingType bType) {
    switch (bType) {
        case BuildingType::TOUR_DEFENSE:
            return TowerType::ARCHER;
        case BuildingType::TOURS_ARCANE:
            return TowerType::ARCANE;
        default:
            return TowerType::NONE;
    }
}

void UpdateEnemiesOnPath(float dt,
                        std::vector<Enemy>& enemies,
                        const std::vector<Vector2>& waypoints,
                        int& lives,
                        int& gold) {
    if (waypoints.empty()) {
        return;
    }

    for (auto& enemy : enemies) {
        if (!enemy.active || enemy.health <= 0.0f) {
            continue;
        }

        const int targetIdx = std::clamp(enemy.waypointIndex + 1,
                                         0,
                                         static_cast<int>(waypoints.size()) - 1);
        const Vector2 targetPos = waypoints[targetIdx];
        const Vector2 toTarget = Vector2Subtract(targetPos, enemy.position);
        const float dist = Vector2Length(toTarget);
        const float mult = (enemy.speedMultiplier > 0.0f) ? enemy.speedMultiplier : 1.0f;
        const float moveDist = enemy.speed * mult * dt;

        if (dist <= moveDist || dist < 0.001f) {
            enemy.position = targetPos;
            enemy.waypointIndex = targetIdx;
            enemy.currentWaypointIndex = targetIdx;

            if (targetIdx >= static_cast<int>(waypoints.size()) - 1) {
                enemy.active = false;
                lives = std::max(0, lives - 1);
            }
        } else {
            const Vector2 dir = Vector2Scale(toTarget, 1.0f / dist);
            enemy.position = Vector2Add(enemy.position, Vector2Scale(dir, moveDist));
        }
    }

    for (auto& enemy : enemies) {
        if (!enemy.active && enemy.health <= 0.0f) {
            const EnemyBaseStats stats = GetEnemyBaseStats(enemy.type);
            gold += std::max(5, stats.waveGoldReward);
            enemy.health = -1.0f;
        }
    }

    enemies.erase(
        std::remove_if(enemies.begin(),
                       enemies.end(),
                       [](const Enemy& e) { return !e.active; }),
        enemies.end()
    );
}

void DrawEnemiesOnPath(const std::vector<Enemy>& enemies) {
    for (const auto& enemy : enemies) {
        if (!enemy.active || enemy.health <= 0.0f) {
            continue;
        }
        const float r = (enemy.radius > 0.0f) ? enemy.radius : 14.0f;
        const Color c = (enemy.color.a > 0) ? enemy.color : RED;
        DrawCircleV(enemy.position, r, c);
        DrawCircleLines(static_cast<int>(enemy.position.x),
                        static_cast<int>(enemy.position.y),
                        r,
                        BLACK);

        if (enemy.maxHealth > 0.0f) {
            constexpr float bh = 4.0f;
            const float ratio = std::clamp(enemy.health / enemy.maxHealth, 0.0f, 1.0f);
            const float bw = r * 2.0f;
            const float bx = enemy.position.x - r;
            const float by = enemy.position.y - r - 8.0f;
            DrawRectangleRec({bx, by, bw, bh}, DARKGRAY);
            DrawRectangleRec({bx, by, bw * ratio, bh}, GREEN);
        }
    }
}

} // namespace

MoteurJeu::MoteurJeu()
    : rangerInterfaceManager(screenWidth, screenHeight),
      cavalryInterfaceManager(screenWidth, screenHeight),
      techShop(screenWidth, screenHeight, &techTree),
      techTreeView(screenWidth, screenHeight, &techTree),
      env(screenWidth, screenHeight),
      hud(screenWidth, screenHeight) {}

MoteurJeu::~MoteurJeu() {
    Liberer();
}

void MoteurJeu::Initialiser() {
    InitWindow(screenWidth, screenHeight, "Tower Defense");
    SetTargetFPS(60);

    env.Resize(screenWidth, screenHeight);
    env.RebuildStaticLayer();
    levelManager.LoadLevel(1);
    gold = std::max(gold, 300);
    towerManager.ClearTowers();
    buildingSystem.Clear();
    wavesStarted = false;
}

void MoteurJeu::Executer() {
    while (!WindowShouldClose()) {
        const float dt = GetFrameTime();
        const auto time = static_cast<float>(GetTime());
        const Vector2 mouse = GetMousePosition();

        MettreAJour(dt, time, mouse);
        Afficher(time, mouse);
    }
}

void MoteurJeu::Liberer() {
    if (IsWindowReady()) {
        CloseWindow();
    }
}

void MoteurJeu::MettreAJour(float dt, float time, Vector2 mouse) {
    (void)time;
    const float safeDt = std::max(0.0f, dt);
    const std::vector<Vector2>& waypoints = env.GetWaypoints();

    env.Update(safeDt);
    buildingSystem.HandlePlacementInput(mouse, screenWidth, screenHeight, env.GetResourceNodes());
    buildingSystem.Update(safeDt);
    buildingSystem.UpdateSites(safeDt, maxPopulation, gold);

    static FreeTowerPlacementRule freePlacementRule;
    for (const auto& b : buildingSystem.GetCompletedBuildings()) {
        const TowerType mappedType = MapBuildingToTowerType(b.type);
        if (mappedType != TowerType::NONE) {
            if (towerManager.FindTowerAtPosition(b.position) == -1) {
                towerManager.TryPlaceTower(b.position,
                                           mappedType,
                                           env,
                                           economyManager,
                                           freePlacementRule,
                                           &levelManager);
            }
        }
    }

    if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER)) {
        wavesStarted = true;
        levelManager.StartNextWave();
    }

    if (wavesStarted) {
        levelManager.Update(safeDt, enemyManager.GetEnemies(), waypoints);
        if (!levelManager.IsWaveInProgress() &&
            !levelManager.IsWaitingForIntermission() &&
            !levelManager.IsLevelFinished()) {
            levelManager.StartNextWave();
        }
    }

    UpdateEnemiesOnPath(safeDt, enemyManager.GetEnemies(), waypoints, lives, gold);
    towerManager.UpdateCombat(safeDt, enemyManager.GetEnemies());

    for (auto& fx : activeSpellEffects) {
        fx.timer -= safeDt;
    }
    activeSpellEffects.erase(
        std::remove_if(activeSpellEffects.begin(),
                       activeSpellEffects.end(),
                       [](const WorldSpellVisualEffect& fx) { return fx.timer <= 0.0f; }),
        activeSpellEffects.end()
    );
}

void MoteurJeu::Afficher(float time, Vector2 mouse) {
    (void)time;
    BeginDrawing();
    ClearBackground(Color{34, 48, 36, 255});

    env.Draw();
    buildingSystem.Draw(mouse, env.GetResourceNodes());
    towerManager.DrawPlacedTowers(time, -1);
    DrawEnemiesOnPath(enemyManager.GetEnemies());

    for (const auto& fx : activeSpellEffects) {
        SpellGameController::DrawVisualEffect(fx, time);
    }

    DrawText(TextFormat("Or: %d | Vies: %d | Vague: %d",
                        gold,
                        lives,
                        levelManager.GetCurrentWave() + 1),
             20, 20, 20, RAYWHITE);

    DrawText(wavesStarted ? "Vagues actives (Espace: relancer)"
                          : "Appuyer sur Espace pour lancer la vague",
             20, 48, 16, YELLOW);

    DrawText(TextFormat("Tours actives: %d | Ennemis: %d",
                        static_cast<int>(towerManager.GetTowers().size()),
                        static_cast<int>(enemyManager.GetEnemies().size())),
             20, 72, 16, SKYBLUE);

    levelManager.HandleAndDrawIntermission(mouse, screenWidth, screenHeight, gold, lives);

    EndDrawing();
}