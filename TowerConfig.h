#pragma once

#include <string>
#include "Types.h"

struct TowerConfig {
    TowerType type;
    std::string name;
    float collisionRadius;
    float attackRange;
    float damage;
    float fireRate;
    int buildCost;
};

class TowerCatalog {
public:
    static const TowerConfig& GetConfig(TowerType type);
};