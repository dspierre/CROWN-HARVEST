//
// Created by pmboulnois on 06/12/2026.
//
#include "ChaosMarket.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace ChaosMarket {

ChaosMarketSystem::ChaosMarketSystem() {
    BuildDefaultOffers();
}

void ChaosMarketSystem::BuildDefaultOffers() {
    offers_.clear();

    offers_.push_back(ChaosMarketOffer{
        ChaosMarketOfferType::CranesToFavors,
        "Offrande de Cranes -> Faveurs",
        "Convertit des cranes en Faveurs des Dieux Sombres (soutient les demons et cavaliers).",
        5, 0, 0, 0, 0,
        25, 0, 0, 0, 0,
        -1, 0
    });

    offers_.push_back(ChaosMarketOffer{
        ChaosMarketOfferType::CranesToGold,
        "Butin du Marche -> Or",
        "Echange des cranes contre de l'or pour la construction et les troupes.",
        4, 0, 0, 0, 0,
        0, 120, 0, 0, 0,
        -1, 0
    });

    offers_.push_back(ChaosMarketOffer{
        ChaosMarketOfferType::CranesToWood,
        "Bois Corrompu -> Stock de Bois",
        "Obtient du bois de charpente et de siege via le Marche Noir.",
        3, 0, 0, 0, 0,
        0, 0, 90, 0, 0,
        -1, 0
    });

    offers_.push_back(ChaosMarketOffer{
        ChaosMarketOfferType::CranesToStone,
        "Pierres Noires -> Stock de Pierre",
        "Obtient de la pierre sombre pour les bastions et fortifications.",
        3, 0, 0, 0, 0,
        0, 0, 0, 75, 0,
        -1, 0
    });

    offers_.push_back(ChaosMarketOffer{
        ChaosMarketOfferType::CranesToMana,
        "Essence Arcanique -> Mana",
        "Alimente les sorciers et le Seigneur Demoniaque en mana.",
        4, 0, 0, 0, 0,
        0, 0, 0, 0, 45,
        -1, 0
    });

    offers_.push_back(ChaosMarketOffer{
        ChaosMarketOfferType::DarkRelic,
        "Relique des Dieux Sombres",
        "Rituel ponctuel offrant un fort apport de Faveurs et de Mana.",
        12, 50, 0, 0, 0,
        60, 0, 0, 0, 35,
        3, 0
    });

    offers_.push_back(ChaosMarketOffer{
        ChaosMarketOfferType::GateGuardianReinforcement,
        "Renfort du Demon Gardien",
        "Consolide le gardien d'entree avec Faveurs, Or et Mana.",
        10, 40, 20, 0, 0,
        35, 80, 0, 0, 25,
        2, 0
    });
}

void ChaosMarketSystem::ResetOffers() {
    BuildDefaultOffers();
}

void ChaosMarketSystem::AddSkulls(int amount) {
    if (amount > 0) {
        (void)amount;
    }
}

void ChaosMarketSystem::AddFavor(int amount) {
    (void)amount;
}

int ChaosMarketSystem::GetMissingSkulls(std::size_t index, const ChaosResourcePool& pool) const {
    if (index >= offers_.size()) {
        return 0;
    }
    return std::max(0, offers_[index].skullCost - pool.skulls);
}

bool ChaosMarketSystem::CanBuyOffer(std::size_t index, const ChaosResourcePool& pool) const {
    if (index >= offers_.size()) {
        return false;
    }
    const ChaosMarketOffer& offer = offers_[index];
    if (offer.maxPurchases >= 0 && offer.purchasesDone >= offer.maxPurchases) {
        return false;
    }
    if (pool.skulls < offer.skullCost) {
        return false;
    }
    if (pool.gold < offer.goldCost ||
        pool.wood < offer.woodCost ||
        pool.stone < offer.stoneCost ||
        pool.mana < offer.manaCost) {
        return false;
    }
    return true;
}

ChaosMarketTradeResult ChaosMarketSystem::ExecuteOffer(std::size_t index,
                                                     ChaosResourcePool& pool,
                                                     std::string& outMessage) {
    if (index >= offers_.size()) {
        outMessage = GetTradeResultMessage(ChaosMarketTradeResult::InvalidOffer);
        return ChaosMarketTradeResult::InvalidOffer;
    }

    ChaosMarketOffer& offer = offers_[index];

    if (offer.maxPurchases >= 0 && offer.purchasesDone >= offer.maxPurchases) {
        outMessage = GetTradeResultMessage(ChaosMarketTradeResult::LimitReached);
        return ChaosMarketTradeResult::LimitReached;
    }

    if (pool.skulls < offer.skullCost) {
        outMessage = GetTradeResultMessage(ChaosMarketTradeResult::NotEnoughSkulls);
        return ChaosMarketTradeResult::NotEnoughSkulls;
    }

    if (pool.gold < offer.goldCost ||
        pool.wood < offer.woodCost ||
        pool.stone < offer.stoneCost ||
        pool.mana < offer.manaCost) {
        outMessage = GetTradeResultMessage(ChaosMarketTradeResult::NotEnoughResources);
        return ChaosMarketTradeResult::NotEnoughResources;
    }

    pool.skulls -= offer.skullCost;
    pool.gold -= offer.goldCost;
    pool.wood -= offer.woodCost;
    pool.stone -= offer.stoneCost;
    pool.mana -= offer.manaCost;

    pool.favor += offer.favorGain;
    pool.gold += offer.goldGain;
    pool.wood += offer.woodGain;
    pool.stone += offer.stoneGain;
    pool.mana += offer.manaGain;

    offer.purchasesDone += 1;
    pool.RefreshSupernaturalState();

    char buf[192]{};
    std::snprintf(buf, sizeof(buf), "Echange effectue : %s", offer.name.c_str());
    outMessage = buf;
    return ChaosMarketTradeResult::Success;
}

const char* ChaosMarketSystem::GetTradeResultMessage(ChaosMarketTradeResult result) {
    switch (result) {
        case ChaosMarketTradeResult::Success:
            return "Transaction validee au Marche Noir du Chaos.";
        case ChaosMarketTradeResult::NotEnoughSkulls:
            return "Pas assez de Cranes pour cette offre.";
        case ChaosMarketTradeResult::NotEnoughResources:
            return "Ressources (Or/Bois/Pierre/Mana) insuffisantes.";
        case ChaosMarketTradeResult::LimitReached:
            return "Limite d'achats atteinte pour cette offre.";
        case ChaosMarketTradeResult::InvalidOffer:
        default:
            return "Offre de marche invalide.";
    }
}

Rectangle ChaosMarketRenderer::GetOfferButtonRect(Rectangle panelBounds, std::size_t index) {
    const float y = panelBounds.y + 52.0f + static_cast<float>(index) * 44.0f;
    return Rectangle{
        panelBounds.x + 14.0f,
        y,
        panelBounds.width - 28.0f,
        38.0f
    };
}

Rectangle ChaosMarketRenderer::GetBuyButtonRect(Rectangle panelBounds) {
    return Rectangle{
        panelBounds.x + 14.0f,
        panelBounds.y + panelBounds.height - 76.0f,
        panelBounds.width - 28.0f,
        34.0f
    };
}

void ChaosMarketRenderer::Draw(const ChaosMarketSystem& system,
                               const ChaosResourcePool& pool,
                               Rectangle bounds,
                               Vector2 mouse,
                               int selectedIndex,
                               const std::string& statusMessage) {
    DrawRectangleRec(bounds, Color{ 18, 13, 24, 245 });
    DrawRectangleLinesEx(bounds, 2.0f, Color{ 210, 65, 75, 255 });

    const int bx = static_cast<int>(std::lround(bounds.x));
    const int by = static_cast<int>(std::lround(bounds.y));

    DrawText("MARCHE NOIR DU CHAOS (SANS NOURRITURE)", bx + 14, by + 12, 16, GOLD);

    char topStats[160]{};
    std::snprintf(topStats, sizeof(topStats),
                  "Cranes: %d | Faveurs: %d | Or: %d | Bois: %d | Pierre: %d | Mana: %d",
                  pool.skulls, pool.favor, pool.gold, pool.wood, pool.stone, pool.mana);
    DrawText(topStats, bx + 14, by + 32, 12, SKYBLUE);

    const auto& offers = system.GetOffers();
    for (std::size_t i = 0; i < offers.size(); ++i) {
        const Rectangle row = GetOfferButtonRect(bounds, i);
        if (row.y + row.height > bounds.y + bounds.height - 84.0f) {
            break;
        }

        const bool isSelected = (static_cast<int>(i) == selectedIndex);
        const bool canBuy = system.CanBuyOffer(i, pool);
        const bool hovered = CheckCollisionPointRec(mouse, row);

        Color fill = canBuy
            ? (hovered ? Color{ 78, 26, 48, 255 } : Color{ 44, 18, 34, 255 })
            : Color{ 28, 24, 34, 255 };

        DrawRectangleRec(row, fill);
        DrawRectangleLinesEx(row, isSelected ? 2.0f : 1.0f, isSelected ? GOLD : GRAY);

        const int rx = static_cast<int>(std::lround(row.x));
        const int ry = static_cast<int>(std::lround(row.y));

        DrawText(offers[i].name.c_str(), rx + 10, ry + 5, 13, canBuy ? RAYWHITE : LIGHTGRAY);
        DrawText(TextFormat("Cout: %d Cranes", offers[i].skullCost),
                 rx + 10, ry + 21, 11, canBuy ? GOLD : RED);
    }

    const Rectangle buyBtn = GetBuyButtonRect(bounds);
    const bool validIdx = (selectedIndex >= 0 && static_cast<std::size_t>(selectedIndex) < offers.size());
    const bool canBuySelected = validIdx && system.CanBuyOffer(static_cast<std::size_t>(selectedIndex), pool);
    const bool buyHovered = CheckCollisionPointRec(mouse, buyBtn);

    DrawRectangleRec(buyBtn,
                     canBuySelected
                         ? (buyHovered ? Color{ 145, 35, 55, 255 } : Color{ 105, 24, 40, 255 })
                         : Color{ 42, 40, 48, 255 });
    DrawRectangleLinesEx(buyBtn, 1.5f, canBuySelected ? GOLD : GRAY);

    const char* buyLabel = canBuySelected ? "VALIDER L'ECHANGE / ACHAT" : "OFFRE INDISPONIBLE";
    const int labelW = MeasureText(buyLabel, 14);
    DrawText(buyLabel,
             static_cast<int>(std::lround(buyBtn.x + (buyBtn.width - static_cast<float>(labelW)) * 0.5f)),
             static_cast<int>(std::lround(buyBtn.y)) + 10,
             14,
             canBuySelected ? RAYWHITE : GRAY);

    const char* footer = !statusMessage.empty()
        ? statusMessage.c_str()
        : (pool.supernaturalEntitiesSustained
            ? "Faveurs suffisantes : Demons et Cavaliers soutenus."
            : "Faveurs basses : Demons et Cavaliers menaces (mortels maintenus).");

    DrawText(footer,
             bx + 14,
             by + static_cast<int>(std::lround(bounds.height)) - 26,
             12,
             pool.supernaturalEntitiesSustained ? Color{ 215, 130, 255, 255 } : ORANGE);
}

}
// namespace ChaosMarket