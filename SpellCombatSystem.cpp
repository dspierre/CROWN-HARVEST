//
// Created by pmboulnois on 22/11/2026.
//
#include "SpellCombatSystem.h"
#include <algorithm>
#include "raymath.h"
#include "SpellTargetEnemy.h"
#include "spellCombat.h"
#include "SpellVisuals.h"
#include "GameUtils.h"

void DrawWorldSpellVisualEffect(const WorldSpellVisualEffect& fx, float time) {
    if (fx.type == SpellType::COUNT || fx.timer <= 0.0f) {
        return;
    }
    const float safeDuration = std::max(0.01f, fx.duration);
    const float progress = 1.0f - (fx.timer / safeDuration);
    const float intensity = std::clamp(1.0f - progress * 0.7f, 0.15f, 1.5f);
    if (fx.type == SpellType::CHAINE_ECLAIRS && fx.chainPoints.size() >= 2) {
        SpellVisuals::DrawChainLightningVisual(
            fx.chainPoints.data(),
            static_cast<int>(fx.chainPoints.size()),
            time
        );
    } else if (fx.type == SpellType::MUR_FEU) {
        const float halfSpan = std::max(45.0f, fx.radius * 0.85f);
        const Vector2 start = { fx.origin.x - halfSpan, fx.origin.y };
        const Vector2 end   = { fx.origin.x + halfSpan, fx.origin.y };
        SpellVisuals::DrawFireWallVisual(start, end, 24.0f * intensity, time);
    } else {
        SpellVisuals::DrawSpellIllustration(fx.type, fx.origin, fx.radius, time, intensity);
    }
}

bool CastSpellOnEnemiesInRadius(
    Spell& spell,
    Vector2 castPos,
    float radius,
    std::vector<Enemy>& enemies
) {
    if (radius <= 0.0f || spell.type == SpellType::COUNT || spell.cooldownTimer > 0.0f) {
        return false;
    }
    Spell castState = spell;
    if (!SpellCombat::TryCastSpell(castState)) {
        return false;
    }
    spell.cooldownTimer = castState.cooldownTimer;

    const SpellInfo& info = SpellDatabase::GetInfo(spell.type);
    const float baseDamage = std::max(0.0f, info.damage);
    for (Enemy& enemy : enemies) {
        if (!enemy.active || enemy.health <= 0.0f) {
            continue;
        }
        if (Vector2Distance(castPos, enemy.position) > radius) {
            continue;
        }
        SpellTargetEnemy target;
        target.position = enemy.position;
        target.hp = enemy.health;
        target.armor = 0.0f;
        target.cursed = false;
        target.hp = std::max(0.0f, target.hp - baseDamage);
        enemy.health = target.hp;
    }
    return true;
}

void UpdateSpellsAndCast(SpellGameplayContext& ctx) {
    ctx.spellInterfaceManager.SetAvailableMages(ctx.spellSystem.GetMageCount());
    ctx.spellInterfaceManager.Update(ctx.dt, ctx.spellSystem);
    for (float& cd : ctx.spellCooldownTimers) {
        cd = std::max(0.0f, cd - ctx.dt);
    }
    for (auto& spellEffect : ctx.activeSpellEffects) {
        spellEffect.timer = std::max(0.0f, spellEffect.timer - ctx.dt);
    }
    ctx.activeSpellEffects.erase(
        std::remove_if(ctx.activeSpellEffects.begin(), ctx.activeSpellEffects.end(),
                       [](const WorldSpellVisualEffect& item) { return item.timer <= 0.0f; }),
        ctx.activeSpellEffects.end()
    );
    if (!ctx.intermission &&
        !ctx.placingBuilding &&
        !ctx.techTreeView.IsVisible() &&
        !ctx.rangerInterfaceManager.IsOpen() &&
        !ctx.cavalryInterfaceManager.IsOpen()) {
        int spellGoldGain = 0;
        ctx.spellInterfaceManager.HandleInput(
            ctx.mouse, ctx.spellSystem, ctx.gold, ctx.stone, ctx.wood, ctx.food, spellGoldGain
        );
        ctx.gold += spellGoldGain;
        ctx.totalFood = GetTotalFood(ctx.food, ctx.economyManager);
    }
    constexpr Rectangle resourceBar = { 20.0f, 78.0f, 1050.0f, 42.0f };
    const SpellType selectedSpell = ctx.spellInterfaceManager.GetSelectedSpell();
    if (!ctx.intermission &&
        !ctx.placingBuilding &&
        !ctx.anyShopOpen &&
        ctx.lives > 0 &&
        !CheckCollisionPointRec(ctx.mouse, resourceBar) &&
        selectedSpell != SpellType::COUNT &&
        IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
        const auto& info = SpellDatabase::GetInfo(selectedSpell);
        const float radius = (info.radius > 0.0f) ? info.radius : 90.0f;
        const size_t spellIdx = static_cast<size_t>(selectedSpell);
        Spell spellInstance;
        spellInstance.type = selectedSpell;
        spellInstance.cooldown = std::max(0.0f, info.cooldown);
        spellInstance.cooldownTimer = (spellIdx < ctx.spellCooldownTimers.size())
            ? ctx.spellCooldownTimers[spellIdx]
            : 0.0f;
        if (CastSpellOnEnemiesInRadius(spellInstance, ctx.mouse, radius, ctx.enemyManager.GetEnemies())) {
            if (spellIdx < ctx.spellCooldownTimers.size()) {
                ctx.spellCooldownTimers[spellIdx] = std::max(spellInstance.cooldownTimer, info.cooldown);
            }
            WorldSpellVisualEffect createdFx;
            createdFx.type = selectedSpell;
            createdFx.origin = ctx.mouse;
            createdFx.radius = radius;
            createdFx.duration = (selectedSpell == SpellType::MUR_FEU) ? 1.4f : 0.65f;
            createdFx.timer = createdFx.duration;
            if (selectedSpell == SpellType::CHAINE_ECLAIRS) {
                createdFx.chainPoints.push_back(ctx.mouse);

                struct CandidateTarget {
                    float distSq = 0.0f;
                    Vector2 pos = { 0.0f, 0.0f };
                };
                std::vector<CandidateTarget> candidates;
                const float maxChainRadius = radius * 1.4f;
                const float maxChainRadiusSq = maxChainRadius * maxChainRadius;
                for (const auto& enemy : ctx.enemyManager.GetEnemies()) {
                    if (!enemy.active || enemy.health <= 0.0f) {
                        continue;
                    }
                    const float dx = enemy.position.x - ctx.mouse.x;
                    const float dy = enemy.position.y - ctx.mouse.y;
                    const float dSq = dx * dx + dy * dy;
                    if (dSq <= maxChainRadiusSq) {
                        candidates.push_back(CandidateTarget{ dSq, enemy.position });
                    }
                }
                std::sort(candidates.begin(), candidates.end(),
                          [](const CandidateTarget& a, const CandidateTarget& b) {
                              return a.distSq < b.distSq;
                          });
                constexpr int kMaxExtraTargets = 4;
                const int countToAdd = std::min(kMaxExtraTargets, static_cast<int>(candidates.size()));
                for (int i = 0; i < countToAdd; ++i) {
                    createdFx.chainPoints.push_back(candidates[i].pos);
                }
                if (createdFx.chainPoints.size() < 2) {
                    createdFx.chainPoints.push_back(Vector2{ ctx.mouse.x + 70.0f, ctx.mouse.y - 25.0f });
                }
            }
            ctx.activeSpellEffects.push_back(createdFx);
        }
    }
}