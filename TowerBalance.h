#pragma once

#include "Types.h"
#include "LevelManager.h"

struct TowerBaseStats {
    int cost = 100;
    float damage = 25.0f;
    float fireRate = 1.0f;   // tirs par seconde
    float range = 160.0f;
    float splashRadius = 0.0f; // superieur a 0 pour MORTAR / MINES / PLASMA
    float slowFactor = 1.0f;   // inferieur a 1.0f pour CRYO (ex. 0.65f = -35% vitesse)
};

TowerBaseStats GetTowerBaseStats(TowerType type);
int GetEffectiveTowerCost(TowerType type, const LevelManager& levelManager);
float GetEffectiveTowerDamage(TowerType type, const LevelManager& levelManager);
float GetEffectiveTowerFireRate(TowerType type, const LevelManager& levelManager);