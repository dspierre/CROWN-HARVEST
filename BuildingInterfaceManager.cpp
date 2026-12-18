// BuildingInterfaceManager.cpp
#include "BuildingInterfaceManager.h"

#include <cstdio>
#include <string>

#include "EconomyManager.h"
#include "TowerUnifiedRenderer.h"
#include "raymath.h"

namespace {
constexpr float kPlacementRadius = 22.0f;
constexpr float kMinSpacing = 36.0f;

int GetDefaultBuildingCost(BuildingType type) {
    switch (type) {
        case BuildingType::MAISON:                return 50;
        case BuildingType::FERME:                 return 60;
        case BuildingType::SCIERIE:               return 65;
        case BuildingType::CARRIERE:              return 70;
        case BuildingType::ARCHERIE:              return 80;
        case BuildingType::TOUR_DEFENSE:          return 75;
        case BuildingType::MINE:                  return 90;
        case BuildingType::ECURIE:                return 95;
        case BuildingType::ACADEMIE:              return 110;
        case BuildingType::FABRIQUE_DE_SOIE:      return 120;
        case BuildingType::VIGNE:                 return 100;
        case BuildingType::PLANTATION_DE_ROSEAUX: return 85;
        default:                                  return 60;
    }
}

const char* GetBuildingDisplayName(BuildingType type) {
    switch (type) {
        case BuildingType::MAISON:                return "Maison";
        case BuildingType::FERME:                 return "Ferme";
        case BuildingType::SCIERIE:               return "Scierie";
        case BuildingType::CARRIERE:              return "Carriere";
        case BuildingType::ARCHERIE:              return "Archerie";
        case BuildingType::TOUR_DEFENSE:          return "Tour defense";
        case BuildingType::MINE:                  return "Mine";
        case BuildingType::ECURIE:                return "Ecurie";
        case BuildingType::ACADEMIE:              return "Academie";
        case BuildingType::FABRIQUE_DE_SOIE:      return "Fabrique de soie";
        case BuildingType::VIGNE:                 return "Vigne";
        case BuildingType::PLANTATION_DE_ROSEAUX: return "Plantation de roseaux";
        default:                                  return "Batiment";
    }
}

bool CanPlaceBuildingAt(Vector2 pos, const BuildingSystem& buildingSystem) {
    for (const auto& b : buildingSystem.GetBuildings()) {
        if (Vector2Distance(pos, b.position) < kMinSpacing) {
            return false;
        }
    }
    return true;
}
} // namespace

void BuildingInterfaceManager::ClearSelection() {
    m_hasPlacementSelection = false;
    m_selectedPlacedId = -1;
    m_menuVisible = false;
}

void BuildingInterfaceManager::SelectBuildingType(BuildingType type) {
    m_selectedTypeToPlace = type;
    m_hasPlacementSelection = true;
    m_selectedPlacedId = -1;
}

bool BuildingInterfaceManager::HasSelectedBuildingType() const {
    return m_hasPlacementSelection;
}

BuildingType BuildingInterfaceManager::GetSelectedBuildingType() const {
    return m_hasPlacementSelection ? m_selectedTypeToPlace : BuildingType::MAISON;
}

bool BuildingInterfaceManager::HasSelectedPlacedBuilding() const {
    return m_selectedPlacedId != -1;
}

int BuildingInterfaceManager::GetSelectedPlacedBuildingId() const {
    return m_selectedPlacedId;
}

bool BuildingInterfaceManager::IsMenuVisible() const {
    return m_menuVisible;
}

void BuildingInterfaceManager::SetMenuVisible(bool visible) {
    m_menuVisible = visible;
}

void BuildingInterfaceManager::GererClicSouris(Vector2 mouse, BuildingSystem& buildingSystem) {
    if (IsKeyPressed(KEY_ESCAPE) || IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
        ClearSelection();
        return;
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        const int hitId = buildingSystem.FindBuildingAtPosition(mouse, kPlacementRadius);
        m_selectedPlacedId = hitId;
        m_menuVisible = (hitId != -1);
    }
}

bool BuildingInterfaceManager::Update(float dt,
                                    Vector2 mouse,
                                    bool clickedHUD,
                                    int& gold,
                                    BuildingSystem& buildingSystem,
                                    EconomyManager* economy,
                                    bool renderDefenseTowersViaBuildingSystem) {
    (void)economy;
    buildingSystem.Update(dt);

    if (IsKeyPressed(KEY_ESCAPE) || IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
        ClearSelection();
        return true;
    }

    if (clickedHUD) {
        return false;
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if (m_hasPlacementSelection) {
            if (m_selectedTypeToPlace == BuildingType::TOUR_DEFENSE &&
                !renderDefenseTowersViaBuildingSystem) {
                m_hasPlacementSelection = false;
                return false;
            }

            const int cost = GetDefaultBuildingCost(m_selectedTypeToPlace);
            if (gold >= cost && CanPlaceBuildingAt(mouse, buildingSystem)) {
                gold -= cost;
                const std::string label =
                    (m_selectedTypeToPlace == BuildingType::TOUR_DEFENSE)
                        ? ""
                        : GetBuildingDisplayName(m_selectedTypeToPlace);

                buildingSystem.AddBuilding(m_selectedTypeToPlace, mouse, 1, false, label);
                m_hasPlacementSelection = false;
                return true;
            }
            return false;
        }

        const int hitId = buildingSystem.FindBuildingAtPosition(mouse, kPlacementRadius);
        m_selectedPlacedId = hitId;
        m_menuVisible = (hitId != -1);
        return (hitId != -1);
    }

    return false;
}

void BuildingInterfaceManager::Draw(Vector2 mouse) const {
    if (m_hasPlacementSelection) {
        DrawPlacementGhost(mouse, static_cast<float>(GetTime()), 999999, BuildingSystem{});
    }
    if (m_selectedPlacedId != -1 && m_menuVisible) {
        constexpr int panelX = 20;
        constexpr int panelY = 120;
        constexpr int panelW = 220;
        constexpr int panelH = 60;
        DrawRectangle(panelX, panelY, panelW, panelH, Fade(Color{ 20, 24, 34, 255 }, 0.9f));
        DrawRectangleLines(panelX, panelY, panelW, panelH, GOLD);
        DrawText("Batiment selectionne", panelX + 12, panelY + 12, 15, RAYWHITE);
        DrawText("ECHAP : fermer", panelX + 12, panelY + 34, 13, LIGHTGRAY);
    }
}

void BuildingInterfaceManager::Draw(Vector2 mouse,
                                  float time,
                                  int gold,
                                  const BuildingSystem& buildingSystem,
                                  bool drawDefenseTowers) const {
    buildingSystem.Draw(time, m_selectedPlacedId, drawDefenseTowers);
    if (m_hasPlacementSelection) {
        DrawPlacementGhost(mouse, time, gold, buildingSystem);
    }
    if (m_selectedPlacedId != -1 && m_menuVisible) {
        DrawSelectedBuildingPanel(buildingSystem);
    }
}
void BuildingInterfaceManager::DrawPlacementGhost(Vector2 mouse,
                                                float time,
                                                int gold,
                                                const BuildingSystem& buildingSystem) const {
    const int cost = GetDefaultBuildingCost(m_selectedTypeToPlace);
    const bool valid = (gold >= cost) && CanPlaceBuildingAt(mouse, buildingSystem);
    const Color tint = valid ? Fade(GREEN, 0.35f) : Fade(RED, 0.35f);
    const Color border = valid ? LIME : RED;
    if (m_selectedTypeToPlace == BuildingType::TOUR_DEFENSE) {
        TowerUnifiedRenderer::DrawUnifiedTower(mouse, TowerType::ARCHER, 1, 1.0f, time, false);
    } else {
        BuildingRenderer::DrawBuilding(m_selectedTypeToPlace, mouse, time);
    }
    DrawCircleV(mouse, kPlacementRadius, tint);
    DrawCircleLines(static_cast<int>(mouse.x),
                    static_cast<int>(mouse.y),
                    kPlacementRadius,border);
    char buf[128];
    std::snprintf(buf,
                  sizeof(buf),
                  "%s (%d Or) - %s",
                  GetBuildingDisplayName(m_selectedTypeToPlace),
                  cost,
                  valid ? "OK" : "Bloque");
    constexpr int fontSize = 14;
    const int w = MeasureText(buf, fontSize);
    const int x = static_cast<int>(mouse.x) - (w / 2);
    const int y = static_cast<int>(mouse.y) - 36;
    DrawRectangle(x - 6, y - 2, w + 12, 20, Fade(BLACK, 0.8f));
    DrawText(buf, x, y, fontSize, border);
}
void BuildingInterfaceManager::DrawSelectedBuildingPanel(const BuildingSystem& buildingSystem) const {
    const PlacedBuilding* b = buildingSystem.GetBuildingById(m_selectedPlacedId);
    if (b == nullptr) {
        return;
    }
    constexpr int panelX = 20;
    constexpr int panelY = 120;
    constexpr int panelW = 220;
    constexpr int panelH = 74;
    DrawRectangle(panelX, panelY, panelW, panelH, Fade(Color{ 20, 24, 34, 255 }, 0.9f));
    DrawRectangleLines(panelX, panelY, panelW, panelH, GOLD);
    char line1[128];
    std::snprintf(line1,
                  sizeof(line1),
                  "%s (Niv. %d)",
                  GetBuildingDisplayName(b->type),
                  b->level);
    DrawText(line1, panelX + 12, panelY + 12, 16, RAYWHITE);
    DrawText("ECHAP / Clic droit : fermer", panelX + 12, panelY + 40, 13, LIGHTGRAY);
}