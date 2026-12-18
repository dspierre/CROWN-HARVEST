//
// Created by pmboulnois on 22/11/2026.
//

#ifndef UNTITLED2_SPELLCOMBATSYSTEM_H
#define UNTITLED2_SPELLCOMBATSYSTEM_H

#endif //UNTITLED2_SPELLCOMBATSYSTEM_H
#pragma once

#include <array>
#include <vector>
#include "raylib.h"
#include "SpellData.h"
#include "EnemyManager.h"
#include "EconomyManager.h"
#include "SpellSystem.h"
#include "SpellInterfaceManager.h"
#include "TechnologyTreeView.h"
#include "RangerInterfaceManager.h"
#include "CavalryInterfaceManager.h"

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
void DrawWorldSpellVisualEffect(const WorldSpellVisualEffect& fx, float time);
bool CastSpellOnEnemiesInRadius(
    Spell& spell,
    Vector2 castPos,
    float radius,
    std::vector<Enemy>& enemies
);
void UpdateSpellsAndCast(SpellGameplayContext& ctx);
