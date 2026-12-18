#ifndef RANGED_UNIT_DATA_ELFE_H
#define RANGED_UNIT_DATA_ELFE_H

#include <string>
#include <vector>
#include "RangedUnitData.h"

enum class ElfRangedUnitType {
    ECLAIREUR_AETHELGARD,
    ARCHER_LONG_ARC_SYLVESTRE,
    SENTINELLE_ETOILE_D_ARGENT,
    COUNT
};

struct ElfRangedUnitInfo {
    ElfRangedUnitType type = ElfRangedUnitType::ECLAIREUR_AETHELGARD;
    std::string name;
    std::string roleLabel;
    std::string description;
    UnitCost cost;
    RangedUnitStats stats;
    float moveSpeed = 135.0f;
    float attackCooldown = 1.05f;
    float range = 310.0f;
    float damage = 18.0f;
    bool isElite = false;
};

class ElfRangedUnitDatabase {
public:
    [[nodiscard]] static const ElfRangedUnitInfo& GetInfo(ElfRangedUnitType type);
    [[nodiscard]] static const std::vector<ElfRangedUnitInfo>& GetAllUnits();
    [[nodiscard]] static int GetCount();
};

#endif // RANGED_UNIT_DATA_ELFE_H