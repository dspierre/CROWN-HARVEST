//
// Created by pmboulnois on 04/12/2026.
//

#ifndef UNTITLED2_CHAOSBUILDINGSCONFIG_H
#define UNTITLED2_CHAOSBUILDINGSCONFIG_H

#endif //UNTITLED2_CHAOSBUILDINGSCONFIG_H
#pragma once
#include <string>
#include <vector>

enum class ChaosCardAction {
    Keep,
    Remove,
    ReplaceWithBlackMarket
};

struct ChaosBuildingDisplayInfo {
    std::string displayName;
    std::string roleDescription;
    std::string unitHint;
    bool isBlackMarketChaos = false;
    bool isChaosEquivalent = false;
};

namespace ChaosBuildingsConfig {

// Retourne l'action à appliquer pour un bâtiment donné lorsqu'on joue Chaos
inline ChaosCardAction GetActionForBuilding(const std::string& baseName) {
    if (baseName == "Vigne" ||
        baseName == "Moulin" ||
        baseName == "Boulangerie" ||
        baseName == "Ferme" ||
        baseName == "Fabrique de soie") {
        return ChaosCardAction::Remove;
    }

    if (baseName == "Marché") {
        return ChaosCardAction::ReplaceWithBlackMarket;
    }

    return ChaosCardAction::Keep;
}
// Vérifie directement si le bâtiment est autorisé à la construction / affichage pour le Chaos
inline bool IsBuildingAllowedForChaos(const std::string& baseName) {
    return GetActionForBuilding(baseName) != ChaosCardAction::Remove;
}
// Retourne les textes et indicateurs d'affichage pour le Chaos
inline ChaosBuildingDisplayInfo GetDisplayInfo(const std::string& baseName, ChaosCardAction action) {
    if (action == ChaosCardAction::ReplaceWithBlackMarket) {
        return {
            "Marché noir",
            "Échanges sombres, pactes / Crânes / pillage",
            "Échanges & pactes sombres",
            true,
            true
        };
    }
    if (baseName == "Archerie") {
        return {
            "Archerie du Chaos",
            "Unités à distance (ex. Traqueur du Néant / Traqueur Corrompu)",
            "Traqueur du Néant / Corrompu",
            false,
            true
        };
    }
    if (baseName == "Écurie") {
        return {
            "Écurie du Chaos",
            "Cavalerie / charges (ex. Cavalier du Chaos, Cavalier de l'Apocalypse)",
            "Cavalier du Chaos / de l'Apocalypse",
            false,
            true
        };
    }
    if (baseName == "Caserne") {
        return {
            "Caserne du Chaos",
            "Infanterie agressive du Chaos",
            "Maraudeur Sanglant / Écorcheur",
            false,
            true
        };
    }
    return { baseName, "", "", false, false };
}
} // namespace ChaosBuildingsConfig