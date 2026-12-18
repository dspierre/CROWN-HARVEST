//
// Created by pmboulnois on 02/12/2026.
//

#ifndef UNTITLED2_1_CHAINEECONOMIQUENOURRITURE_H
#define UNTITLED2_1_CHAINEECONOMIQUENOURRITURE_H

#endif //UNTITLED2_1_CHAINEECONOMIQUENOURRITURE_H
//
// Created by pmboulnois on 02/12/2026.
//

#pragma once

#include <vector>
#include "raylib.h"
#include "BuildingSystem.h"
#include "Environment.h"
#include "GameState.h"
#include "Peasant.h"

class ChaineEconomiqueNourriture {
public:
    static constexpr int BLE_SEUIL_MOULIN = 250;
    static constexpr int SACS_SEUIL_BOULANGERIE = 10;
    static constexpr int BLE_PAR_SAC_FARINE = 3;
    static constexpr int PAINS_PAR_SAC_FARINE = 5;

    void ReinitialiserCompteurs(GameState& state);
    void MettreAJourChaineBleFarinePain(GameState& state);
    void MettreAJourRecompensesDepotPierre(std::vector<Peasant>& peasants, int& stoneRef);
    void GererOrdresEtConstructionPaysan(
        GameState& state,
        Vector2 mouse,
        bool leftClickPressed,
        bool anyShopOpen,
        bool placingBuilding,
        std::vector<Peasant>& peasants,
        const BuildingSystem& bSystem,
        const std::vector<ResourceNode>& nodes
    );
    void DessinerSelectionEtCible(const std::vector<Peasant>& peasants) const;

private:
    int m_paysanSelectionneIndex = -1;
    BuildingType m_batimentArmeType = BuildingType::COUNT;
    Vector2 m_batimentArmePos{ 0.0f, 0.0f };
};