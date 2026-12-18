//
// Created by pmboulnois on 10/12/2026.
//

#include "BuildingSystemElfe.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace {
float DistanceSq(Vector2 a, Vector2 b) {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    return dx * dx + dy * dy;
}

const char* DefaultBuildingLabel(ElfBuildingType type) {
    if (type == ElfBuildingType::REFUGE_ARBORICOLE) {
        return "Refuge arboricole";
    }
    return "Batiment elfique";
}
} // namespace

void BuildingSystemElfe::Clear() {
    m_buildings.clear();
    m_nextId = 1;
    m_isPlacing = false;
    m_placingType = ElfBuildingType::REFUGE_ARBORICOLE;
    m_lastPlacementCancelled = false;
    m_lastCancelledType = ElfBuildingType::COUNT;
    m_finishedReady = false;
    m_lastFinishedPos = Vector2{0.0f, 0.0f};
    m_lastFinishedType = ElfBuildingType::COUNT;
}

PlacedElfBuilding& BuildingSystemElfe::AddBuilding(
    ElfBuildingType type,
    Vector2 pos,
    int level,
    bool underConstruction,
    const std::string& customLabel
) {
    PlacedElfBuilding building;
    building.id = m_nextId++;
    building.type = type;
    building.position = pos;
    building.level = std::max(1, level);
    building.underConstruction = underConstruction;
    building.buildProgress = underConstruction ? 0.0f : 1.0f;
    building.label = customLabel.empty() ? DefaultBuildingLabel(type) : customLabel;

    m_buildings.push_back(building);
    return m_buildings.back();
}

bool BuildingSystemElfe::RemoveBuildingById(int id) {
    auto it = std::find_if(m_buildings.begin(), m_buildings.end(), [id](const PlacedElfBuilding& b) {
        return b.id == id;
    });
    if (it == m_buildings.end()) {
        return false;
    }
    m_buildings.erase(it);
    return true;
}

int BuildingSystemElfe::FindBuildingAtPosition(Vector2 pos, float radius) const {
    float maxDistSq = radius * radius;
    int bestId = -1;
    float bestDistSq = maxDistSq;

    for (const auto& b : m_buildings) {
        float dSq = DistanceSq(pos, b.position);
        if (dSq <= bestDistSq) {
            bestDistSq = dSq;
            bestId = b.id;
        }
    }
    return bestId;
}

const PlacedElfBuilding* BuildingSystemElfe::GetBuildingById(int id) const {
    for (const auto& b : m_buildings) {
        if (b.id == id) {
            return &b;
        }
    }
    return nullptr;
}

PlacedElfBuilding* BuildingSystemElfe::GetBuildingById(int id) {
    for (auto& b : m_buildings) {
        if (b.id == id) {
            return &b;
        }
    }
    return nullptr;
}

const ElfBuildingsVec& BuildingSystemElfe::GetBuildings() const {
    return m_buildings;
}

ElfBuildingsVec BuildingSystemElfe::GetCompletedBuildings() const {
    ElfBuildingsVec result;
    for (const auto& b : m_buildings) {
        if (!b.underConstruction && b.buildProgress >= 1.0f) {
            result.push_back(b);
        }
    }
    return result;
}

ElfBuildingsVec BuildingSystemElfe::GetConstructionSites() const {
    ElfBuildingsVec result;
    for (const auto& b : m_buildings) {
        if (b.underConstruction || b.buildProgress < 1.0f) {
            result.push_back(b);
        }
    }
    return result;
}

bool BuildingSystemElfe::IsPlacing() const {
    return m_isPlacing;
}

bool BuildingSystemElfe::CanBuildMoreOfType(ElfBuildingType type) const {
    return type != ElfBuildingType::COUNT;
}

void BuildingSystemElfe::StartPlacing(ElfBuildingType type) {
    if (!CanBuildMoreOfType(type)) {
        return;
    }
    m_isPlacing = true;
    m_placingType = type;
    m_lastPlacementCancelled = false;
    m_lastCancelledType = ElfBuildingType::COUNT;
}

void BuildingSystemElfe::CancelPlacing() {
    if (!m_isPlacing) {
        return;
    }
    m_lastCancelledType = m_placingType;
    m_lastPlacementCancelled = true;
    m_isPlacing = false;
}

ElfBuildingType BuildingSystemElfe::GetPlacingType() const {
    return m_placingType;
}

bool BuildingSystemElfe::ConsumePlacementCancelled(ElfBuildingType& outCancelledType) {
    if (!m_lastPlacementCancelled) {
        return false;
    }
    outCancelledType = m_lastCancelledType;
    m_lastPlacementCancelled = false;
    m_lastCancelledType = ElfBuildingType::COUNT;
    return true;
}

void BuildingSystemElfe::HandlePlacementInput(
    Vector2 mouse,
    int screenWidth,
    int screenHeight,
    const std::vector<ResourceNode>& /*resourceNodes*/
) {
    HandlePlacementInput(mouse, screenWidth, screenHeight);
}

void BuildingSystemElfe::HandlePlacementInput(
    Vector2 mouse,
    int screenWidth,
    int screenHeight
) {
    if (!m_isPlacing) {
        return;
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) || IsKeyPressed(KEY_ESCAPE)) {
        CancelPlacing();
        return;
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        bool insideScreen = mouse.x >= 0.0f && mouse.x <= static_cast<float>(screenWidth) &&
                            mouse.y >= 0.0f && mouse.y <= static_cast<float>(screenHeight);
        if (insideScreen && FindBuildingAtPosition(mouse, 36.0f) == -1) {
            AddBuilding(m_placingType, mouse, 1, true);
            m_isPlacing = false;
        }
    }
}

void BuildingSystemElfe::Update(float dt) {
    if (dt <= 0.0f) {
        return;
    }
    for (auto& b : m_buildings) {
        if (b.underConstruction) {
            b.buildProgress = std::min(1.0f, b.buildProgress + dt * 0.25f);
            if (b.buildProgress >= 1.0f) {
                b.buildProgress = 1.0f;
                b.underConstruction = false;
                m_finishedReady = true;
                m_lastFinishedPos = b.position;
                m_lastFinishedType = b.type;
            }
        }
    }
}

void BuildingSystemElfe::UpdateSites(float dt, int& maxPopulation, int& /*gold*/) {
    if (dt <= 0.0f) {
        return;
    }
    for (auto& b : m_buildings) {
        if (b.underConstruction) {
            b.buildProgress = std::min(1.0f, b.buildProgress + dt * 0.25f);
            if (b.buildProgress >= 1.0f) {
                b.buildProgress = 1.0f;
                b.underConstruction = false;
                m_finishedReady = true;
                m_lastFinishedPos = b.position;
                m_lastFinishedType = b.type;

                if (b.type == ElfBuildingType::REFUGE_ARBORICOLE) {
                    maxPopulation += kElvesPerCompletedRefuge;
                }
            }
        }
    }
}

void BuildingSystemElfe::Update() {
    Update(GetFrameTime());
}

bool BuildingSystemElfe::HasFinishedBuildingReady() const {
    return m_finishedReady;
}

Vector2 BuildingSystemElfe::GetLastFinishedBuildingPos() const {
    return m_lastFinishedPos;
}

ElfBuildingType BuildingSystemElfe::GetLastFinishedBuildingType() const {
    return m_lastFinishedType;
}

bool BuildingSystemElfe::ConsumeFinishedBuilding(ElfBuildingType& outType, Vector2& outPos) {
    if (!m_finishedReady) {
        return false;
    }
    outType = m_lastFinishedType;
    outPos = m_lastFinishedPos;
    m_finishedReady = false;
    m_lastFinishedType = ElfBuildingType::COUNT;
    m_lastFinishedPos = Vector2{0.0f, 0.0f};
    return true;
}

void BuildingSystemElfe::Draw(float /*time*/, int selectedBuildingId, bool /*drawDefenseTowers*/) const {
    for (const auto& b : m_buildings) {
        Color fill = b.underConstruction
            ? Color{120, 145, 95, 210}
            : Color{68, 128, 82, 245};
        DrawCircleV(b.position, 22.0f, fill);

        Color border = (b.id == selectedBuildingId)
            ? GOLD
            : Color{215, 235, 205, 255};
        DrawCircleLines(static_cast<int>(b.position.x), static_cast<int>(b.position.y), 22.0f, border);

        if (b.underConstruction) {
            char progBuf[32];
            std::snprintf(progBuf, sizeof(progBuf), "%d%%", static_cast<int>(b.buildProgress * 100.0f));
            DrawText(progBuf, static_cast<int>(b.position.x - 14.0f), static_cast<int>(b.position.y - 6.0f), 12, RAYWHITE);
        } else if (!b.label.empty()) {
            DrawText(b.label.c_str(), static_cast<int>(b.position.x - 28.0f), static_cast<int>(b.position.y + 26.0f), 12, RAYWHITE);
        }
    }
}

void BuildingSystemElfe::Draw(Vector2 mouse, const std::vector<ResourceNode>& /*resourceNodes*/) const {
    Draw(0.0f, -1, true);
    if (m_isPlacing) {
        bool validPos = FindBuildingAtPosition(mouse, 36.0f) == -1;
        Color ghostFill = validPos ? Color{85, 185, 110, 110} : Color{205, 75, 75, 110};
        Color ghostLine = validPos ? GREEN : RED;
        DrawCircleV(mouse, 22.0f, ghostFill);
        DrawCircleLines(static_cast<int>(mouse.x), static_cast<int>(mouse.y), 22.0f, ghostLine);
    }
}