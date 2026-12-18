#include "TowerBalance.h"
#include <algorithm>
#include <cmath>

TowerBaseStats GetTowerBaseStats(TowerType type) {
    switch (type) {
        case TowerType::ARCHER:
            return { 75,   28.0f,  1.95f, 195.0f,  0.0f, 1.0f  }; // DPS ~54.6 (rapide et réactif)
        case TowerType::CRYO:
            return { 90,   18.0f,  1.25f, 170.0f, 70.0f, 0.58f }; // Ralentit plus (-42%) + zone
        case TowerType::MINES:
            return { 80,   80.0f,  0.55f, 150.0f, 80.0f, 1.0f  }; // Gros burst de zone
        case TowerType::ARCANE:
            return { 120,  65.0f,  1.30f, 190.0f,  0.0f, 1.0f  }; // DPS ~84.5 (polyvalent solide)
        case TowerType::BALISTA:
            return { 135,  125.0f, 0.72f, 235.0f,  0.0f, 1.0f  }; // DPS ~90.0 (lourd / perce-gros)
        case TowerType::MORTAR:
            return { 150,  95.0f,  0.55f, 240.0f, 95.0f, 1.0f  }; // Artillerie de zone efficace
        case TowerType::TESLA:
            return { 170,  48.0f,  1.65f, 185.0f, 75.0f, 1.0f  }; // DPS ~79.2 (multi-cibles nerveux)
        case TowerType::PLASMA:
            return { 210,  185.0f, 0.88f, 210.0f, 60.0f, 1.0f  }; // DPS ~162.8 (vraie frappe d'élite)
        case TowerType::NONE:
        default:
            return { 0,    0.0f,   0.0f,  0.0f,    0.0f, 1.0f  };
    }
}

int GetEffectiveTowerCost(TowerType type, const LevelManager& levelManager) {
    const TowerBaseStats stats = GetTowerBaseStats(type);
    const float scaledCost = static_cast<float>(stats.cost) * levelManager.GetTowerCostMultiplier();
    return std::max(10, static_cast<int>(std::round(scaledCost)));
}

float GetEffectiveTowerDamage(TowerType type, const LevelManager& levelManager) {
    const TowerBaseStats stats = GetTowerBaseStats(type);
    return stats.damage * levelManager.GetDamageMultiplier();
}

float GetEffectiveTowerFireRate(TowerType type, const LevelManager& levelManager) {
    const TowerBaseStats stats = GetTowerBaseStats(type);
    return stats.fireRate * levelManager.GetAttackSpeedMultiplier();
}