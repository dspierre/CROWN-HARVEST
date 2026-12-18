//
// Created on 25/11/2026.
//

#include "GameState.h"
#include <algorithm>

void GameState::TriggerLimitBanner(const char* msg, float duration) {
    limitBannerMessage = msg ? msg : "Build limit reached";
    limitBannerTimer = std::max(0.1f, duration);
}

void GameState::UpdateTimers(float dt) {
    if (limitBannerTimer > 0.0f) {
        limitBannerTimer = std::max(0.0f, limitBannerTimer - dt);
    }
}

TowerType GameState::MapBuildingToTowerType(BuildingType bType) {
    switch (bType) {
        case BuildingType::ARCHER_TOWER:
            return TowerType::ARCHER;
        case BuildingType::CANNON_TOWER:
            return TowerType::CANNON;
        case BuildingType::MAGE_TOWER:
            return TowerType::MAGE;
        case BuildingType::FROST_TOWER:
            return TowerType::FROST;
        case BuildingType::LIGHTNING_TOWER:
            return TowerType::LIGHTNING;
        case BuildingType::BOMBARD_TOWER:
            return TowerType::BOMBARD;
        default:
            return TowerType::NONE;
    }
}

int GameState::GetEnemyGoldBounty(EnemyType type) {
    switch (type) {
        case EnemyType::GOBLIN:
            return 8;
        case EnemyType::ORC:
            return 14;
        case EnemyType::WOLF_RIDER:
            return 12;
        case EnemyType::TROLL:
            return 25;
        case EnemyType::DARK_KNIGHT:
            return 30;
        case EnemyType::SIEGE_RAM:
            return 45;
        case EnemyType::WYVERN:
            return 35;
        case EnemyType::NECROMANCER:
            return 40;
        case EnemyType::GOLEM:
            return 55;
        case EnemyType::BOSS_WARLORD:
            return 150;
        default:
            return 10;
    }
}

void GameState::HandleEnemyDefeated(Enemy& enemy, int& gold, float goldGatherMultiplier) {
    if (!enemy.active) {
        return;
    }
    enemy.active = false;
    const float mult = std::max(0.0f, goldGatherMultiplier);
    const int baseBounty = GetEnemyGoldBounty(enemy.type);
    const int gainedGold = std::max(1, static_cast<int>(static_cast<float>(baseBounty) * mult));
    gold += gainedGold;
}

std::vector<Vector2> GameState::CollectExistingTowerPositions(const TowerManager& towerManager) {
    std::vector<Vector2> positions;
    const auto& towers = towerManager.GetTowers();
    positions.reserve(towers.size());
    for (const auto& tower : towers) {
        positions.push_back(tower.position);
    }
    return positions;
}

bool GameState::HasSingleBuildLimitReached(BuildingType type, const BuildingSystem& system) {
    if (type != BuildingType::TOWN_HALL && type != BuildingType::MARKET) {
        return false;
    }

    int count = 0;
    for (const auto& b : system.GetCompletedBuildings()) {
        if (b.type == type) {
            ++count;
        }
    }
    for (const auto& site : system.GetConstructionSites()) {
        if (site.type == type) {
            ++count;
        }
    }
    return count >= 1;
}