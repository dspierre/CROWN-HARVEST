//
// Created by pmboulnois on 20/11/2026.
//
#ifndef UNTITLED2_ENEMYBALANCE_H
#define UNTITLED2_ENEMYBALANCE_H
#endif //UNTITLED2_ENEMYBALANCE_H
#pragma once
#include "raylib.h"
#include "Types.h"

struct EnemyBaseStats {
    float baseHealth = 100.0f;
    float baseSpeed = 95.0f;
    float radius = 12.0f;
    Color color = LIME;
    int waveGoldReward = 5;
};

EnemyBaseStats GetEnemyBaseStats(EnemyType type);
float GetEnemyScaledHealth(EnemyType type, int levelNumber);