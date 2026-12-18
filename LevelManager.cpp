//
// Created by pmboulnois on 20/11/2026.
//
#include "LevelManager.h"
#include "EnemyBalance.h"
#include <iostream>
#include <algorithm>
#include <random>
#include <array>
#include <string_view>
#include <cmath>

namespace {
    float GetBonusScaleFactor(int levelNum) {
        // Progression douce : +12% par niveau au-delà du 1er
        return 1.0f + (static_cast<float>(std::max(1, levelNum)) - 1.0f) * 0.12f;
    }

    const char* GetBonusIcon(BonusType type) {
        switch (type) {
            case BonusType::BONUS_GOLD:           return "🪙";
            case BonusType::ATTACK_SPEED:         return "⚡";
            case BonusType::LIVES:                return "❤️";
            case BonusType::DAMAGE_BOOST:         return "⚔️";
            case BonusType::TOWER_COST_REDUCTION: return "🛡️";
            default:                              return "✦";
        }
    }

    std::mt19937& GetRng() {
        static std::mt19937 rng(std::random_device{}());
        return rng;
    }
}

LevelManager::LevelManager()
    : m_currentWave(0),
      m_spawnTimer(0.0f),
      m_enemiesSpawnedInCurrentWave(0),
      m_waveInProgress(false),
      m_waitingForIntermission(false),
      m_lastWaveGoldEarned(0),
      m_lastWaveSkeletonsKilled(0),
      m_lastWaveTotalEnemies(0),
      m_intermissionGenerated(false),
      m_attackSpeedBonusPercent(0),
      m_towerCostReductionPercent(0),
      m_damageBoostPercent(0) {}

void LevelManager::LoadLevel(int levelNum) {
    m_currentWave = 0;
    m_spawnTimer = 0.0f;
    m_enemiesSpawnedInCurrentWave = 0;
    m_waveInProgress = false;
    m_waitingForIntermission = false;
    m_intermissionGenerated = false;
    m_lastWaveGoldEarned = 0;
    m_lastWaveSkeletonsKilled = 0;
    m_lastWaveTotalEnemies = 0;

    // Réinitialisation des bonus à chaque nouveau niveau
    m_attackSpeedBonusPercent = 0;
    m_towerCostReductionPercent = 0;
    m_damageBoostPercent = 0;

    m_currentLevelData.levelNumber = std::max(1, levelNum);
    // Assez d'or au départ pour installer une première stratégie (ex. 2-3 tours de base)
    m_currentLevelData.startingGold = std::max(200, 310 - ((m_currentLevelData.levelNumber - 1) * 20));
    m_currentLevelData.waves.clear();

    if (m_currentLevelData.levelNumber == 1) {
        // Vague 1 : squelettes rapides et accessibles pour poser les premières défenses
        m_currentLevelData.waves.push_back({ EnemyType::SQUELETTE, 10, 0.85f });
        // Vague 2 : pression régulière de gobelins
        m_currentLevelData.waves.push_back({ EnemyType::GOBELIN,   14, 0.75f });
        // Vague 3 : alternance squelettes / gobelins
        m_currentLevelData.waves.push_back({ EnemyType::SQUELETTE, 14, 0.60f });
        m_currentLevelData.waves.push_back({ EnemyType::GOBELIN,   12, 0.65f });
        // Vague 4 : introduction d'un premier groupe d'orcs plus résistants
        m_currentLevelData.waves.push_back({ EnemyType::ORC,        8, 0.80f });
        m_currentLevelData.waves.push_back({ EnemyType::SQUELETTE, 14, 0.52f });
        // Vague 5 : boss accompagné d'une escorte
        m_currentLevelData.waves.push_back({ EnemyType::GOBELIN,   10, 0.60f });
        m_currentLevelData.waves.push_back({ EnemyType::BOSS,       1, 1.60f });
    }
    else if (m_currentLevelData.levelNumber == 2) {
        m_currentLevelData.waves.push_back({ EnemyType::GOBELIN,   16, 0.65f });
        m_currentLevelData.waves.push_back({ EnemyType::HARPYE,    12, 0.55f });
        m_currentLevelData.waves.push_back({ EnemyType::ORC,       10, 0.72f });
        m_currentLevelData.waves.push_back({ EnemyType::ARAIGNEE,  14, 0.52f });
        m_currentLevelData.waves.push_back({ EnemyType::SQUELETTE, 18, 0.46f });
        m_currentLevelData.waves.push_back({ EnemyType::BOSS,       1, 1.75f });
        m_currentLevelData.waves.push_back({ EnemyType::ORC,       10, 0.65f });
        m_currentLevelData.waves.push_back({ EnemyType::BOSS,       1, 1.55f });
    }
    else {
        auto& rng = GetRng();
        std::uniform_int_distribution<int> groupDist(6, 12);

        const int lvl = m_currentLevelData.levelNumber;
        const int totalWaves = std::min(12, 5 + lvl);

        // Pool évolutif selon le niveau pour diversifier les menaces
        std::vector<EnemyType> troopPool = {
            EnemyType::GOBELIN,
            EnemyType::SQUELETTE,
            EnemyType::ORC,
            EnemyType::HARPYE,
            EnemyType::ARAIGNEE
        };
        if (lvl >= 3) {
            troopPool.push_back(EnemyType::ASSASSIN);
            troopPool.push_back(EnemyType::DRAGONNET);
        }
        if (lvl >= 4) {
            troopPool.push_back(EnemyType::NECROMANCIEN);
            troopPool.push_back(EnemyType::SHAMAN);
            troopPool.push_back(EnemyType::GOLEM);
        }

        std::uniform_int_distribution<size_t> troopDist(0, troopPool.size() - 1);

        for (int w = 0; w < totalWaves; ++w) {
            float hpBudget = 340.0f
                           + (static_cast<float>(lvl) * 140.0f)
                           + (static_cast<float>(w) * 90.0f)
                           + (static_cast<float>(lvl * lvl) * 20.0f);

            const bool isFinalWave = (w == totalWaves - 1);
            const bool isBossWave = isFinalWave || ((w + 1) % 3 == 0);

            if (isBossWave) {
                EnemyType bossType = EnemyType::BOSS;
                int bossCount = 1;

                if (isFinalWave && lvl >= 6) {
                    bossType = EnemyType::BOSS_GEANT;
                    bossCount = 1;
                } else if (isFinalWave && lvl >= 4) {
                    bossCount = 2;
                }

                const EnemyBaseStats bossStats = GetEnemyBaseStats(bossType);
                const float bossScaledHp = GetEnemyScaledHealth(bossType, lvl);
                const float bossInterval = std::max(1.2f, 2.5f - (static_cast<float>(lvl) * 0.12f));

                m_currentLevelData.waves.push_back({ bossType, bossCount, bossInterval });
                hpBudget -= bossScaledHp * static_cast<float>(bossCount);
                (void)bossStats;
            }

            constexpr int kMaxGroupsPerWave = 12;
            int groupsAdded = 0;
            while (hpBudget > 0.0f && groupsAdded < kMaxGroupsPerWave) {
                ++groupsAdded;
                const EnemyType chosenType = troopPool[troopDist(rng)];
                const EnemyBaseStats stats = GetEnemyBaseStats(chosenType);

                // Groupes plus compacts pour les ennemis lourds (GOLEM / DRAGONNET / ORC)
                int groupCount = groupDist(rng);
                if (chosenType == EnemyType::GOLEM) {
                    groupCount = std::max(2, groupCount / 3);
                } else if (chosenType == EnemyType::ORC || chosenType == EnemyType::DRAGONNET) {
                    groupCount = std::max(4, (groupCount * 2) / 3);
                }

                // Plancher à 0.38s pour garder une lecture tactique des vagues
                const float interval = std::max(
                    0.38f,
                    0.74f - (static_cast<float>(lvl) * 0.03f) - (static_cast<float>(w) * 0.015f)
                );

                m_currentLevelData.waves.push_back({ chosenType, groupCount, interval });
                const float unitHp = GetEnemyScaledHealth(chosenType, lvl);
                hpBudget -= (unitHp * static_cast<float>(groupCount));
                (void)stats;
            }
        }
    }
}

void LevelManager::StartNextWave() {
    if (!m_waveInProgress && !m_waitingForIntermission && m_currentWave < static_cast<int>(m_currentLevelData.waves.size())) {
        m_waveInProgress = true;
        m_enemiesSpawnedInCurrentWave = 0;
        m_spawnTimer = 0.0f;
        m_lastWaveGoldEarned = 0;
        m_lastWaveSkeletonsKilled = 0;
        m_lastWaveTotalEnemies = 0;
        m_intermissionGenerated = false;
    }
}

void LevelManager::Update(float dt, std::vector<Enemy>& activeEnemies, const std::vector<Vector2>& waypoints) {
    if (!m_waveInProgress || m_waitingForIntermission) return;
    if (waypoints.empty()) return;

    if (m_currentWave >= static_cast<int>(m_currentLevelData.waves.size())) {
        m_waveInProgress = false;
        return;
    }

    const WaveSpawn& currentWave = m_currentLevelData.waves[m_currentWave];
    m_spawnTimer += dt;

    if (m_spawnTimer >= currentWave.spawnInterval && m_enemiesSpawnedInCurrentWave < currentWave.count) {
        m_spawnTimer = 0.0f;

        const EnemyBaseStats stats = GetEnemyBaseStats(currentWave.type);
        const float scaledHp = GetEnemyScaledHealth(currentWave.type, m_currentLevelData.levelNumber);

        Enemy newEnemy = {};
        newEnemy.type = currentWave.type;
        newEnemy.position = waypoints[0];
        newEnemy.waypointIndex = 0;
        newEnemy.currentWaypointIndex = 0;
        newEnemy.speedMultiplier = 1.0f;
        newEnemy.active = true;

        newEnemy.health = scaledHp;
        newEnemy.maxHealth = scaledHp;
        newEnemy.hp = scaledHp;
        newEnemy.speed = stats.baseSpeed;
        newEnemy.radius = stats.radius;
        newEnemy.color = stats.color;

        activeEnemies.push_back(newEnemy);
        ++m_enemiesSpawnedInCurrentWave;
    }

    const bool allSpawned = (m_enemiesSpawnedInCurrentWave >= currentWave.count);
    const bool noActiveEnemies = std::none_of(activeEnemies.begin(), activeEnemies.end(), [](const Enemy& e) {
        return e.active;
    });

    if (allSpawned && noActiveEnemies) {
        const EnemyBaseStats stats = GetEnemyBaseStats(currentWave.type);
        m_waveInProgress = false;
        m_lastWaveTotalEnemies = currentWave.count;
        m_lastWaveGoldEarned = currentWave.count * stats.waveGoldReward;
        m_lastWaveSkeletonsKilled = (currentWave.type == EnemyType::SQUELETTE) ? currentWave.count : 0;
        m_waitingForIntermission = true;
    }
}

ProceduralIntermissionData LevelManager::GenerateRandomIntermission(int enemiesKilled, int goldEarned) const {
    ProceduralIntermissionData data;
    const int levelNum = m_currentLevelData.levelNumber;
    const int waveNum = m_currentWave;

    data.title = "RAPPORT STRATÉGIQUE — NIVEAU " + std::to_string(levelNum) + " (VAGUE " + std::to_string(waveNum + 1) + ")";
    data.lore1 = "« Les troupes ennemies refluent et s'organisent dans l'ombre.";
    data.lore2 = "Chaque victoire forge vos remparts. Choisissez votre prochain avantage ! »";
    data.recapText = "Vague " + std::to_string(waveNum + 1)
                   + " repoussée — Ennemis : " + std::to_string(enemiesKilled)
                   + " | Prime de vague : +" + std::to_string(goldEarned) + " or";

    std::vector<IntermissionOption> masterPool = {
        { 1, "Trésor de guerre (+{val} pièces d'or)",            BonusType::BONUS_GOLD,           50, 0 },
        { 2, "Ferveur des tours (+{val}% vitesse d'attaque)",     BonusType::ATTACK_SPEED,         18, 0 },
        { 3, "Renforts de la citadelle (+{val} Vies)",            BonusType::LIVES,                 2, 0 },
        { 4, "Sabotage des lignes (Coût des tours -{val}%)",     BonusType::TOWER_COST_REDUCTION, 15, 0 },
        { 5, "Armes aiguisées (+{val}% dégâts constants)",       BonusType::DAMAGE_BOOST,         18, 0 },
        { 6, "Coffre-fort secret (+{val} pièces d'or)",           BonusType::BONUS_GOLD,           85, 0 },
        { 7, "Bénédiction des anciens (+{val} Vies)",             BonusType::LIVES,                 3, 0 }
    };

    std::shuffle(masterPool.begin(), masterPool.end(), GetRng());

    const float scaleFactor = GetBonusScaleFactor(levelNum);
    auto buildOption = [scaleFactor](IntermissionOption opt) -> IntermissionOption {
        opt.calculatedValue = std::max(1, static_cast<int>(std::round(static_cast<float>(opt.baseValue) * scaleFactor)));
        constexpr std::string_view kPlaceholder = "{val}";
        const size_t pos = opt.textTemplate.find(kPlaceholder);
        if (pos != std::string::npos) {
            opt.textTemplate.replace(pos, kPlaceholder.size(), std::to_string(opt.calculatedValue));
        }
        return opt;
    };

    data.optionA = buildOption(masterPool[0]);
    data.optionB = buildOption(masterPool[1]);
    data.optionC = buildOption(masterPool[2]);

    return data;
}

const ProceduralIntermissionData& LevelManager::GetOrGenerateIntermission() {
    if (!m_intermissionGenerated) {
        m_currentIntermissionData = GenerateRandomIntermission(m_lastWaveTotalEnemies, m_lastWaveGoldEarned);
        m_intermissionGenerated = true;
    }
    return m_currentIntermissionData;
}

void LevelManager::ApplyBonusAndContinue(BonusType type, int bonusValue, int& gold, int& lives) {
    switch (type) {
        case BonusType::BONUS_GOLD:
            gold += bonusValue;
            break;
        case BonusType::LIVES:
            lives += bonusValue;
            break;
        case BonusType::ATTACK_SPEED:
            m_attackSpeedBonusPercent = std::min(250, m_attackSpeedBonusPercent + bonusValue);
            break;
        case BonusType::TOWER_COST_REDUCTION:
            m_towerCostReductionPercent = std::min(80, m_towerCostReductionPercent + bonusValue);
            break;
        case BonusType::DAMAGE_BOOST:
            m_damageBoostPercent = std::min(300, m_damageBoostPercent + bonusValue);
            break;
    }

    m_waitingForIntermission = false;
    m_intermissionGenerated = false;
    ++m_currentWave;
    m_waveInProgress = false;
    m_enemiesSpawnedInCurrentWave = 0;
    m_spawnTimer = 0.0f;
}

bool LevelManager::IsLevelFinished() const {
    return m_currentWave >= static_cast<int>(m_currentLevelData.waves.size())
        && !m_waveInProgress
        && !m_waitingForIntermission;
}

// --- AFFICHAGE ET GESTION DE L'INTERMISSION (VERSION ROYALE ULTIME) ---
void LevelManager::HandleAndDrawIntermission(Vector2 mouse, int screenWidth, int screenHeight, int& gold, int& lives) {
    if (!m_waitingForIntermission) return;

    const ProceduralIntermissionData& intermissionData = GetOrGenerateIntermission();

    // Voile sombre enveloppant l'écran
    DrawRectangle(0, 0, screenWidth, screenHeight, (Color){ 3, 2, 1, 240 });

    const float panelWidth  = std::min(800.0f, static_cast<float>(screenWidth) - 40.0f);
    const float panelHeight = std::min(630.0f, static_cast<float>(screenHeight) - 40.0f);
    const float panelX = (static_cast<float>(screenWidth) - panelWidth) * 0.5f;
    const float panelY = (static_cast<float>(screenHeight) - panelHeight) * 0.5f;
    const Rectangle panelRect = { panelX, panelY, panelWidth, panelHeight };

    // Ombre et parchemin
    DrawRectangleRounded({ panelX + 14.0f, panelY + 14.0f, panelWidth, panelHeight }, 0.035f, 8, (Color){ 0, 0, 0, 220 });
    DrawRectangleRounded(panelRect, 0.035f, 8, (Color){ 250, 241, 222, 255 });

    // Double bordure fer forgé + laiton
    DrawRectangleRoundedLinesEx(panelRect, 0.035f, 8, 6.0f, (Color){ 35, 20, 10, 255 });
    DrawRectangleRoundedLinesEx({ panelX + 8.0f, panelY + 8.0f, panelWidth - 16.0f, panelHeight - 16.0f }, 0.035f, 8, 2.0f, (Color){ 175, 135, 85, 255 });

    // Rivets d'angle
    const Color rivetColor = (Color){ 45, 28, 12, 255 };
    const std::array<Vector2, 4> rivets = {{
        { panelRect.x + 20.0f, panelRect.y + 20.0f },
        { panelRect.x + panelWidth - 20.0f, panelRect.y + 20.0f },
        { panelRect.x + 20.0f, panelRect.y + panelHeight - 20.0f },
        { panelRect.x + panelWidth - 20.0f, panelRect.y + panelHeight - 20.0f }
    }};
    for (const Vector2& r : rivets) {
        DrawCircle(static_cast<int>(r.x), static_cast<int>(r.y), 4.0f, rivetColor);
    }

    const float leftMargin = panelRect.x + 50.0f;
    const float cardWidth  = panelWidth - 100.0f;

    // Titre, lore, séparateur et bilan
    DrawText(intermissionData.title.c_str(), static_cast<int>(leftMargin + 2.0f), static_cast<int>(panelRect.y + 36.0f), 21, (Color){ 20, 10, 5, 120 });
    DrawText(intermissionData.title.c_str(), static_cast<int>(leftMargin),        static_cast<int>(panelRect.y + 34.0f), 21, (Color){ 55, 30, 10, 255 });

    DrawText(intermissionData.lore1.c_str(), static_cast<int>(leftMargin), static_cast<int>(panelRect.y + 72.0f), 14, (Color){ 85, 60, 40, 255 });
    DrawText(intermissionData.lore2.c_str(), static_cast<int>(leftMargin), static_cast<int>(panelRect.y + 92.0f), 14, (Color){ 85, 60, 40, 255 });

    DrawLine(static_cast<int>(leftMargin), static_cast<int>(panelRect.y + 124.0f),
             static_cast<int>(panelRect.x + panelWidth - 50.0f), static_cast<int>(panelRect.y + 124.0f),
             (Color){ 160, 125, 85, 255 });

    DrawText(intermissionData.recapText.c_str(), static_cast<int>(leftMargin), static_cast<int>(panelRect.y + 140.0f), 14, (Color){ 25, 95, 40, 255 });

    struct CardSlot {
        Rectangle rect;
        const IntermissionOption* option;
    };

    const std::array<CardSlot, 3> cards = {{
        { { leftMargin, panelRect.y + 185.0f, cardWidth, 92.0f }, &intermissionData.optionA },
        { { leftMargin, panelRect.y + 292.0f, cardWidth, 92.0f }, &intermissionData.optionB },
        { { leftMargin, panelRect.y + 399.0f, cardWidth, 92.0f }, &intermissionData.optionC }
    }};

    const bool isMouseDown = IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    const bool isMouseClicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

    for (const CardSlot& slot : cards) {
        const bool isHovered = CheckCollisionPointRec(mouse, slot.rect);
        Rectangle drawRect = slot.rect;

        if (isHovered) {
            drawRect.x -= 3.0f;
            drawRect.y -= 2.0f;
            drawRect.width += 6.0f;
            drawRect.height += 4.0f;
            if (isMouseDown) {
                drawRect.y += 2.0f;
            }

            DrawRectangleRounded({ drawRect.x - 3.0f, drawRect.y - 3.0f, drawRect.width + 6.0f, drawRect.height + 6.0f },
                                 0.12f, 6, (Color){ 212, 175, 55, 120 });
        }

        const Color cardBg     = isHovered ? (Color){ 255, 254, 245, 255 } : (Color){ 242, 228, 202, 255 };
        const Color cardBorder = isHovered ? (Color){ 195, 140, 15, 255 }  : (Color){ 115, 85, 55, 255 };

        DrawRectangleRounded({ drawRect.x + 2.0f, drawRect.y + 3.0f, drawRect.width, drawRect.height }, 0.12f, 6, (Color){ 0, 0, 0, 35 });
        DrawRectangleRounded(drawRect, 0.12f, 6, cardBg);
        DrawRectangleRoundedLinesEx(drawRect, 0.12f, 6, isHovered ? 2.5f : 1.5f, cardBorder);

        const float circleX = drawRect.x + 50.0f;
        const float circleY = drawRect.y + drawRect.height * 0.5f;
        DrawCircle(static_cast<int>(circleX + 2.0f), static_cast<int>(circleY + 2.0f), 22.0f, (Color){ 0, 0, 0, 50 });
        DrawCircle(static_cast<int>(circleX),        static_cast<int>(circleY),        22.0f, (Color){ 45, 26, 12, 255 });
        DrawCircleLines(static_cast<int>(circleX),   static_cast<int>(circleY),        22.0f, (Color){ 230, 190, 65, 255 });

        const char* icon = GetBonusIcon(slot.option->type);
        DrawText(icon, static_cast<int>(circleX - 8.0f), static_cast<int>(circleY - 10.0f), 17, WHITE);

        DrawText(slot.option->textTemplate.c_str(),
                 static_cast<int>(drawRect.x + 100.0f),
                 static_cast<int>(drawRect.y + (drawRect.height * 0.5f) - 10.0f),
                 16, (Color){ 35, 20, 8, 255 });

        if (isHovered && isMouseClicked) {
            ApplyBonusAndContinue(slot.option->type, slot.option->calculatedValue, gold, lives);
            return;
        }
    }

    const char* decreeMsg = "« Apposez votre sceau (cliquez) sur l'édit de votre choix pour poursuivre »";
    const int msgWidth = MeasureText(decreeMsg, 13);
    DrawText(decreeMsg,
             static_cast<int>(panelRect.x + (panelWidth - static_cast<float>(msgWidth)) * 0.5f),
             static_cast<int>(panelRect.y + panelHeight - 70.0f),
             13, (Color){ 90, 65, 40, 255 });
}