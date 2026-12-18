//
// Created by pmboulnois on 06/12/2026.
//

#ifndef UNTITLED2_CHAOSMARKET_H
#define UNTITLED2_CHAOSMARKET_H

#endif //UNTITLED2_CHAOSMARKET_H
#pragma once

#include "ChaosMarketEnums.h"
#include <cstddef>
#include <string>
#include <vector>
#include "raylib.h"

namespace ChaosMarket {

struct ChaosResourcePool {
    int gold = 500;
    int wood = 300;
    int stone = 200;
    int mana = 120;
    int favor = 180;
    int skulls = 25;

    int supernaturalMinFavor = 120;
    bool supernaturalEntitiesSustained = true;

    void RefreshSupernaturalState() {
        supernaturalEntitiesSustained = (favor >= supernaturalMinFavor);
    }
};

struct ChaosMarketOffer {
    ChaosMarketOfferType type = ChaosMarketOfferType::CranesToFavors;
    std::string name;
    std::string description;

    int skullCost = 0;
    int goldCost = 0;
    int woodCost = 0;
    int stoneCost = 0;
    int manaCost = 0;

    int favorGain = 0;
    int goldGain = 0;
    int woodGain = 0;
    int stoneGain = 0;
    int manaGain = 0;

    int maxPurchases = -1; // -1 = illimite
    int purchasesDone = 0;
};

class ChaosMarketSystem {
public:
    ChaosMarketSystem();

    void ResetOffers();
    void AddSkulls(int amount);
    void AddFavor(int amount);

    [[nodiscard]] const std::vector<ChaosMarketOffer>& GetOffers() const { return offers_; }
    [[nodiscard]] bool CanBuyOffer(std::size_t index, const ChaosResourcePool& pool) const;
    [[nodiscard]] int GetMissingSkulls(std::size_t index, const ChaosResourcePool& pool) const;

    ChaosMarketTradeResult ExecuteOffer(std::size_t index,
                                        ChaosResourcePool& pool,
                                        std::string& outMessage);

    static const char* GetTradeResultMessage(ChaosMarketTradeResult result);

private:
    std::vector<ChaosMarketOffer> offers_;
    void BuildDefaultOffers();
};

class ChaosMarketRenderer {
public:
    static void Draw(const ChaosMarketSystem& system,
                     const ChaosResourcePool& pool,
                     Rectangle bounds,
                     Vector2 mouse,
                     int selectedIndex,
                     const std::string& statusMessage);

    static Rectangle GetOfferButtonRect(Rectangle panelBounds, std::size_t index);
    static Rectangle GetBuyButtonRect(Rectangle panelBounds);
};

} // namespace ChaosMarket