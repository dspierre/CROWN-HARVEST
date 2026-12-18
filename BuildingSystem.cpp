// BuildingSystem.cpp
#include "BuildingSystem.h"

#include <algorithm>
#include <cmath>

namespace {
bool EstTourDefense(BuildingType type) {
    switch (type) {
        case BuildingType::ARCHER_TOWER:
        case BuildingType::CANNON_TOWER:
        case BuildingType::MAGE_TOWER:
        case BuildingType::FROST_TOWER:
        case BuildingType::LIGHTNING_TOWER:
        case BuildingType::BOMBARD_TOWER:
        case BuildingType::TOUR_DEFENSE:
        case BuildingType::TOURS_ARCANE:
        case BuildingType::TOUR_DE_DEFENSE:
        case BuildingType::TOUR_DES_ARCANES:
            return true;
        default:
            return false;
    }
}

bool EstMaisonType(BuildingType type) {
    return type == BuildingType::MAISON ||
           type == BuildingType::House;
}

bool EstMaisonBatiment(const PlacedBuilding& b) {
    if (EstMaisonType(b.type)) {
        return true;
    }
    return b.label == "Refuge Arbaricole" ||
           b.label == "Maison Elfique";
}

float DureeConstructionParDefaut(BuildingType type) {
    switch (type) {
        case BuildingType::MAISON:
        case BuildingType::House:
            return 4.0f;
        case BuildingType::MOULIN:
        case BuildingType::BOULANGERIE:
            return 6.0f;
        case BuildingType::CASERNE_CHAOS:
        case BuildingType::ATELIER_SIEGE_CHAOS:
            return 5.0f;
        case BuildingType::TOWN_HALL:
            return 10.0f;
        case BuildingType::MARKET:
        case BuildingType::MARCHE:
            return 8.0f;
        default:
            return 5.0f;
    }
}
} // namespace

void BuildingSystem::Clear() {
    m_buildings.clear();
    m_nextId = 1;
    m_isPlacing = false;
    m_placingType = BuildingType::MAISON;
    m_lastPlacementCancelled = false;
    m_lastCancelledType = BuildingType::COUNT;
    m_finishedReady = false;
    m_lastFinishedPos = {0.0f, 0.0f};
    m_lastFinishedType = BuildingType::COUNT;
}

PlacedBuilding& BuildingSystem::AddBuilding(BuildingType type,
                                          Vector2 pos,
                                          int level,
                                          bool underConstruction,
                                          const std::string& customLabel) {
    PlacedBuilding b;
    b.id = m_nextId++;
    b.type = type;
    b.position = pos;
    b.level = std::max(1, level);
    b.underConstruction = underConstruction;
    b.buildProgress = underConstruction ? 0.0f : 1.0f;
    if (!customLabel.empty()) {
        b.label = customLabel;
    } else if (EstMaisonType(type)) {
        b.label = "Maison Elfique";
    } else if (type == BuildingType::CASERNE_CHAOS) {
        b.label = "Caserne du Chaos";
    } else if (type == BuildingType::ATELIER_SIEGE_CHAOS) {
        b.label = "Atelier de Siege du Chaos";
    } else {
        b.label = "Batiment";
    }
    m_buildings.push_back(b);
    return m_buildings.back();
}

bool BuildingSystem::RemoveBuildingById(int id) {
    auto it = std::find_if(m_buildings.begin(), m_buildings.end(),
                           [id](const PlacedBuilding& b) { return b.id == id; });
    if (it == m_buildings.end()) {
        return false;
    }
    m_buildings.erase(it);
    return true;
}

int BuildingSystem::FindBuildingAtPosition(Vector2 pos, float radius) const {
    const float r2 = radius * radius;
    for (const auto& b : m_buildings) {
        const float dx = b.position.x - pos.x;
        const float dy = b.position.y - pos.y;
        if ((dx * dx + dy * dy) <= r2) {
            return b.id;
        }
    }
    return -1;
}

const PlacedBuilding* BuildingSystem::GetBuildingById(int id) const {
    for (const auto& b : m_buildings) {
        if (b.id == id) {
            return &b;
        }
    }
    return nullptr;
}

PlacedBuilding* BuildingSystem::GetBuildingById(int id) {
    for (auto& b : m_buildings) {
        if (b.id == id) {
            return &b;
        }
    }
    return nullptr;
}

const BuildingsVec& BuildingSystem::GetBuildings() const {
    return m_buildings;
}

BuildingsVec BuildingSystem::GetCompletedBuildings() const {
    BuildingsVec completed;
    for (const auto& b : m_buildings) {
        if (!b.underConstruction) {
            completed.push_back(b);
        }
    }
    return completed;
}

BuildingsVec BuildingSystem::GetConstructionSites() const {
    BuildingsVec sites;
    for (const auto& b : m_buildings) {
        if (b.underConstruction) {
            sites.push_back(b);
        }
    }
    return sites;
}

bool BuildingSystem::IsPlacing() const {
    return m_isPlacing;
}

bool BuildingSystem::CanBuildMoreOfType(BuildingType type) const {
    if (type == BuildingType::COUNT) {
        return false;
    }
    const bool unique = (type == BuildingType::TOWN_HALL ||
                         type == BuildingType::MARKET ||
                         type == BuildingType::MARCHE ||
                         BuildingDatabase::IsUniqueBuilding(type));
    if (unique) {
        int count = 0;
        for (const auto& b : m_buildings) {
            if (b.type == type) {
                ++count;
            }
        }
        return count < 1;
    }
    return true;
}

void BuildingSystem::StartPlacing(BuildingType type) {
    if (type == BuildingType::COUNT) {
        return;
    }
    m_isPlacing = true;
    m_placingType = type;
    m_lastPlacementCancelled = false;
    m_lastCancelledType = BuildingType::COUNT;
}

void BuildingSystem::CancelPlacing() {
    if (!m_isPlacing) {
        return;
    }
    m_lastCancelledType = m_placingType;
    m_lastPlacementCancelled = true;
    m_isPlacing = false;
}

BuildingType BuildingSystem::GetPlacingType() const {
    return m_placingType;
}

bool BuildingSystem::ConsumePlacementCancelled(BuildingType& outCancelledType) {
    if (!m_lastPlacementCancelled) {
        return false;
    }
    outCancelledType = m_lastCancelledType;
    m_lastPlacementCancelled = false;
    m_lastCancelledType = BuildingType::COUNT;
    return true;
}

void BuildingSystem::HandlePlacementInput(Vector2 mouse,
                                          int screenWidth,
                                          int screenHeight,
                                          const std::vector<ResourceNode>& resourceNodes) {
    (void)screenWidth;
    (void)screenHeight;
    (void)resourceNodes;
    if (!m_isPlacing) {
        return;
    }
    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) || IsKeyPressed(KEY_ESCAPE)) {
        CancelPlacing();
        return;
    }
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if (!CanBuildMoreOfType(m_placingType)) {
            CancelPlacing();
            return;
        }
        AddBuilding(m_placingType, mouse, 1, true);
        m_isPlacing = false;
    }
}

void BuildingSystem::Update(float dt) {
    int dummyPop = 0;
    int dummyGold = 0;
    UpdateSites(dt, dummyPop, dummyGold);
}

void BuildingSystem::UpdateSites(float dt, int& maxPopulation, int& gold) {
    (void)gold;
    if (dt <= 0.0f) {
        return;
    }
    for (auto& b : m_buildings) {
        if (!b.underConstruction) {
            continue;
        }
        const float buildTime = std::max(0.5f, DureeConstructionParDefaut(b.type));
        b.buildProgress = std::min(1.0f, b.buildProgress + dt / buildTime);
        if (b.buildProgress >= 1.0f) {
            b.buildProgress = 1.0f;
            b.underConstruction = false;
            m_finishedReady = true;
            m_lastFinishedPos = b.position;
            m_lastFinishedType = b.type;
            if (EstMaisonBatiment(b)) {
                maxPopulation += kPeasantsPerCompletedHouse;
            }
        }
    }
}

void BuildingSystem::Update() {
    Update(GetFrameTime());
}

bool BuildingSystem::HasFinishedBuildingReady() const {
    return m_finishedReady;
}

Vector2 BuildingSystem::GetLastFinishedBuildingPos() const {
    return m_lastFinishedPos;
}

BuildingType BuildingSystem::GetLastFinishedBuildingType() const {
    return m_lastFinishedType;
}

bool BuildingSystem::ConsumeFinishedBuilding(BuildingType& outType, Vector2& outPos) {
    if (!m_finishedReady) {
        return false;
    }
    outType = m_lastFinishedType;
    outPos = m_lastFinishedPos;
    m_finishedReady = false;
    m_lastFinishedType = BuildingType::COUNT;
    return true;
}

void BuildingSystem::Draw(float time, int selectedBuildingId, bool drawDefenseTowers) const {
    for (const auto& b : m_buildings) {
        if (!drawDefenseTowers && EstTourDefense(b.type)) {
            continue;
        }
        const bool isSelected = (b.id == selectedBuildingId);
        const Color fillColor = b.underConstruction ? Color{150, 135, 105, 235} : Color{95, 120, 165, 255};
        const Color borderColor = isSelected ? YELLOW : (b.underConstruction ? ORANGE : RAYWHITE);
        const Rectangle rect{b.position.x - 22.0f, b.position.y - 22.0f, 44.0f, 44.0f};
        DrawRectangleRec(rect, fillColor);
        DrawRectangleLinesEx(rect, isSelected ? 3.0f : 2.0f, borderColor);
        if (b.underConstruction) {
            const float ratio = std::clamp(b.buildProgress, 0.0f, 1.0f);
            DrawRectangle(static_cast<int>(b.position.x - 22.0f),
                          static_cast<int>(b.position.y + 26.0f),
                          44,
                          6,
                          Color{40, 40, 40, 220});
            DrawRectangle(static_cast<int>(b.position.x - 22.0f),
                          static_cast<int>(b.position.y + 26.0f),
                          static_cast<int>(44.0f * ratio),
                          6,
                          GREEN);
        } else {
            const float pulse = 1.0f + 0.04f * std::sin(time * 3.0f + static_cast<float>(b.id));
            DrawCircleLines(static_cast<int>(b.position.x),
                            static_cast<int>(b.position.y),
                            24.0f * pulse,
                            Fade(GOLD, isSelected ? 0.90f : 0.35f));
        }
    }
}

void BuildingSystem::Draw(Vector2 mouse, const std::vector<ResourceNode>& resourceNodes) const {
    (void)resourceNodes;
    if (!m_isPlacing) {
        return;
    }
    const bool canPlace = CanBuildMoreOfType(m_placingType);
    const Color ghostFill = canPlace ? Fade(GREEN, 0.35f) : Fade(RED, 0.35f);
    const Color ghostBorder = canPlace ? LIME : RED;
    DrawRectangleRec({mouse.x - 22.0f, mouse.y - 22.0f, 44.0f, 44.0f}, ghostFill);
    DrawRectangleLinesEx({mouse.x - 22.0f, mouse.y - 22.0f, 44.0f, 44.0f}, 2.0f, ghostBorder);
}