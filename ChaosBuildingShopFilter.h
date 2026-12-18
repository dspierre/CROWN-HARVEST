//
// Created by pmboulnois on 04/12/2026.
//

#ifndef UNTITLED2_CHAOSBUILDINGSHOPFILTER_H
#define UNTITLED2_CHAOSBUILDINGSHOPFILTER_H

#endif //UNTITLED2_CHAOSBUILDINGSHOPFILTER_H
#pragma once
#include "ChaosBuildingsConfig.h"
#include <string>
#include <vector>

struct ShopCardView {
    std::string baseName;
    std::string displayName;
    std::string roleText;
    std::string unitHint;
    bool isBlackMarketChaos = false;
    bool isChaosEquivalent = false;

    // Position calculée dans la grille
    int col = 0;
    int row = 0;
    float x = 0.0f;
    float y = 0.0f;
};

struct GridLayoutConfig {
    int columns = 4;
    float startX = 40.0f;
    float startY = 120.0f;
    float cardWidth = 280.0f;
    float cardHeight = 140.0f;
    float gapX = 20.0f;
    float gapY = 20.0f;
};

namespace ChaosBuildingShopFilter {

// Construit la liste filtrée et repositionnée pour la boutique
inline std::vector<ShopCardView> BuildFilteredCards(
    const std::vector<ShopCardView>& sourceCards,
    bool isChaos,
    const GridLayoutConfig& layout
) {
    std::vector<ShopCardView> result;
    result.reserve(sourceCards.size());

    for (const auto& src : sourceCards) {
        ShopCardView card = src;

        if (isChaos) {
            ChaosCardAction action = ChaosBuildingsConfig::GetActionForBuilding(src.baseName);
            if (action == ChaosCardAction::Remove) {
                continue; // Supprimé uniquement pour le Chaos
            }

            ChaosBuildingDisplayInfo info = ChaosBuildingsConfig::GetDisplayInfo(src.baseName, action);
            card.displayName = info.displayName;
            if (!info.roleDescription.empty()) {
                card.roleText = info.roleDescription;
            }
            card.unitHint = info.unitHint;
            card.isBlackMarketChaos = info.isBlackMarketChaos;
            card.isChaosEquivalent = info.isChaosEquivalent;
        }

        // Recalcul de la position dans la grille sur les cartes retenues uniquement
        const int index = static_cast<int>(result.size());
        card.col = index % layout.columns;
        card.row = index / layout.columns;
        card.x = layout.startX + card.col * (layout.cardWidth + layout.gapX);
        card.y = layout.startY + card.row * (layout.cardHeight + layout.gapY);

        result.push_back(card);
    }

    return result;
}

} // namespace ChaosBuildingShopFilter