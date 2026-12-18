//
// Created for Chaos Barracks variants
//
#ifndef CHAOS_BARRACKS_DATA_H
#define CHAOS_BARRACKS_DATA_H
#include "RangedUnitData.h"
#include <string>
#include <vector>
enum class ChaosMarauderType {
    BLOOD_MARAUDER,      // Maraudeur Sanglant (Base)
    BLOOD_REAVER_RAIDER, // Écorcheur / Pillard Sanglant
    BLOOD_BERSERKER,     // Berserker Sanglant
    RAGGED_FANATIC,      // Maraudeur en Haillons / Fanatique
    COUNT
};

struct ChaosMarauderStats {
    int maxHealth;
    int damage;
    int armor;
    float armorPenetration; // Ex: 0.25f = 25% d'armure ignoree
    float moveSpeed;
    float attackCooldown;
    float lowHpDamageBonus; // Bonus de puissance/cadence quand les PV baissent
    int lootGoldBonus;      // Bonus d'or au pillage / raid
};

struct ChaosMarauderInfo {
    ChaosMarauderType type;
    RangedFaction faction;
    std::string name;
    std::string role;
    std::string behavior;
    std::string visuals;
    UnitCost cost;
    ChaosMarauderStats stats;
};

class ChaosMarauderDatabase {
public:
    [[nodiscard]] static const ChaosMarauderInfo& GetInfo(ChaosMarauderType type);
    [[nodiscard]] static const std::vector<ChaosMarauderInfo>& GetAllVariants();
    [[nodiscard]] static std::vector<ChaosMarauderInfo> GetVariantsForFaction(RangedFaction faction);
};

#endif // CHAOS_BARRACKS_DATA_H