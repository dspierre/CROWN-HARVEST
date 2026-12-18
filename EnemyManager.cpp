#include "EnemyManager.h"
#include <algorithm>
#include <cmath>
#include "cmake-build-debug/_deps/raylib-src/src/raylib.h"
#include "cmake-build-debug/_deps/raylib-src/src/raymath.h"
namespace {
const Color kShadowColor = { 0, 0, 0, 89 }; // Équivalent précalculé de Fade(BLACK, 0.35f)
constexpr size_t kSimplifiedRenderThreshold = 250;

void DrawSimplifiedEnemy(const Enemy& e, Vector2 p, float shadowOffset) {
    DrawEllipse(
        static_cast<int>(p.x + 3.0f),
        static_cast<int>(p.y + shadowOffset),
        e.radius * 1.15f,
        e.radius * 0.38f,
        kShadowColor
    );
    Vector2 drawPos = (e.type == EnemyType::HARPYE || e.type == EnemyType::DRAGONNET)
        ? Vector2{ p.x, p.y - 12.0f }
        : p;
    DrawCircleV(drawPos, e.radius, e.color);
    DrawCircleLinesV(drawPos, e.radius, BLACK);
}
int GetGoldReward(EnemyType type) {
    switch (type) {
        case EnemyType::BOSS:         return 35;
        case EnemyType::DRAGONNET:    return 10;
        case EnemyType::GOLEM:        return 12;
        case EnemyType::NECROMANCIEN: return 6;
        case EnemyType::SHAMAN:       return 5;
        case EnemyType::ASSASSIN:     return 4;
        case EnemyType::ORC:          return 6;
        case EnemyType::HARPYE:       return 2;
        case EnemyType::ARAIGNEE:     return 3;
        case EnemyType::GOBELIN:      return 2;
        case EnemyType::SQUELETTE:    return 2;
    }
    return 0;
}
} // namespace

EnemyManager::EnemyManager()
    : m_wave(0), m_waveActive(false), m_spawnTimer(0.0f), m_enemiesToSpawn(0) {}

void EnemyManager::StartNextWave(const std::vector<Vector2>& waypoints) {
    if (m_waveActive || waypoints.empty()) return;
    m_wave++;
    m_waveActive = true;
    m_enemiesToSpawn = 60 + m_wave * 40;
    m_spawnTimer = 0.0f;
    m_cachedWaypoints = waypoints;

    size_t targetCapacity = m_enemies.size() + static_cast<size_t>(m_enemiesToSpawn);
    if (m_enemies.capacity() < targetCapacity) {
        m_enemies.reserve(targetCapacity);
    }
}

void EnemyManager::SpawnEnemy(const std::vector<Vector2>& waypoints) {
    if (waypoints.empty()) return;

    Enemy e = {};
    e.position = waypoints[0];
    e.currentWaypointIndex = 0;

    int r = GetRandomValue(0, 100);
    float waveHpScale = static_cast<float>(m_wave - 1);

    if (m_wave >= 3 && r < 6) {
        e.type = EnemyType::BOSS;
        e.health = 900.0f + waveHpScale * 80.0f;
        e.speed = 38.0f;
        e.radius = 18.0f;
        e.color = MAROON;
    }
    else if (r < 16) {
        e.type = EnemyType::DRAGONNET;
        e.health = 240.0f + waveHpScale * 22.0f;
        e.speed = 112.0f;
        e.radius = 14.0f;
        e.color = ORANGE;
    }
    else if (r < 26) {
        e.type = EnemyType::GOLEM;
        e.health = 420.0f + waveHpScale * 38.0f;
        e.speed = 46.0f;
        e.radius = 16.0f;
        e.color = GRAY;
    }
    else if (r < 36) {
        e.type = EnemyType::NECROMANCIEN;
        e.health = 110.0f + waveHpScale * 12.0f;
        e.speed = 82.0f;
        e.radius = 11.0f;
        e.color = PURPLE;
    }
    else if (r < 46) {
        e.type = EnemyType::SHAMAN;
        e.health = 90.0f + waveHpScale * 10.0f;
        e.speed = 92.0f;
        e.radius = 11.0f;
        e.color = DARKGREEN;
    }
    else if (r < 58) {
        e.type = EnemyType::ASSASSIN;
        e.health = 75.0f + waveHpScale * 8.0f;
        e.speed = 148.0f;
        e.radius = 10.0f;
        e.color = DARKGRAY;
    }
    else if (r < 70) {
        e.type = EnemyType::HARPYE;
        e.health = 55.0f + waveHpScale * 6.0f;
        e.speed = 128.0f;
        e.radius = 11.0f;
        e.color = SKYBLUE;
    }
    else if (r < 82) {
        e.type = EnemyType::ARAIGNEE;
        e.health = 70.0f + waveHpScale * 8.0f;
        e.speed = 120.0f;
        e.radius = 12.0f;
        e.color = BROWN;
    }
    else if (r < 91) {
        e.type = EnemyType::SQUELETTE;
        e.health = 60.0f + waveHpScale * 7.0f;
        e.speed = 92.0f;
        e.radius = 10.0f;
        e.color = LIGHTGRAY;
    }
    else if (r < 97) {
        e.type = EnemyType::GOBELIN;
        e.health = 65.0f + waveHpScale * 8.0f;
        e.speed = 94.0f;
        e.radius = 10.0f;
        e.color = LIME;
    }
    else {
        e.type = EnemyType::ORC;
        e.health = 180.0f + waveHpScale * 16.0f;
        e.speed = 65.0f;
        e.radius = 14.0f;
        e.color = BEIGE;
    }

    e.maxHealth = e.health;
    e.hp = e.health;
    e.active = true;
    e.speedMultiplier = 1.0f;
    m_enemies.push_back(e);
}

void EnemyManager::Update(float dt, const std::vector<Vector2>& waypoints, int& lives, int& gold) {
    if (m_waveActive && m_enemiesToSpawn > 0) {
        m_spawnTimer += dt;
        float spawnInterval = std::max(0.08f, 0.32f - static_cast<float>(m_wave - 1) * 0.025f);

        while (m_spawnTimer >= spawnInterval && m_enemiesToSpawn > 0) {
            m_spawnTimer -= spawnInterval;
            SpawnEnemy(waypoints);
            m_enemiesToSpawn--;
        }
    }

    const int lastWaypointIndex = static_cast<int>(waypoints.size()) - 1;

    for (auto& e : m_enemies) {
        if (!e.active) continue;

        e.hp = e.health;

        if (e.health <= 0.0f) {
            e.hp = 0.0f;
            e.active = false;
            gold += GetGoldReward(e.type);
            continue;
        }

        if (!waypoints.empty() && e.currentWaypointIndex < lastWaypointIndex) {
            Vector2 target = waypoints[e.currentWaypointIndex + 1];
            Vector2 dir = Vector2Subtract(target, e.position);
            float dist = Vector2Length(dir);
            float moveStep = e.speed * e.speedMultiplier * dt;

            if (dist <= moveStep) {
                e.position = target;
                e.currentWaypointIndex++;
            } else if (dist > 0.0001f) {
                e.position = Vector2Add(e.position, Vector2Scale(dir, moveStep / dist));
            }
        } else {
            e.active = false;
            lives--;
        }

        e.speedMultiplier = 1.0f;
    }

    m_enemies.erase(
        std::remove_if(m_enemies.begin(), m_enemies.end(), [](const Enemy& e) { return !e.active; }),
        m_enemies.end()
    );

    if (m_waveActive && m_enemiesToSpawn <= 0 && m_enemies.empty()) {
        m_waveActive = false;
    }
}

void EnemyManager::Draw() const {
    const float time = static_cast<float>(GetTime());
    const bool useSimplifiedRender = m_enemies.size() > kSimplifiedRenderThreshold;

    for (const auto& e : m_enemies) {
        if (!e.active) continue;

        Vector2 p = e.position;
        float shadowOffset = (e.type == EnemyType::HARPYE || e.type == EnemyType::DRAGONNET) ? 24.0f : 16.0f;

        if (useSimplifiedRender) {
            DrawSimplifiedEnemy(e, p, shadowOffset);
        } else {
            DrawEllipse(
                static_cast<int>(p.x + 3.0f),
                static_cast<int>(p.y + shadowOffset),
                e.radius * 1.2f,
                e.radius * 0.4f,
                kShadowColor
            );

            switch (e.type) {
                case EnemyType::HARPYE:       DrawHarpye(p, e.radius, time); break;
                case EnemyType::GOBELIN:      DrawGobelin(p, e.radius, time); break;
                case EnemyType::ORC:          DrawOrc(p, e.radius, time); break;
                case EnemyType::SQUELETTE:    DrawSquelette(p, e.radius, time); break;
                case EnemyType::BOSS:         DrawBoss(p, e.radius, time); break;
                case EnemyType::NECROMANCIEN: DrawNecromancien(p, e.radius, time); break;
                case EnemyType::ASSASSIN:     DrawAssassin(p, e.radius, time); break;
                case EnemyType::GOLEM:        DrawGolem(p, e.radius, time); break;
                case EnemyType::ARAIGNEE:     DrawAraignee(p, e.radius, time); break;
                case EnemyType::SHAMAN:       DrawShaman(p, e.radius, time); break;
                case EnemyType::DRAGONNET:    DrawDragonnet(p, e.radius, time); break;
            }
        }

        if (e.health < e.maxHealth) {
            float healthBarWidth = e.radius * 2.2f;
            float healthPct = std::clamp(e.health / e.maxHealth, 0.0f, 1.0f);
            int barX = static_cast<int>(p.x - healthBarWidth * 0.5f);
            int barY = static_cast<int>(p.y - e.radius - 14.0f);
            int totalW = static_cast<int>(healthBarWidth);

            DrawRectangle(barX, barY, totalW, 5, { 15, 15, 15, 230 });
            DrawRectangle(barX, barY, static_cast<int>(healthBarWidth * healthPct), 5, RED);
            DrawRectangleLines(barX, barY, totalW, 5, BLACK);
        }
    }
}

void EnemyManager::DrawHarpye(Vector2 p, float r, float time) {
    Vector2 flyPos = { p.x, p.y - 12.0f + sinf(time * 12.0f) * 4.0f };
    float wingFlap = sinf(time * 25.0f) * 10.0f;
    Vector2 leftWingTip = { flyPos.x - r * 2.2f, flyPos.y + wingFlap };
    Vector2 leftWingJoint = { flyPos.x - r * 0.8f, flyPos.y - 2.0f };
    DrawTriangle(leftWingTip, leftWingJoint, { flyPos.x, flyPos.y + r * 0.5f }, LIGHTGRAY);
    DrawTriangleLines(leftWingTip, leftWingJoint, { flyPos.x, flyPos.y + r * 0.5f }, BLACK);
    Vector2 rightWingTip = { flyPos.x + r * 2.2f, flyPos.y + wingFlap };
    Vector2 rightWingJoint = { flyPos.x + r * 0.8f, flyPos.y - 2.0f };
    DrawTriangle(rightWingTip, rightWingJoint, { flyPos.x, flyPos.y + r * 0.5f }, LIGHTGRAY);
    DrawTriangleLines(rightWingTip, rightWingJoint, { flyPos.x, flyPos.y + r * 0.5f }, BLACK);
    DrawCircleV(flyPos, r * 0.85f, SKYBLUE);
    DrawCircleLinesV(flyPos, r * 0.85f, BLACK);
    Vector2 headPos = { flyPos.x, flyPos.y - r * 0.7f };
    DrawCircleV(headPos, r * 0.55f, { 140, 190, 225, 255 });
    DrawCircleLinesV(headPos, r * 0.55f, BLACK);
    DrawTriangle({ headPos.x, headPos.y - r * 0.4f }, { headPos.x - r * 0.8f, headPos.y + r * 1.2f }, { headPos.x + r * 0.2f, headPos.y - r * 0.6f }, DARKBLUE);
    DrawPixelV({ headPos.x - 2.0f, headPos.y - 1.0f }, RED);
    DrawPixelV({ headPos.x + 2.0f, headPos.y - 1.0f }, RED);
    DrawLineEx({ flyPos.x - 3.0f, flyPos.y + r * 0.7f }, { flyPos.x + 5.0f, flyPos.y + r * 1.3f }, 1.5f, DARKGRAY);
    DrawLineEx({ flyPos.x + 3.0f, flyPos.y + r * 0.7f }, { flyPos.x + 5.0f, flyPos.y + r * 1.3f }, 1.5f, DARKGRAY);
}

void EnemyManager::DrawGobelin(Vector2 p, float r, float time) {
    float bob = sinf(time * 16.0f + p.x) * 2.0f;
    Vector2 bodyPos = { p.x, p.y + bob };
    Rectangle torso = { bodyPos.x - r * 0.5f, bodyPos.y - r * 0.2f, r * 1.0f, r * 0.9f };
    DrawRectangleRounded(torso, 0.3f, 4, { 180, 185, 195, 255 });
    DrawRectangleRoundedLinesEx(torso, 0.3f, 4, 1.5f, BLACK);
    DrawCircleV({ bodyPos.x - r * 0.65f, bodyPos.y - r * 0.15f }, r * 0.4f, LIGHTGRAY);
    DrawCircleLinesV({ bodyPos.x - r * 0.65f, bodyPos.y - r * 0.15f }, r * 0.4f, BLACK);
    DrawCircleV({ bodyPos.x + r * 0.65f, bodyPos.y - r * 0.15f }, r * 0.4f, LIGHTGRAY);
    DrawCircleLinesV({ bodyPos.x + r * 0.65f, bodyPos.y - r * 0.15f }, r * 0.4f, BLACK);
    Vector2 headPos = { bodyPos.x, bodyPos.y - r * 0.85f };
    DrawCircleV(headPos, r * 0.7f, { 220, 225, 215, 255 });
    DrawCircleLinesV(headPos, r * 0.7f, BLACK);
    DrawRectangle(static_cast<int>(headPos.x - r * 0.4f), static_cast<int>(headPos.y + r * 0.1f), static_cast<int>(r * 0.8f), static_cast<int>(r * 0.35f), { 190, 195, 185, 255 });
    DrawRectangleLines(static_cast<int>(headPos.x - r * 0.4f), static_cast<int>(headPos.y + r * 0.1f), static_cast<int>(r * 0.8f), static_cast<int>(r * 0.35f), BLACK);
    DrawCircleV({ headPos.x - r * 0.22f, headPos.y - r * 0.1f }, r * 0.16f, BLACK);
    DrawCircleV({ headPos.x + r * 0.22f, headPos.y - r * 0.1f }, r * 0.16f, BLACK);
    Vector2 swordBase = { bodyPos.x + r * 0.4f, bodyPos.y - r * 0.4f };
    Vector2 swordTip = { bodyPos.x + r * 1.6f, bodyPos.y - r * 1.9f };
    DrawLineEx(swordBase, swordTip, 3.5f, LIGHTGRAY);
    DrawLineEx(swordBase, swordTip, 1.0f, WHITE);
    DrawLineEx({ swordBase.x - r * 0.25f, swordBase.y + r * 0.1f }, { swordBase.x + r * 0.25f, swordBase.y - r * 0.15f }, 2.5f, GOLD);
}

void EnemyManager::DrawOrc(Vector2 p, float r, float time) {
    float pulse = sinf(time * 8.0f) * 1.0f;
    Rectangle bodyRect = { p.x - r, p.y - r + pulse, r * 2.0f, r * 1.7f };
    DrawRectangleRounded(bodyRect, 0.35f, 4, BEIGE);
    DrawRectangleRoundedLinesEx(bodyRect, 0.35f, 4, 2.0f, BLACK);
    DrawRectangleRounded({ bodyRect.x + 3.0f, bodyRect.y + 4.0f, bodyRect.width - 6.0f, bodyRect.height - 6.0f }, 0.2f, 4, { 75, 75, 80, 255 });
    DrawCircleV({ bodyRect.x + 2.0f, bodyRect.y + 4.0f }, 4.5f, LIGHTGRAY);
    DrawCircleV({ bodyRect.x + bodyRect.width / 2.0f, bodyRect.y + 4.0f }, 4.5f, LIGHTGRAY);
}

void EnemyManager::DrawSquelette(Vector2 p, float r, float time) {
    float wobble = sinf(time * 10.0f) * 3.0f;
    Vector2 skelPos = { p.x + wobble, p.y - 6.0f };
    float scale = 1.35f;
    DrawCircleV({ skelPos.x - r * scale * 0.7f, skelPos.y - r * scale * 0.25f }, r * scale * 0.35f, { 210, 215, 205, 255 });
    DrawCircleLinesV({ skelPos.x - r * scale * 0.7f, skelPos.y - r * scale * 0.25f }, r * scale * 0.35f, BLACK);
    DrawCircleV({ skelPos.x + r * scale * 0.7f, skelPos.y - r * scale * 0.25f }, r * scale * 0.35f, { 210, 215, 205, 255 });
    DrawCircleLinesV({ skelPos.x + r * scale * 0.7f, skelPos.y - r * scale * 0.25f }, r * scale * 0.35f, BLACK);
    Rectangle ribBackground = { skelPos.x - (r * scale * 0.6f), skelPos.y - (r * scale * 0.25f), r * scale * 1.2f, r * scale * 1.05f };
    DrawRectangleRounded(ribBackground, 0.4f, 6, { 40, 45, 40, 255 });
    Rectangle ribCage = { skelPos.x - (r * scale * 0.55f), skelPos.y - (r * scale * 0.2f), r * scale * 1.1f, r * scale * 0.95f };
    DrawRectangleRounded(ribCage, 0.45f, 6, { 245, 247, 242, 255 });
    DrawRectangleRoundedLinesEx(ribCage, 0.45f, 6, 2.0f, BLACK);
    DrawLineEx({ skelPos.x - r * scale * 0.45f, skelPos.y - r * scale * 0.05f }, { skelPos.x + r * scale * 0.45f, skelPos.y + r * scale * 0.05f }, 2.0f, { 170, 175, 165, 255 });
    DrawLineEx({ skelPos.x - r * scale * 0.45f, skelPos.y + r * scale * 0.25f }, { skelPos.x + r * scale * 0.45f, skelPos.y + r * scale * 0.25f }, 2.0f, { 170, 175, 165, 255 });
    DrawLineEx({ skelPos.x - r * scale * 0.35f, skelPos.y + r * scale * 0.55f }, { skelPos.x + r * scale * 0.35f, skelPos.y + r * scale * 0.55f }, 2.0f, { 170, 175, 165, 255 });
    DrawLineEx({ skelPos.x, skelPos.y - r * scale * 0.3f }, { skelPos.x, skelPos.y + r * scale * 0.9f }, 2.5f, { 150, 155, 145, 255 });
    float legAnim = sinf(time * 15.0f) * 4.0f;
    Vector2 hipLeft = { skelPos.x - r * scale * 0.3f, skelPos.y + r * scale * 0.75f };
    Vector2 kneeLeft = { hipLeft.x - 3.0f, hipLeft.y + r * scale * 0.45f + legAnim };
    Vector2 footLeft = { kneeLeft.x - 4.0f, kneeLeft.y + r * scale * 0.35f };
    DrawLineEx(hipLeft, kneeLeft, 2.5f, { 210, 215, 205, 255 });
    DrawLineEx(kneeLeft, footLeft, 2.5f, { 210, 215, 205, 255 });
    DrawCircleV(footLeft, 3.5f, BLACK);
    Vector2 hipRight = { skelPos.x + r * scale * 0.3f, skelPos.y + r * scale * 0.75f };
    Vector2 kneeRight = { hipRight.x + 3.0f, hipRight.y + r * scale * 0.45f - legAnim };
    Vector2 footRight = { kneeRight.x + 4.0f, kneeRight.y + r * scale * 0.35f };
    DrawLineEx(hipRight, kneeRight, 2.5f, { 210, 215, 205, 255 });
    DrawLineEx(kneeRight, footRight, 2.5f, { 210, 215, 205, 255 });
    DrawCircleV(footRight, 3.5f, BLACK);

    Vector2 skullPos = { skelPos.x, skelPos.y - r * scale * 0.95f };
    DrawCircleV(skullPos, r * scale * 0.7f, { 255, 255, 250, 255 });
    DrawCircleLinesV(skullPos, r * scale * 0.7f, BLACK);
    DrawTriangle(
        { skullPos.x - r * scale * 0.5f, skullPos.y - r * scale * 0.4f },
        { skullPos.x - r * scale * 0.7f, skullPos.y - r * scale * 0.8f },
        { skullPos.x - r * scale * 0.25f, skullPos.y - r * scale * 0.5f },
        { 210, 215, 205, 255 }
    );
    DrawTriangle(
        { skullPos.x + r * scale * 0.5f, skullPos.y - r * scale * 0.4f },
        { skullPos.x + r * scale * 0.7f, skullPos.y - r * scale * 0.8f },
        { skullPos.x + r * scale * 0.25f, skullPos.y - r * scale * 0.5f },
        { 210, 215, 205, 255 }
    );
    Rectangle jawRect = { skullPos.x - r * scale * 0.4f, skullPos.y + r * scale * 0.1f, r * scale * 0.8f, r * scale * 0.35f };
    DrawRectangleRounded(jawRect, 0.3f, 4, { 235, 238, 230, 255 });
    DrawRectangleRoundedLinesEx(jawRect, 0.3f, 4, 1.5f, BLACK);
    DrawCircleV({ skullPos.x - r * scale * 0.25f, skullPos.y - r * scale * 0.05f }, r * scale * 0.18f, BLACK);
    DrawCircleV({ skullPos.x + r * scale * 0.25f, skullPos.y - r * scale * 0.05f }, r * scale * 0.18f, BLACK);
    DrawCircleV({ skullPos.x - r * scale * 0.25f, skullPos.y - r * scale * 0.05f }, r * scale * 0.08f, RED);
    DrawCircleV({ skullPos.x + r * scale * 0.25f, skullPos.y - r * scale * 0.05f }, r * scale * 0.08f, RED);
    Vector2 swordBase = { skelPos.x + r * scale * 0.55f, skelPos.y - r * scale * 0.1f };
    Vector2 swordTip = { skelPos.x + r * scale * 1.8f, skelPos.y - r * scale * 1.8f };
    DrawLineEx(swordBase, swordTip, 4.0f, DARKGRAY);
    DrawLineEx(swordBase, swordTip, 2.0f, LIGHTGRAY);
    DrawLineEx(swordBase, swordTip, 0.8f, WHITE);
    DrawCircleV({ swordBase.x + 2.0f, swordBase.y + 2.0f }, 3.0f, GOLD);
    DrawLineEx(
        { swordBase.x - r * scale * 0.25f, swordBase.y + r * scale * 0.15f },
        { swordBase.x + r * scale * 0.25f, swordBase.y + r * scale * 0.35f },
        3.0f, GOLD
    );
}

void EnemyManager::DrawBoss(Vector2 p, float r, float time) {
    float rot = time * 2.0f;
    DrawPoly(p, 6, r * 1.4f, rot, MAROON);
    DrawPolyLines(p, 6, r * 1.4f, rot, BLACK);
    DrawCircleV(p, r * 0.65f, { 30, 20, 40, 255 });
    DrawCircleLinesV(p, r * 0.65f, GOLD);
    DrawCircleV(p, r * 0.35f + sinf(time * 6.0f) * 2.0f, GOLD);
    DrawTriangle({ p.x - 10.0f, p.y - r - 0.8f }, { p.x - 18.0f, p.y - r - 6.0f }, { p.x - 4.0f, p.y - r + 0.5f }, DARKGRAY);
    DrawTriangle({ p.x + 10.0f, p.y - r - 0.8f }, { p.x + 18.0f, p.y - r - 6.0f }, { p.x + 4.0f, p.y - r + 0.5f }, DARKGRAY);
}

void EnemyManager::DrawNecromancien(Vector2 p, float r, float time) {
    DrawCircleV(p, r, PURPLE);
    DrawCircleLinesV(p, r, BLACK);
    DrawCircleSector(p, r * 1.1f, 180.0f, 360.0f, 8, { 50, 20, 70, 255 });
    float floatOrb = sinf(time * 10.0f) * 3.0f;
    DrawCircleV({ p.x, p.y - r - 6.0f + floatOrb }, 3.5f, GREEN);
}

void EnemyManager::DrawAssassin(Vector2 p, float r, float time) {
    (void)time;
    DrawCircleV(p, r, DARKGRAY);
    DrawCircleLinesV(p, r, BLACK);
    DrawRectangle(static_cast<int>(p.x - 4.0f), static_cast<int>(p.y - 2.0f), 8, 3, RED);
    DrawLineEx({ p.x - r - 4.0f, p.y }, { p.x - r, p.y + 4.0f }, 2.0f, LIGHTGRAY);
}

void EnemyManager::DrawGolem(Vector2 p, float r, float time) {
    Rectangle golemBox = { p.x - r, p.y - r, r * 2.0f, r * 2.0f };
    DrawRectangleRounded(golemBox, 0.2f, 4, GRAY);
    DrawRectangleRoundedLinesEx(golemBox, 0.2f, 4, 2.0f, BLACK);
    float lavaPulse = 0.5f + sinf(time * 6.0f) * 0.5f;
    DrawLineEx({ p.x - 4.0f, p.y - 6.0f }, { p.x + 2.0f, p.y + 4.0f }, 2.5f, Fade(ORANGE, lavaPulse));
}

void EnemyManager::DrawAraignee(Vector2 p, float r, float time) {
    DrawCircleV(p, r * 0.8f, BROWN);
    DrawCircleLinesV(p, r * 0.8f, BLACK);
    float legAnim = sinf(time * 20.0f) * 3.0f;
    DrawLineEx({ p.x - r, p.y }, { p.x - r * 1.8f, p.y + r + legAnim }, 1.5f, BLACK);
    DrawLineEx({ p.x + r, p.y }, { p.x + r * 1.8f, p.y + r - legAnim }, 1.5f, BLACK);
}

void EnemyManager::DrawShaman(Vector2 p, float r, float time) {
    (void)time;
    DrawCircleV(p, r, DARKGREEN);
    DrawCircleLinesV(p, r, BLACK);
    DrawTriangle({ p.x, p.y - r - 6.0f }, { p.x - 4.0f, p.y - r }, { p.x + 4.0f, p.y - r }, GOLD);
    DrawLineEx({ p.x + r * 0.8f, p.y - r }, { p.x + r * 0.8f, p.y + r }, 2.0f, BROWN);
    DrawCircleV({ p.x + r * 0.8f, p.y - r - 2.0f }, 2.5f, SKYBLUE);
}

void EnemyManager::DrawDragonnet(Vector2 p, float r, float time) {
    Vector2 flyPos = { p.x, p.y - 14.0f + sinf(time * 15.0f) * 3.0f };
    float wingAngle = sinf(time * 30.0f) * 10.0f;
    DrawCircleV(flyPos, r, ORANGE);
    DrawCircleLinesV(flyPos, r, BLACK);
    DrawTriangle({ flyPos.x - r * 1.8f, flyPos.y + wingAngle }, { flyPos.x, flyPos.y - r * 0.5f }, { flyPos.x, flyPos.y + r * 0.5f }, RED);
    DrawTriangle({ flyPos.x + r * 1.8f, flyPos.y + wingAngle }, { flyPos.x, flyPos.y - r * 0.5f }, { flyPos.x, flyPos.y + r * 0.5f }, RED);
    DrawCircleV({ flyPos.x - r + 2.0f, flyPos.y }, 2.0f, YELLOW);
}

std::vector<Enemy>& EnemyManager::GetEnemiesRef() {
    return m_enemies;
}

void EnemyManager::Update() {
    const float dt = GetFrameTime();
    const int lastWaypointIndex = static_cast<int>(m_cachedWaypoints.size()) - 1;

    for (auto& e : m_enemies) {
        if (!e.active) continue;

        e.hp = e.health;

        if (e.health <= 0.0f) {
            e.active = false;
            continue;
        }

        if (!m_cachedWaypoints.empty() && e.currentWaypointIndex < lastWaypointIndex) {
            Vector2 target = m_cachedWaypoints[e.currentWaypointIndex + 1];
            Vector2 dir = Vector2Subtract(target, e.position);
            float dist = Vector2Length(dir);
            float moveStep = e.speed * e.speedMultiplier * dt;

            if (dist <= moveStep) {
                e.position = target;
                e.currentWaypointIndex++;
            } else if (dist > 0.0001f) {
                e.position = Vector2Add(e.position, Vector2Scale(dir, moveStep / dist));
            }
        } else {
            e.active = false;
        }

        e.speedMultiplier = 1.0f;
    }

    m_enemies.erase(
        std::remove_if(m_enemies.begin(), m_enemies.end(), [](const Enemy& e) { return !e.active; }),
        m_enemies.end()
    );
}