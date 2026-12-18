//
// Created by pmboulnois on 24/11/2026.
//

#ifndef UNTITLED2_SPELLGAMECONTROLLER_H
#define UNTITLED2_SPELLGAMECONTROLLER_H

#endif //UNTITLED2_SPELLGAMECONTROLLER_H
#ifndef SPELL_GAME_CONTROLLER_H
#define SPELL_GAME_CONTROLLER_H

#include <array>
#include <vector>
#include "raylib.h"
#include "SpellData.h"
#include "SpellSystem.h"
#include "SpellInterfaceManager.h"
#include "TechnologyData.h"
#include "UnitSystem.h"
#include "CavalryUnitSystem.h"
#include "CavalryUnitData.h"
struct UnitCost;
class EconomyManager;
class EnemyManager;
class TechnologyTreeView;
class RangerInterfaceManager;
class CavalryInterfaceManager;
struct WorldSpellVisualEffect {
    SpellType type = SpellType::COUNT;
    Vector2 origin = { 0.0f, 0.0f };
    float radius = 80.0f;
    float timer = 0.0f;
    float duration = 0.65f;
    std::vector<Vector2> chainPoints;
};
struct SpellGameplayContext {
    float dt = 0.0f;
    Vector2 mouse = { 0.0f, 0.0f };
    bool intermission = false;
    bool placingBuilding = false;
    bool anyShopOpen = false;
    int& lives;
    int& gold;
    int& wood;
    int& stone;
    int& food;
    int& totalFood;
    const EconomyManager& economyManager;
    EnemyManager& enemyManager;
    SpellSystem& spellSystem;
    SpellInterfaceManager& spellInterfaceManager;
    TechnologyTreeView& techTreeView;
    RangerInterfaceManager& rangerInterfaceManager;
    CavalryInterfaceManager& cavalryInterfaceManager;
    std::array<float, static_cast<size_t>(SpellType::COUNT)>& spellCooldownTimers;
    std::vector<WorldSpellVisualEffect>& activeSpellEffects;
};
class SpellGameController {
public:
    static void UpdateAndCast(SpellGameplayContext& ctx);
    static void DrawVisualEffect(const WorldSpellVisualEffect& fx, float time);
    static int GetTotalFood(int food, const EconomyManager& econ);
    static const char* TechTypeToTreeId(TechnologyType type);
    static bool CanAffordTech(const TechnologyCost& cost, int gold, int wood, int stone, int totalFood);
    static void SpendTechCost(const TechnologyCost& cost, int& gold, int& wood, int& stone, int& food);
    static void SpendUnitCost(const UnitCost& cost, int& gold, int& wood, int& stone, int& food);
    static void SpendCavalryCost(const CavalryUnitCost& cost, int& gold, int& wood, int& stone, int& food);
private:
    static void SpendResources(int costGold, int costWood, int costStone, int costFood,
                               int& gold, int& wood, int& stone, int& food);
    static bool CastSpellOnEnemiesInRadius(Spell& spell, Vector2 castPos, float radius,
                                           std::vector<class Enemy>& enemies);
};

#endif