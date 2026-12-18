// BuildingInterfaceManagerElfe.h
#pragma once

#include "raylib.h"
#include "BuildingDataElfes.h"
#include "BuildingSystemElfe.h"
#include "Types.h"

class EconomyManager;

class BuildingInterfaceManagerElfe {
public:
    BuildingInterfaceManagerElfe() = default;
    ~BuildingInterfaceManagerElfe() = default;

    void ClearSelection();
    void SelectBuildingType(ElfBuildingType type);

    bool HasSelectedBuildingType() const;
    ElfBuildingType GetSelectedBuildingType() const;

    bool HasSelectedPlacedBuilding() const;
    int GetSelectedPlacedBuildingId() const;

    bool IsMenuVisible() const;
    void SetMenuVisible(bool visible);

    void GererClicSouris(Vector2 mouse, BuildingSystemElfe& buildingSystem);

    bool Update(float dt,
                Vector2 mouse,
                bool clickedHUD,
                int& gold,
                BuildingSystemElfe& buildingSystem,
                EconomyManager* economy = nullptr,
                bool renderDefenseTowersViaBuildingSystem = true);

    void Draw(Vector2 mouse) const;
    void Draw(Vector2 mouse,
              float time,
              int gold,
              const BuildingSystemElfe& buildingSystem,
              bool drawDefenseTowers = true) const;

private:
    void DrawPlacementGhost(Vector2 mouse,
                          float time,
                          int gold,
                          const BuildingSystemElfe& buildingSystem) const;

    void DrawSelectedBuildingPanel(const BuildingSystemElfe &buildingSystem, int m_selectedPlacedId) const;

    ElfBuildingType m_selectedTypeToPlace = ElfBuildingType::REFUGE_ARBORICOLE;
    bool m_hasPlacementSelection = false;
    int m_selectedPlacedId = -1;
    bool m_menuVisible = false;
};