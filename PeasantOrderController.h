//
// Created by pmboulnois on 02/12/2026.
//

#ifndef UNTITLED2_PEASANTORDERCONTROLLER_H
#define UNTITLED2_PEASANTORDERCONTROLLER_H

#endif //UNTITLED2_PEASANTORDERCONTROLLER_H
#pragma once

#include <vector>
#include "raylib.h"
#include "BuildingData.h"
#include "Peasant.h"

class BuildingSystem;
class PeasantManager;
struct GameState;

struct PeasantOrderContext {
    GameState& state;
    Vector2 mouse;
    bool leftClickPressed;
    bool anyShopOpen;
    bool placingBuilding;
    std::vector<Peasant>& peasants;
    const BuildingSystem& buildingSystem;
};

class PeasantOrderController {
public:
    void Reset();
    void Update(PeasantOrderContext& ctx);

    bool StartBuildingPlacementFromSelectedPeasant(GameState& state, BuildingType buildingType);

    int GetSelectedPeasantIndex() const { return selectedPeasantIndex_; }
    BuildingType GetArmedBuildingType() const { return armedBuildingType_; }
    Vector2 GetArmedBuildingPosition() const { return armedBuildingPos_; }
    bool HasArmedBuilding() const { return armedBuildingType_ != BuildingType::COUNT; }

    void DrawSelectionAndOrderOverlay(const PeasantOrderContext& ctx) const;

private:
    int selectedPeasantIndex_ = -1;
    BuildingType armedBuildingType_ = BuildingType::COUNT;
    Vector2 armedBuildingPos_{ 0.0f, 0.0f };

    int FindPeasantAt(Vector2 pos, const std::vector<Peasant>& peasants, float radius = 22.0f) const;
    bool TryFindBuildingAt(Vector2 pos, const BuildingSystem& buildingSystem,
                             BuildingType& outType, Vector2& outPos, float radius = 38.0f) const;
    void AssignPeasantToBuilding(Peasant& peasant, BuildingType bType, Vector2 bPos, GameState& state) const;
};