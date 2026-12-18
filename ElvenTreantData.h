//
// Created by pmboulnois on 17/12/2026.
//

#ifndef UNTITLED2_ELVENTREANTDATA_H
#define UNTITLED2_ELVENTREANTDATA_H

#endif //UNTITLED2_ELVENTREANTDATA_H
#pragma once

#include <string>
#include <vector>

extern "C" {
#include "raylib.h"
}

enum class ElvenTreantType {
    TREANT_ETHER,       // Ancien des Frondes
    TREANT_BASTION,     // Rempart de Sève
    TREANT_ESTUAIRES    // Gardien des Marées Douces
};

// Ordre : { Or, Éther, Bois, Pierre/Sève }
struct ElvenTreantCost {
    int gold = 0;
    int ether = 0;
    int wood = 0;
    int stoneOrSap = 0;
};

struct ElvenTreantInfo {
    ElvenTreantType type = ElvenTreantType::TREANT_ETHER;
    std::string name;
    std::string title;
    float maxHp = 950.0f;
    float baseDamage = 45.0f;
    float attacksPerSecond = 0.65f;
    float directAbilityDamage = 0.0f;
    float zoneDps = 0.0f;
    float zoneDuration = 0.0f;
    float physicalArmor = 0.20f; // 0.0 à 1.0 (ex. 0.45 = 45%)
    float magicResistance = 0.20f;
    float moveSpeed = 70.0f;
    float wetTerrainBonusSpeed = 0.0f;
    float slowFactor = 0.0f;
    float slowDuration = 0.0f;
    ElvenTreantCost cost;
};

struct ElvenTreantInstance {
    int id = 0;
    ElvenTreantType type = ElvenTreantType::TREANT_ETHER;
    Vector2 position{ 0.0f, 0.0f };
    float hp = 950.0f;
    float maxHp = 950.0f;
    float attackCooldown = 0.0f;
    float abilityCooldown = 0.0f;
    float zoneTimer = 0.0f;
    float animPhase = 0.0f;
    bool rooted = false;
};

class ElvenTreantDatabase {
public:
    static const std::vector<ElvenTreantInfo>& GetAllTreants();
    static const ElvenTreantInfo& GetInfo(ElvenTreantType type);
};