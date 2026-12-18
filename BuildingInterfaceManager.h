// BuildingInterfaceManager.h
#pragma once

#include "raylib.h"
#include "BuildingData.h"
#include "BuildingSystem.h"
#include "Types.h"

class EconomyManager;

class BuildingInterfaceManager {
public:
    BuildingInterfaceManager() = default;
    ~BuildingInterfaceManager() = default;

    void ClearSelection();
    void SelectBuildingType(BuildingType type);

    bool HasSelectedBuildingType() const;
    BuildingType GetSelectedBuildingType() const;

    bool HasSelectedPlacedBuilding() const;
    int GetSelectedPlacedBuildingId() const;

    bool IsMenuVisible() const;
    void SetMenuVisible(bool visible);

    void GererClicSouris(Vector2 mouse, BuildingSystem& buildingSystem);

    bool Update(float dt,
                Vector2 mouse,
                bool clickedHUD,
                int& gold,
                BuildingSystem& buildingSystem,
                EconomyManager* economy = nullptr,
                bool renderDefenseTowersViaBuildingSystem = true);

    void Draw(Vector2 mouse) const;
    void Draw(Vector2 mouse,
              float time,
              int gold,
              const BuildingSystem& buildingSystem,
              bool drawDefenseTowers = true) const;

private:
    void DrawPlacementGhost(Vector2 mouse,
                          float time,
                          int gold,
                          const BuildingSystem& buildingSystem) const;

    void DrawSelectedBuildingPanel(const BuildingSystem& buildingSystem) const;

    BuildingType m_selectedTypeToPlace = BuildingType::MAISON;
    bool m_hasPlacementSelection = false;
    int m_selectedPlacedId = -1;
    bool m_menuVisible = false;
};