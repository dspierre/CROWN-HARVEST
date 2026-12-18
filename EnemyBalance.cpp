#include "EnemyBalance.h"
#include <algorithm>

EnemyBaseStats GetEnemyBaseStats(EnemyType type) {
    switch (type) {
        case EnemyType::GOBELIN:
            return { 90.0f,    95.0f,  12.0f, LIME,       5  };
        case EnemyType::SQUELETTE:
            return { 75.0f,    110.0f, 10.0f, LIGHTGRAY,  6  };
        case EnemyType::ORC:
            return { 160.0f,   78.0f,  15.0f, DARKGREEN,  9  };
        case EnemyType::HARPYE:
            return { 85.0f,    125.0f, 11.0f, SKYBLUE,    7  };
        case EnemyType::ASSASSIN:
            return { 95.0f,    130.0f, 10.0f, DARKPURPLE, 8  };
        case EnemyType::ARAIGNEE:
            return { 105.0f,   102.0f, 12.0f, BROWN,      7  };
        case EnemyType::DRAGONNET:
            return { 145.0f,   100.0f, 14.0f, ORANGE,     10 };
        case EnemyType::NECROMANCIEN:
            return { 135.0f,   74.0f,  13.0f, VIOLET,     11 };
        case EnemyType::SHAMAN:
            return { 140.0f,   76.0f,  13.0f, GOLD,       11 };
        case EnemyType::GOLEM:
            return { 350.0f,   52.0f,  20.0f, GRAY,       18 };
        case EnemyType::BOSS:
            return { 460.0f,   54.0f,  24.0f, MAROON,     25 };
        case EnemyType::BOSS_GEANT:
            return { 920.0f,   42.0f,  28.0f, RED,        45 };
        default:
            return { 90.0f,    95.0f,  12.0f, LIME,       5  };
    }
}

float GetEnemyScaledHealth(EnemyType type, int levelNumber) {
    const int safeLevel = std::max(1, levelNumber);
    const EnemyBaseStats stats = GetEnemyBaseStats(type);

    float scale = 1.0f;
    if (type == EnemyType::BOSS || type == EnemyType::BOSS_GEANT || type == EnemyType::GOLEM) {
        scale = 1.0f + (static_cast<float>(safeLevel - 1) * 0.20f);
    } else {
        scale = 1.0f + (static_cast<float>(safeLevel - 1) * 0.15f);
    }

    return stats.baseHealth * scale;
}