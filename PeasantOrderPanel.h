//
// Created by pmboulnois on 24/11/2026.
//

#ifndef UNTITLED2_PEASANTORDERPANEL_H
#define UNTITLED2_PEASANTORDERPANEL_H

#endif //UNTITLED2_PEASANTORDERPANEL_H

#pragma once

#include <string>
#include <vector>
#include "raylib.h"
#include "MoteurEconomie.h"
#include "PeasantManager.h"
#include "BuildingShop.h"

class PeasantOrderPanel {
public:
    void SelectPeasant(int index);
    void ClearSelection();
    int GetSelectedIndex() const { return selectedIndex_; }
    bool HasValidSelection(const std::vector<Paysan>& peasants) const;

    bool HandlePanelClick(
        Vector2 mouse,
        bool leftClickPressed,
        std::vector<Paysan>& peasants,
        std::vector<BatimentProduction>& buildings,
        GestionRessources& resources,
        BuildingShop& buildingShop,
        bool& clickConsumed
    );

    bool TrySelectPeasantOnClick(
        Vector2 mouse,
        bool leftClickPressed,
        bool canInteract,
        const std::vector<Paysan>& peasants,
        PeasantManager& peasantManager,
        bool& clickConsumed
    );

    void DrawWorldIndicator(
        float time,
        const std::vector<Paysan>& peasants,
        PeasantManager& peasantManager
    ) const;

    void DrawPanel(
        Vector2 mouse,
        const std::vector<Paysan> &peasants,
        std::vector<BatimentProduction> &buildings
    ) const;

private:
    static constexpr Rectangle panelRect_     = { 1016.0f, 110.0f, 244.0f, 286.0f };
    static constexpr Rectangle headerRect_    = { 1016.0f, 110.0f, 244.0f, 44.0f };
    static constexpr Rectangle btnConstruire_ = { 1028.0f, 206.0f, 220.0f, 30.0f };
    static constexpr Rectangle btnBois_       = { 1028.0f, 242.0f, 220.0f, 30.0f };
    static constexpr Rectangle btnNourriture_ = { 1028.0f, 278.0f, 220.0f, 30.0f };
    static constexpr Rectangle btnPierre_     = { 1028.0f, 314.0f, 220.0f, 30.0f };
    static constexpr Rectangle btnLiberer_    = { 1028.0f, 350.0f, 106.0f, 26.0f };
    static constexpr Rectangle btnFermer_     = { 1142.0f, 350.0f, 106.0f, 26.0f };
    int selectedIndex_ = -1;
    std::string statusMessage_;
    static const char* GetTaskLabel(const Paysan& peasant);
    static Vector2 GetVisualPosition(int index, PeasantManager& peasantManager);
    static BatimentProduction* FindOrCreateBuildingType(std::vector<BatimentProduction>& buildings, TypeBatiment type);
    static void ResyncPeasantCounters(std::vector<Paysan>& peasants, std::vector<BatimentProduction>& buildings, GestionRessources& resources);
    void AssignResource(
        Paysan& peasant,
        TypeBatiment buildingType,
        const char* resourceName,
        std::vector<Paysan>& peasants,
        std::vector<BatimentProduction>& buildings,
        GestionRessources& resources
    );
};