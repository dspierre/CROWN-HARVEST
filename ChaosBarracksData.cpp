#include "ChaosBarracksData.h"

#include <stdexcept>

namespace {
const std::vector<ChaosMarauderInfo>& BuildVariants() {
    static const std::vector<ChaosMarauderInfo> kVariants = {
        ChaosMarauderInfo{
            ChaosMarauderType::BLOOD_MARAUDER,
            RangedFaction::CHAOS, // À adapter selon les valeurs de ton enum RangedFaction
            "Maraudeur Sanglant",
            "Infanterie de choc polyvalente",
            "Avance au corps-a-corps et harcele les lignes ennemies.",
            "Armure sombre marque de sang et violet rituel.",
            UnitCost{ 75, 20, 0, 1 },
            ChaosMarauderStats{ 150, 26, 2, 0.20f, 1.20f, 1.05f, 0.15f, 8 }
        },
        ChaosMarauderInfo{
            ChaosMarauderType::BLOOD_REAVER_RAIDER,
            RangedFaction::CHAOS,
            "Ecorcheur / Pillard Sanglant",
            "Raider rapide specialise dans le pillage",
            "Contourne rapidement et rapporte de l'or supplementaire sur les victimes.",
            "Lames croisees, foulard rouge sang et allure agile.",
            UnitCost{ 95, 25, 0, 1 },
            ChaosMarauderStats{ 125, 30, 1, 0.25f, 1.45f, 0.90f, 0.20f, 18 }
        },
        ChaosMarauderInfo{
            ChaosMarauderType::BLOOD_BERSERKER,
            RangedFaction::CHAOS,
            "Berserker Sanglant",
            "Frappe lourde et rage quand les PV baissent",
            "Inflige de lourds degats et gagne en puissance/cadence quand il est blesse.",
            "Colosse en furie, hache a deux mains et aura rouge sombre.",
            UnitCost{ 130, 35, 10, 2 },
            ChaosMarauderStats{ 210, 44, 3, 0.35f, 1.15f, 1.15f, 0.45f, 12 }
        },
        ChaosMarauderInfo{
            ChaosMarauderType::RAGGED_FANATIC,
            RangedFaction::CHAOS,
            "Maraudeur en Haillons / Fanatique",
            "Unite de masse peu couteuse",
            "Arrive en groupe pour saturer et retenir les ennemis.",
            "Haillons sombres, lueur violette et frenesie collective.",
            UnitCost{ 60, 10, 0, 1 },
            ChaosMarauderStats{ 95, 18, 0, 0.10f, 1.30f, 0.95f, 0.25f, 5 }
        }
    };
    return kVariants;
}
} // namespace

const ChaosMarauderInfo& ChaosMarauderDatabase::GetInfo(ChaosMarauderType type) {
    const auto& variants = BuildVariants();
    for (const auto& info : variants) {
        if (info.type == type) {
            return info;
        }
    }
    return variants.front();
}

const std::vector<ChaosMarauderInfo>& ChaosMarauderDatabase::GetAllVariants() {
    return BuildVariants();
}

std::vector<ChaosMarauderInfo> ChaosMarauderDatabase::GetVariantsForFaction(RangedFaction faction) {
    std::vector<ChaosMarauderInfo> result;
    for (const auto& info : BuildVariants()) {
        if (info.faction == faction) {
            result.push_back(info);
        }
    }
    return result;
}