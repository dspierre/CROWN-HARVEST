//
// Created by pmboulnois on 06/12/2026.
//

#ifndef UNTITLED2_CHAOSMARKETENUMS_H
#define UNTITLED2_CHAOSMARKETENUMS_H

#endif //UNTITLED2_CHAOSMARKETENUMS_H
#pragma once

namespace ChaosMarket {

    enum class ChaosRessourceType {
        Gold = 0,
        Wood,
        Stone,
        Mana,
        Favor,
        Skulls
    };

    enum class ChaosMarketOfferType {
        CranesToFavors = 0,
        CranesToGold,
        CranesToWood,
        CranesToStone,
        CranesToMana,
        DarkRelic,
        GateGuardianReinforcement
    };

    enum class ChaosMarketTradeResult {
        Success = 0,
        NotEnoughSkulls,
        NotEnoughResources,
        InvalidOffer,
        LimitReached
    };

} // namespace ChaosMarket