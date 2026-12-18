#pragma once
#include "raylib.h"
#include "GameState.h"
#include "BuildingSystem.h"
#include "BuildingShop.h"
#include "BuildingInterfaceManager.h"
#include "Environment.h"
#include "TowerManager.h"
#include "TowerPlacementRule.h"
#include "EnemyManager.h"
#include "LevelManager.h"
#include "UnitSystem.h"
#include "PeasantManager.h"
#include "PeasantOrderPanel.h"
#include "EconomyBridge.h"
#include "EconomyManager.h"
#include "MarketManager.h"
#include "SpellSystem.h"
#include "SpellInterfaceManager.h"
#include "ArcaneWorldController.h"
#include "RangerInterfaceManager.h"
#include "CavalryInterfaceManager.h"
#include "NainCampaignSystem.h"
#include "TechnologyData.h"
#include "technologyTree.h"
#include "TechnologyTreeView.h"
#include "ResearchManager.h"

enum class EtatMenuNain {
    Aucun,
    ForgeBriseFer,
    AtelierSiege
};

struct GameInputContext {
    GameState& state;
    float dt;
    Vector2 mouse;
    bool leftClickPressed;
    bool intermission;
    bool placingBuilding;
    bool anyShopOpen;
    int& totalFood;
    BuildingSystem& buildingSystem;
    BuildingShop& buildingShop;
    BuildingInterfaceManager& buildingInterfaceManager;
    Environment& env;
    TowerManager& towerManager;
    TowerPlacementRule& placementRule;
    EnemyManager& enemyManager;
    LevelManager& levelManager;
    UnitSystem& unitSystem;
    PeasantManager& peasantManager;
    PeasantOrderPanel& peasantOrderPanel;
    EconomyBridge& economyBridge;
    EconomyManager& economyManager;
    MarketManager& marketManager;
    SpellSystem& spellSystem;
    SpellInterfaceManager& spellInterfaceManager;
    ArcaneWorldController& arcaneWorldController;
    RangerInterfaceManager& rangerInterfaceManager;
    CavalryInterfaceManager& cavalryInterfaceManager;
    TechnologyTree& techTree;
    TechnologyTreeView& techTreeView;
    ResearchManager& researchManager;
    NainCampaignSystem* nainSystem = nullptr;
};

class GameInputController {
public:
    void HandleFrameInput(GameInputContext& ctx);
    void DrawOverlay(const GameState& state) const;
};