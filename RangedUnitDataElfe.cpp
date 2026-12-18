//
// Created by pmboulnois on 06/12/2026.
//
#include "RangedUnitDataElfe.h"
#include <stdexcept>

namespace {

const std::vector<ElfRangedUnitInfo>& BuildElfRangedUnits() {
    static const std::vector<ElfRangedUnitInfo> units = {
        // 1. ARCHER DE BASE — Éclaireur d'Aethelgard
        ElfRangedUnitInfo{
            ElfRangedUnitType::ECLAIREUR_AETHELGARD,
            "Eclaireur d'Aethelgard",
            "Base",
            "Archer agile et rapide ideal pour harceler les cibles legeres et securiser les flancs.",
            UnitCost{ 45, 0, 25, 1 }, // gold, stone, wood, food
            RangedUnitStats{
                95,     // maxHealth
                14,     // damage
                0.15f,  // armorPenetration
                175.0f, // range
                0.87f,  // attackCooldown (~1.15 tir/s)
                115.0f, // moveSpeed
                620     // projectileSpeed
            },
            115.0f, // moveSpeed
            0.87f,  // attackCooldown
            175.0f, // range
            14.0f,  // damage
            false   // isElite
        },

        // 2. ARCHER MOYEN — Archer Long-Arc Sylvestre
        ElfRangedUnitInfo{
            ElfRangedUnitType::ARCHER_LONG_ARC_SYLVESTRE,
            "Archer Long-Arc Sylvestre",
            "Moyen",
            "Tireur sylvestre a longue portee doté d'un arc renforce perçant les armures intermediaires.",
            UnitCost{ 85, 10, 55, 2 }, // gold, stone, wood, food
            RangedUnitStats{
                135,    // maxHealth
                34,     // damage
                0.45f,  // armorPenetration
                245.0f, // range
                1.25f,  // attackCooldown (0.80 tir/s)
                95.0f,  // moveSpeed
                740     // projectileSpeed
            },
            95.0f,  // moveSpeed
            1.25f,  // attackCooldown
            245.0f, // range
            34.0f,  // damage
            false   // isElite
        },

        // 3. ARCHER ELITE DEVASTATEUR — Sentinelle Étoile-d'Argent
        ElfRangedUnitInfo{
            ElfRangedUnitType::SENTINELLE_ETOILE_D_ARGENT,
            "Sentinelle Etoile-d'Argent",
            "Elite devastatrice",
            "Maitresse de l'arc lunaire aux tirs devastateurs capables de briser les blindages lourds et les boss.",
            UnitCost{ 160, 35, 95, 3 }, // gold, stone, wood, food
            RangedUnitStats{
                210,    // maxHealth
                85,     // damage
                0.75f,  // armorPenetration
                290.0f, // range
                1.92f,  // attackCooldown (~0.52 tir/s)
                85.0f,  // moveSpeed
                880     // projectileSpeed
            },
            85.0f,  // moveSpeed
            1.92f,  // attackCooldown
            290.0f, // range
            85.0f,  // damage
            true    // isElite
        }
    };
    return units;
}

} // namespace
const ElfRangedUnitInfo& ElfRangedUnitDatabase::GetInfo(ElfRangedUnitType type) {
    const auto& units = BuildElfRangedUnits();
    const size_t idx = static_cast<size_t>(type);
    if (idx >= units.size()) {
        throw std::out_of_range("ElfRangedUnitType hors limites dans ElfRangedUnitDatabase::GetInfo");
    }
    return units[idx];
}
const std::vector<ElfRangedUnitInfo>& ElfRangedUnitDatabase::GetAllUnits() {
    return BuildElfRangedUnits();
}
int ElfRangedUnitDatabase::GetCount() {
    return static_cast<int>(BuildElfRangedUnits().size());
}