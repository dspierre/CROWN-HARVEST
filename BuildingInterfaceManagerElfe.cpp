// BuildingInterfaceManagerElfe.cpp
#include "BuildingInterfaceManagerElfe.h"
#include "BuildingRendererElfe.h"
#include <cstdio>
#include "BuildingSystemElfe.h"
void BuildingInterfaceManagerElfe::ClearSelection() {
    m_hasPlacementSelection = false;
    m_selectedTypeToPlace = ElfBuildingType::REFUGE_ARBORICOLE;
    m_selectedPlacedId = -1;
}
void BuildingInterfaceManagerElfe::SelectBuildingType(ElfBuildingType type) {
    if (type == ElfBuildingType::COUNT) {
        m_hasPlacementSelection = false;
        return;
    }
    m_selectedTypeToPlace = type;
    m_hasPlacementSelection = true;
    m_selectedPlacedId = -1;
}
bool BuildingInterfaceManagerElfe::HasSelectedBuildingType() const {
    return m_hasPlacementSelection;
}
ElfBuildingType BuildingInterfaceManagerElfe::GetSelectedBuildingType() const {
    return m_selectedTypeToPlace;
}
bool BuildingInterfaceManagerElfe::HasSelectedPlacedBuilding() const {
    return m_selectedPlacedId >= 0;
}
int BuildingInterfaceManagerElfe::GetSelectedPlacedBuildingId() const {
    return m_selectedPlacedId;
}
bool BuildingInterfaceManagerElfe::IsMenuVisible() const {
    return m_menuVisible;
}
void BuildingInterfaceManagerElfe::SetMenuVisible(bool visible) {
    m_menuVisible = visible;
    if (!visible) {
        m_hasPlacementSelection = false;
    }
}
void BuildingInterfaceManagerElfe::GererClicSouris(Vector2 mouse, BuildingSystemElfe& buildingSystem) {
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        return;
    }
    if (m_hasPlacementSelection) {
        if (!buildingSystem.IsPlacing()) {
            buildingSystem.StartPlacing(m_selectedTypeToPlace);
        }
        return;
    }
    m_selectedPlacedId = buildingSystem.FindBuildingAtPosition(mouse, 28.0f);
}
bool BuildingInterfaceManagerElfe::Update(float dt,
                                        Vector2 mouse,
                                        bool clickedHUD,
                                        int& gold,
                                        BuildingSystemElfe& buildingSystem,
                                        EconomyManager* economy,
                                        bool renderDefenseTowersViaBuildingSystem) {
    (void)economy;
    (void)renderDefenseTowersViaBuildingSystem;
    int dummyPop = 0;
    buildingSystem.UpdateSites(dt, dummyPop, gold);
    if (clickedHUD) {
        return false;
    }
    if (m_hasPlacementSelection && !buildingSystem.IsPlacing()) {
        buildingSystem.StartPlacing(m_selectedTypeToPlace);
    }
    if (buildingSystem.IsPlacing()) {
        buildingSystem.HandlePlacementInput(mouse, GetScreenWidth(), GetScreenHeight());
        ElfBuildingType cancelledType = ElfBuildingType::COUNT;
        if (buildingSystem.ConsumePlacementCancelled(cancelledType)) {
            m_hasPlacementSelection = false;
            return false;
        }
        if (!buildingSystem.IsPlacing()) {
            m_hasPlacementSelection = false;
            return true;
        }
        return false;
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        m_selectedPlacedId = buildingSystem.FindBuildingAtPosition(mouse, 28.0f);
    } else if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) || IsKeyPressed(KEY_ESCAPE)) {
        m_selectedPlacedId = -1;
    }

    return false;
}

void BuildingInterfaceManagerElfe::Draw(Vector2 mouse) const {
    if (m_hasPlacementSelection) {
        BuildingRendererElfe renderer;
        renderer.DrawPlacementGhost(m_selectedTypeToPlace, mouse, true);
    }
}

void BuildingInterfaceManagerElfe::Draw(Vector2 mouse,
                                      float time,
                                      int gold,
                                      const BuildingSystemElfe& buildingSystem,
                                      bool drawDefenseTowers) const {
    buildingSystem.Draw(time, m_selectedPlacedId, drawDefenseTowers);

    if (m_hasPlacementSelection || buildingSystem.IsPlacing()) {
        DrawPlacementGhost(mouse, time, gold, buildingSystem);
    }
    if (m_selectedPlacedId >= 0) {
        int TODO;
        DrawSelectedBuildingPanel(buildingSystem, TODO);
    }
}
void BuildingInterfaceManagerElfe::DrawPlacementGhost(Vector2 mouse,
                                                      float time,
                                                      int gold,
                                                      const BuildingSystemElfe& buildingSystem) const {
    (void)time;
    const ElfBuildingType type = buildingSystem.IsPlacing()
        ? buildingSystem.GetPlacingType()
        : m_selectedTypeToPlace;
    if (type == ElfBuildingType::COUNT) {
        return;
    }
    const auto& info = ElfBuildingDatabase::GetInfo(type);
    const bool canPlaceMore = buildingSystem.CanBuildMoreOfType(type);
    const bool enoughGold = gold >= info.cost.gold;
    const bool valid = canPlaceMore && enoughGold;
    BuildingRendererElfe renderer;
    renderer.DrawPlacementGhost(type, mouse, valid);
}
void BuildingInterfaceManagerElfe::DrawSelectedBuildingPanel(const BuildingSystemElfe& buildingSystem, int m_selectedPlacedId) const {
    const PlacedElfBuilding* placed = buildingSystem.GetBuildingById(m_selectedPlacedId);
    if (!placed) {
        return;
    }
    const auto& info = ElfBuildingDatabase::GetInfo(placed->type);
    const Rectangle box{ 20.0f, static_cast<float>(GetScreenHeight()) - 140.0f, 340.0f, 115.0f };
    DrawRectangleRounded(box, 0.1f, 8, Color{ 18, 32, 24, 235 });
    DrawRectangleRoundedLines(box, 0.1f, 8, Color{ 105, 195, 125, 255 });
    DrawText(info.name.c_str(), static_cast<int>(box.x + 12.0f), static_cast<int>(box.y + 10.0f), 18, RAYWHITE);
    char statusBuf[128];
    if (placed->underConstruction) {
        std::snprintf(statusBuf, sizeof(statusBuf), "Construction : %d%%  |  Niv. %d",
                      static_cast<int>(placed->buildProgress * 100.0f), placed->level);
    } else {
        std::snprintf(statusBuf, sizeof(statusBuf), "Opérationnel  |  Niv. %d", placed->level);
    }
    DrawText(statusBuf, static_cast<int>(box.x + 12.0f), static_cast<int>(box.y + 34.0f), 14, Color{ 170, 235, 180, 255 });
    DrawText(info.shortDescription.c_str(), static_cast<int>(box.x + 12.0f), static_cast<int>(box.y + 56.0f), 13, LIGHTGRAY);
    DrawText("Clic droit ou Echap pour désélectionner", static_cast<int>(box.x + 12.0f), static_cast<int>(box.y + 86.0f), 12, GRAY);
}