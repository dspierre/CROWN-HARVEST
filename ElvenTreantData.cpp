//
// Created by pmboulnois on 17/12/2026.
//
#include "ElvenTreantData.h"
#include <stdexcept>

namespace {
const std::vector<ElvenTreantInfo>& BuildTreants() {
    static const std::vector<ElvenTreantInfo> treants = {
        {
            ElvenTreantType::TREANT_ETHER,
            "Tréant d'Éther",
            "Ancien des Frondes",
            950.0f,   // maxHp
            45.0f,    // baseDamage
            0.65f,    // attacksPerSecond
            0.0f,     // directAbilityDamage
            25.0f,    // zoneDps (Impulsion d'éther)
            4.5f,     // zoneDuration
            0.20f,    // physicalArmor (20%)
            0.65f,    // magicResistance (65%)
            82.0f,    // moveSpeed (Moyenne)
            0.0f,     // wetTerrainBonusSpeed
            0.35f,    // slowFactor (-35% vitesse)
            4.5f,     // slowDuration
            ElvenTreantCost{ 260, 60, 300, 0 }
        },
        {
            ElvenTreantType::TREANT_BASTION,
            "Tréant de Bastion",
            "Rempart de Sève",
            1650.0f,  // maxHp
            85.0f,    // baseDamage
            0.50f,    // attacksPerSecond
            110.0f,   // directAbilityDamage (Écrasement sismique)
            15.0f,    // zoneDps
            3.0f,     // zoneDuration
            0.45f,    // physicalArmor (45%)
            0.25f,    // magicResistance (25%)
            54.0f,    // moveSpeed (Lente)
            0.0f,     // wetTerrainBonusSpeed
            0.40f,    // slowFactor (-40% vitesse)
            3.0f,     // slowDuration
            ElvenTreantCost{ 340, 0, 420, 50 }
        },
        {
            ElvenTreantType::TREANT_ESTUAIRES,
            "Tréant des Estuaires",
            "Gardien des Marées Douces",
            1200.0f,  // maxHp
            55.0f,    // baseDamage
            0.75f,    // attacksPerSecond
            0.0f,     // directAbilityDamage
            30.0f,    // zoneDps (Vague de vase & racines)
            5.0f,     // zoneDuration
            0.30f,    // physicalArmor (30%)
            0.35f,    // magicResistance (35%)
            84.0f,    // moveSpeed (Moyenne)
            32.0f,    // wetTerrainBonusSpeed (en zone humide/littorale)
            0.50f,    // slowFactor (-50% vitesse en vase/eau)
            5.0f,     // slowDuration
            ElvenTreantCost{ 290, 30, 350, 25 }
        }
    };
    return treants;
}
} // namespace

const std::vector<ElvenTreantInfo>& ElvenTreantDatabase::GetAllTreants() {
    return BuildTreants();
}

const ElvenTreantInfo& ElvenTreantDatabase::GetInfo(ElvenTreantType type) {
    for (const auto& info : BuildTreants()) {
        if (info.type == type) {
            return info;
        }
    }
    throw std::out_of_range("Type de Tréant elfique inconnu");
}