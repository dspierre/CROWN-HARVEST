#ifndef PEASANTMANAGER_H
#define PEASANTMANAGER_H

#include "raylib.h"
#include <vector>
#include "Peasant.h"
#include "Environment.h"
#include "BuildingSystem.h"

struct GameState;

class PeasantManager {
private:
    std::vector<Peasant> peasants;
    Peasant* selectedPeasant = nullptr;

    bool hasPendingTarget = false;
    Vector2 pendingTargetPos = { 0.0f, 0.0f };
    ResourceType pendingResourceType = ResourceType::NONE;

    bool hasPendingBuildingTarget = false;
    Vector2 pendingBuildingPos = { 0.0f, 0.0f };
    BuildingType pendingBuildingType = BuildingType::COUNT;

    bool hasFinishedBuildingContext = false;
    Vector2 finishedBuildingPos = { 0.0f, 0.0f };
    BuildingType finishedBuildingType = BuildingType::SCIERIE;

    void AssignPeasantToBuilding(
        Peasant& p,
        BuildingType bType,
        Vector2 bPos,
        const BuildingSystem& buildingSystem,
        const std::vector<ResourceNode>& nodes
    );

public:
    PeasantManager();
    std::vector<Peasant>& GetPeasants();
    int GetActivePeasantsCount() const;
    bool HasSelectedPeasant() const { return selectedPeasant != nullptr && selectedPeasant->alive; }
    void ClearSelection();

    void SpawnPeasants(int count = BuildingSystem::kPeasantsPerCompletedHouse,
                       Vector2 aroundPos = { 0.0f, 0.0f });
    void Update(
        float dt,
        float unitSpeedMultiplier,
        int& woodRef,
        int& stoneRef,
        int& wheatRef,
        const std::vector<ResourceNode>& nodes,
        const BuildingSystem& buildingSystem
    );
    void HandleInput(
        Vector2 mouse,
        bool isIntermission,
        bool isPlacing,
        bool isShopOpen,
        bool isTechShopOpen,
        bool& clickedOnAction,
        const BuildingSystem& buildingSystem,
        const std::vector<ResourceNode>& nodes,
        GameState* gameState = nullptr
    );

    bool IsTextureReady(const Texture & texture);

    void Draw(Texture2D peasantTexture, Vector2 mouse, const BuildingSystem& buildingSystem);

    void AddPeasant(Vector2 pos);
};

#endif // PEASANTMANAGER_H