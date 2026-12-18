//
// Created by pmboulnois on 17/12/2026.
//

#ifndef UNTITLED2_ELVENTREANTSYSTEM_H
#define UNTITLED2_ELVENTREANTSYSTEM_H

#endif //UNTITLED2_ELVENTREANTSYSTEM_H

#pragma once

#include "ElvenTreantData.h"
#include "EnemyManager.h"   // pour Enemy
#include <vector>

class ElvenTreantSystem {
public:
    void Clear();
    bool CanAfford(ElvenTreantType type, int gold, int ether, int wood, int stoneOrSap) const;
    bool SummonTreant(ElvenTreantType type, Vector2 pos, int& gold, int& ether, int& wood, int& stoneOrSap);
    void Update(float dt, float speedMultiplier, std::vector<Enemy>& enemies);
    void Draw() const;

    // 1.0 = vitesse normale, 0.65 = ralenti de 35 %
    float GetSlowMultiplier(Vector2 enemyPos) const;

    const std::vector<ElvenTreantInstance>& GetTreants() const { return m_treants; }

private:
    struct Zone {
        Vector2 position;
        float remaining;
        float dps;
        float slow;
    };

    void DrawSingleTreant(const ElvenTreantInstance& t) const;

    int m_nextId = 1;
    std::vector<ElvenTreantInstance> m_treants;
    std::vector<Zone> m_zones;
};