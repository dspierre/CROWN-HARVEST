#pragma once

#include "raylib.h"
#include <vector>
#include "BuildingInterfaceManager.h"
#include "ResearchManager.h"

struct GameState;
struct AssetStore;
struct WorldSpellVisualEffect;
struct ChaosMaterials;
class Environment;
class TowerManager;
class EnemyManager;
class LevelManager;
class HUD;
class BuildingShop;
class BuildingSystem;
class UnitSystem;
class EconomyManager;
class EconomyBridge;
class PeasantManager;
class PeasantOrderPanel;
class MarketManager;
class SpellSystem;
class SpellInterfaceManager;
class ArcaneWorldController;
class RangedUnitSystem;
class RangedUnitRenderer;
class RangerInterfaceManager;
class CavalryUnitSystem;
class CavalryUnitRenderer;
class CavalryInterfaceManager;
class TechnologyTreeView;
class NainCampaignSystem;
class GameInputController;
class ElvenCavalryUnitSystem;
class CavalryRendererElfe;
class CavalryInterfaceElfe;
class ChaosMarauderSystem;
class ChaosMarauderRenderer;
class ChaosMaterialBar;
class ChaosInvocationController;

enum class TechnologyType;

struct ActiveResearchInfo {
    TechnologyType type;
    float progress01 = 0.0f;
};

struct ChaosMaterialsRenderInfo {
    int skulls = 0;
    int favor = 0;
    int summonThreshold = 180;
};

struct GameRenderContext {
    const GameState& state;
    const AssetStore& assets;
    float time = 0.0f;
    Vector2 mouse{ 0.0f, 0.0f };
    bool intermission = false;
    bool waveActive = false;
    int activePeasants = 0;
    int totalFood = 0;
    const ActiveResearchInfo& activeResearch;
    const std::vector<WorldSpellVisualEffect>& activeSpellEffects;
    Environment& env;
    TowerManager& towerManager;
    EnemyManager& enemyManager;
    LevelManager& levelManager;
    HUD& hud;
    BuildingShop& buildingShop;
    BuildingSystem& buildingSystem;
    BuildingInterfaceManager& buildingInterfaceManager;
    UnitSystem& unitSystem;
    EconomyManager& economyManager;
    EconomyBridge& economyBridge;
    PeasantManager& peasantManager;
    PeasantOrderPanel& peasantOrderPanel;
    MarketManager& marketManager;
    SpellSystem& spellSystem;
    SpellInterfaceManager& spellInterfaceManager;
    ArcaneWorldController& arcaneWorldController;
    RangedUnitSystem& rangedUnitSystem;
    RangedUnitRenderer& rangedUnitRenderer;
    RangerInterfaceManager& rangerInterfaceManager;
    CavalryUnitSystem& cavalryUnitSystem;
    CavalryUnitRenderer& cavalryUnitRenderer;
    CavalryInterfaceManager& cavalryInterfaceManager;
    TechnologyTreeView& techTreeView;

    NainCampaignSystem* nainSystem = nullptr;
    GameInputController* inputController = nullptr;

    ChaosMaterialsRenderInfo chaosMaterials{};

    bool isElfeActive = false;
    ElvenCavalryUnitSystem* elvenCavalrySystem = nullptr;
    CavalryRendererElfe* elvenCavalryRenderer = nullptr;
    CavalryInterfaceElfe* elvenCavalryUI = nullptr;

    const ChaosMarauderSystem* chaosMarauderSystem = nullptr;
    const ChaosMarauderRenderer* chaosMarauderRenderer = nullptr;
    const ChaosMaterialBar* chaosMaterialBar = nullptr;
    const ChaosMaterials* chaosMaterialsPtr = nullptr;
    ChaosInvocationController* chaosInvocationController = nullptr;

    GameRenderContext(
        const GameState& state_arg,
        const AssetStore& assets_arg,
        float time_arg,
        Vector2 mouse_arg,
        bool intermission_arg,
        bool wave_active_arg,
        int active_peasants_arg,
        int total_food_arg,
        const ActiveResearchInfo& active_research_arg,
        const std::vector<WorldSpellVisualEffect>& active_spell_effects_arg,
        Environment& env_arg,
        TowerManager& tower_manager_arg,
        EnemyManager& enemy_manager_arg,
        LevelManager& level_manager_arg,
        HUD& hud_arg,
        BuildingShop& building_shop_arg,
        BuildingSystem& building_system_arg,
        BuildingInterfaceManager& building_interface_manager_arg,
        UnitSystem& unit_system_arg,
        EconomyManager& economy_manager_arg,
        EconomyBridge& economy_bridge_arg,
        PeasantManager& peasant_manager_arg,
        PeasantOrderPanel& peasant_order_panel_arg,
        MarketManager& market_manager_arg,
        SpellSystem& spell_system_arg,
        SpellInterfaceManager& spell_interface_manager_arg,
        ArcaneWorldController& arcane_world_controller_arg,
        RangedUnitSystem& ranged_unit_system_arg,
        RangedUnitRenderer& ranged_unit_renderer_arg,
        RangerInterfaceManager& ranger_interface_manager_arg,
        CavalryUnitSystem& cavalry_unit_system_arg,
        CavalryUnitRenderer& cavalry_unit_renderer_arg,
        CavalryInterfaceManager& cavalry_interface_manager_arg,
        TechnologyTreeView& technology_tree_view_arg,
        NainCampaignSystem* nain_system_arg = nullptr,
        GameInputController* input_controller_arg = nullptr,
        bool is_elfe_active_arg = false,
        ElvenCavalryUnitSystem* elven_cavalry_system_arg = nullptr,
        CavalryRendererElfe* elven_cavalry_renderer_arg = nullptr,
        CavalryInterfaceElfe* elven_cavalry_ui_arg = nullptr,
        const ChaosMarauderSystem* chaos_marauder_system_arg = nullptr,
        const ChaosMarauderRenderer* chaos_marauder_renderer_arg = nullptr,
        const ChaosMaterialBar* chaos_material_bar_arg = nullptr,
        const ChaosMaterials* chaos_materials_ptr_arg = nullptr,
        ChaosInvocationController* chaos_invocation_controller_arg = nullptr
    )
        : state(state_arg),
          assets(assets_arg),
          time(time_arg),
          mouse(mouse_arg),
          intermission(intermission_arg),
          waveActive(wave_active_arg),
          activePeasants(active_peasants_arg),
          totalFood(total_food_arg),
          activeResearch(active_research_arg),
          activeSpellEffects(active_spell_effects_arg),
          env(env_arg),
          towerManager(tower_manager_arg),
          enemyManager(enemy_manager_arg),
          levelManager(level_manager_arg),
          hud(hud_arg),
          buildingShop(building_shop_arg),
          buildingSystem(building_system_arg),
          buildingInterfaceManager(building_interface_manager_arg),
          unitSystem(unit_system_arg),
          economyManager(economy_manager_arg),
          economyBridge(economy_bridge_arg),
          peasantManager(peasant_manager_arg),
          peasantOrderPanel(peasant_order_panel_arg),
          marketManager(market_manager_arg),
          spellSystem(spell_system_arg),
          spellInterfaceManager(spell_interface_manager_arg),
          arcaneWorldController(arcane_world_controller_arg),
          rangedUnitSystem(ranged_unit_system_arg),
          rangedUnitRenderer(ranged_unit_renderer_arg),
          rangerInterfaceManager(ranger_interface_manager_arg),
          cavalryUnitSystem(cavalry_unit_system_arg),
          cavalryUnitRenderer(cavalry_unit_renderer_arg),
          cavalryInterfaceManager(cavalry_interface_manager_arg),
          techTreeView(technology_tree_view_arg),
          nainSystem(nain_system_arg),
          inputController(input_controller_arg),
          isElfeActive(is_elfe_active_arg),
          elvenCavalrySystem(elven_cavalry_system_arg),
          elvenCavalryRenderer(elven_cavalry_renderer_arg),
          elvenCavalryUI(elven_cavalry_ui_arg),
          chaosMarauderSystem(chaos_marauder_system_arg),
          chaosMarauderRenderer(chaos_marauder_renderer_arg),
          chaosMaterialBar(chaos_material_bar_arg),
          chaosMaterialsPtr(chaos_materials_ptr_arg),
          chaosInvocationController(chaos_invocation_controller_arg) {}
};

class GameWorldRenderer {
public:
    void RenderFrame(GameRenderContext& ctx);
};