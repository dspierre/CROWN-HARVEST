#ifndef RANGED_UNIT_DATA_H
#define RANGED_UNIT_DATA_H

#include <string>
#include <vector>

enum class RangedUnitType {
    ARCHER,
    LONGBOWMAN,
    ARBALETRIER,
    ECLAIREUR,
    ARQUEBUSIER,
    COUNT, ELFES, NAINS, CHAOS, HOMMES
};

enum class RangedFaction {
    HOMMES,
    ELFES,
    NAINS,
    CHAOS
};

struct UnitCost {
    int gold = 0;
    int stone = 0;
    int wood = 0;
    int food = 0;
};

struct RangedUnitStats {
    int maxHealth = 60;
    int damage = 12;
    float armorPenetration = 0.10f;
    float range = 270.0f;          // En pixels monde
    float attackCooldown = 1.2f;
    float moveSpeed = 100.0f;      // En pixels/s
    int projectileSpeed = 560;
};

struct RangedUnitInfo {
    RangedUnitType type = RangedUnitType::ARCHER;
    RangedFaction faction = RangedFaction::HOMMES;
    std::string name;
    std::string description;
    UnitCost cost;
    RangedUnitStats stats;
    float moveSpeed = 100.0f;
    float attackCooldown = 1.2f;
    float range = 270.0f;
    float damage = 12.0f;
};

class RangedUnitDatabase {
public:
    [[nodiscard]] static const RangedUnitInfo& GetInfo(RangedUnitType type);
    [[nodiscard]] static RangedUnitInfo GetInfoForFaction(RangedFaction faction, RangedUnitType type);
    [[nodiscard]] static const std::vector<RangedUnitInfo>& GetAllUnits();
    [[nodiscard]] static std::vector<RangedUnitInfo> GetUnitsForFaction(RangedFaction faction);
};

#endif // RANGED_UNIT_DATA_H