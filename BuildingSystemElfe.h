#pragma once

#include "BuildingDataElfes.h"
#include "raylib.h"
#include <string>
#include <vector>

struct ResourceNode;

struct PlacedElfBuilding {
    int id = 0;
    ElfBuildingType type = ElfBuildingType::REFUGE_ARBORICOLE;
    Vector2 position{0.0f, 0.0f};
    int level = 1;
    bool underConstruction = false;
    float buildProgress = 1.0f;
    std::string label;
};

using ElfBuildingsVec = std::vector<PlacedElfBuilding>;

class BuildingSystemElfe {
public:
    static constexpr int kElvesPerCompletedRefuge = 5;

    void Clear();

    PlacedElfBuilding& AddBuilding(ElfBuildingType type,
                                   Vector2 pos,
                                   int level = 1,
                                   bool underConstruction = false,
                                   const std::string& customLabel = "");

    bool RemoveBuildingById(int id);
    int FindBuildingAtPosition(Vector2 pos, float radius = 28.0f) const;
    const PlacedElfBuilding* GetBuildingById(int id) const;
    PlacedElfBuilding* GetBuildingById(int id);

    const ElfBuildingsVec& GetBuildings() const;
    ElfBuildingsVec GetCompletedBuildings() const;
    ElfBuildingsVec GetConstructionSites() const;

    bool IsPlacing() const;
    bool CanBuildMoreOfType(ElfBuildingType type) const;
    void StartPlacing(ElfBuildingType type);
    void CancelPlacing();
    ElfBuildingType GetPlacingType() const;
    bool ConsumePlacementCancelled(ElfBuildingType& outCancelledType);

    void HandlePlacementInput(Vector2 mouse,
                              int screenWidth,
                              int screenHeight,
                              const std::vector<ResourceNode>& resourceNodes);

    void HandlePlacementInput(Vector2 mouse,
                              int screenWidth,
                              int screenHeight);

    void Update(float dt);
    void UpdateSites(float dt, int& maxPopulation, int& gold);
    void Update();

    bool HasFinishedBuildingReady() const;
    Vector2 GetLastFinishedBuildingPos() const;
    ElfBuildingType GetLastFinishedBuildingType() const;
    bool ConsumeFinishedBuilding(ElfBuildingType& outType, Vector2& outPos);

    void Draw(float time, int selectedBuildingId, bool drawDefenseTowers = true) const;
    void Draw(Vector2 mouse, const std::vector<ResourceNode>& resourceNodes) const;

private:
    ElfBuildingsVec m_buildings;
    int m_nextId = 1;

    bool m_isPlacing = false;
    ElfBuildingType m_placingType = ElfBuildingType::REFUGE_ARBORICOLE;

    bool m_lastPlacementCancelled = false;
    ElfBuildingType m_lastCancelledType = ElfBuildingType::COUNT;

    bool m_finishedReady = false;
    Vector2 m_lastFinishedPos{0.0f, 0.0f};
    ElfBuildingType m_lastFinishedType = ElfBuildingType::COUNT;
};