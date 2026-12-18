// BuildingSystem.h
#pragma once

#include <string>
#include <vector>

#include "raylib.h"
#include "BuildingData.h"
#include "BuildingRenderer.h"
#include "Types.h"

struct ResourceNode;

struct PlacedBuilding {
    int id = 0;
    BuildingType type = BuildingType::MAISON;
    Vector2 position{0.0f, 0.0f};
    int level = 1;
    bool underConstruction = false;
    float buildProgress = 1.0f;
    std::string label;
};
using BuildingsVec = std::vector<PlacedBuilding>;
class BuildingSystem {
public:
    static constexpr int kPeasantsPerCompletedHouse = 5;
    BuildingSystem() = default;
    ~BuildingSystem() = default;
    void Clear();
    PlacedBuilding& AddBuilding(BuildingType type,
                                Vector2 pos,
                                int level = 1,
                                bool underConstruction = false,
                                const std::string& customLabel = "");
    bool RemoveBuildingById(int id);
    int FindBuildingAtPosition(Vector2 pos, float radius = 24.0f) const;
    const PlacedBuilding* GetBuildingById(int id) const;
    PlacedBuilding* GetBuildingById(int id);
    const BuildingsVec& GetBuildings() const;
    BuildingsVec GetCompletedBuildings() const;
    BuildingsVec GetConstructionSites() const;
    bool IsPlacing() const;
    bool CanBuildMoreOfType(BuildingType type) const;
    void StartPlacing(BuildingType type);
    void CancelPlacing();
    BuildingType GetPlacingType() const;
    // Retourne true une seule fois si la pose a ete annulee, et remplit outCancelledType
    bool ConsumePlacementCancelled(BuildingType& outCancelledType);
    void HandlePlacementInput(Vector2 mouse,
                              int screenWidth,
                              int screenHeight,
                              const std::vector<ResourceNode>& resourceNodes);
    void Update(float dt);
    void UpdateSites(float dt, int& maxPopulation, int& gold);
    bool HasFinishedBuildingReady() const;
    Vector2 GetLastFinishedBuildingPos() const;
    BuildingType GetLastFinishedBuildingType() const;
    // Retourne true une seule fois lorsqu'un chantier vient de se terminer
    bool ConsumeFinishedBuilding(BuildingType& outType, Vector2& outPos);
    void Draw(float time, int selectedBuildingId = -1, bool drawDefenseTowers = true) const;
    void Draw(Vector2 mouse, const std::vector<ResourceNode>& resourceNodes) const;
    void Update();
private:
    BuildingsVec m_buildings;
    int m_nextId = 1;
    bool m_isPlacing = false;
    BuildingType m_placingType = BuildingType::MAISON;
    bool m_lastPlacementCancelled = false;
    BuildingType m_lastCancelledType = BuildingType::COUNT;
    bool m_finishedReady = false;
    Vector2 m_lastFinishedPos{0.0f, 0.0f};
    BuildingType m_lastFinishedType = BuildingType::COUNT;
};