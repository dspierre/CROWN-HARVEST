//
// Created by pmboulnois on 24/11/2026.
//
#include "SpellGameController.h"
#include <algorithm>
#include "raymath.h"
#include "EconomyManager.h"
#include "EnemyManager.h"
#include "SpellTargetEnemy.h"
#include "SpellVisuals.h"
#include "spellCombat.h"
#include "TechnologyTreeView.h"
#include "RangerInterfaceManager.h"
#include "CavalryInterfaceManager.h"
void SpellGameController::DrawVisualEffect(const WorldSpellVisualEffect& fx, float time) {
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
bool SpellGameController::CastSpellOnEnemiesInRadius(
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
const char* SpellGameController::TechTypeToTreeId(TechnologyType type) {
    switch (type) {
        case TechnologyType::EXTRACTION_SURFACE:         return "extraction_surface";
        case TechnologyType::SYLVICULTURE_OPTIMISEE:     return "sylviculture_optimisee";
        case TechnologyType::CARRIERES_OUTILLEES:        return "carrieres_outillees";
        case TechnologyType::COMMERCANTS_ITINERANTS:     return "commercants_itinerants";
        case TechnologyType::RATIONNEMENT_TACTIQUE:      return "rationnement_tactique";
        case TechnologyType::CARTOGRAPHIE_COMMERCIALE:   return "cartographie_commerciale";
        case TechnologyType::FOURNEAUX_AMELIORES:        return "fourneaux_ameliores";
        case TechnologyType::OUTILS_ACIER_TREMPE:        return "outils_acier_trempe";
        case TechnologyType::STANDARDISATION_MONNAIES:   return "standardisation_monNAIES";
        case TechnologyType::OPTIMISATION_RECOLTES:      return "optimisation_recoltes";
        case TechnologyType::LOGISTIQUE_MILITAIRE:       return "logistique_militaire";
        case TechnologyType::MAITRISE_OR_ALCHIMIQUE:     return "maitrise_or_alchimique";
        case TechnologyType::POINTES_FLECHES_DURCIES:    return "pointes_fleches_durcies";
        case TechnologyType::BRISE_BOUCLIERS:            return "brise_boucliers";
        case TechnologyType::FANIONS_RALLIEMENT:         return "fanions_ralliement";
        case TechnologyType::GRAISSES_INFLAMMABLES:      return "graisses_inflammables";
        case TechnologyType::CONSTRUCTION_PIEUX:         return "construction_pieux";
        case TechnologyType::GUET_BASE:                  return "guet_base";
        case TechnologyType::POUDRE_NOIRE_EXPLOSIVE:     return "poudre_noire_explosive";
        case TechnologyType::ENTRAINEMENT_VETERANS:      return "entrainement_veterans";
        case TechnologyType::TACTIQUES_EMBUSCADE:        return "tactiques_embuscade";
        case TechnologyType::FONDERIE_PRECISION:         return "fonderie_precision";
        case TechnologyType::BALISTIQUE_AVANCEE:         return "balistique_avancee";
        case TechnologyType::AFFUTAGE_LAMES:             return "affutage_lames";
        case TechnologyType::HERISSONS_ANTI_CAVALERIE:   return "herissons_anti_cavalerie";
        case TechnologyType::GONDS_RENFORCES:            return "gonds_renforces";
        case TechnologyType::EGOUTS_FORTIFIES:           return "egouts_fortifies";
        case TechnologyType::ECLAIREURS_REMPARTS:        return "eclaireurs_remparts";
        case TechnologyType::RENFORCEMENT_STRUCTUREL:    return "renforcement_structurel";
        case TechnologyType::RESEAU_COMMUNICATION:       return "reseau_communication";
        case TechnologyType::MAITRISE_ARCANIQUE:         return "maitrise_arcanique";
        case TechnologyType::ARCHITECTURE_RENFORCEE:     return "architecture_renforcee";
        case TechnologyType::ALCHIMIE_FER:               return "alchimie_fer";
        case TechnologyType::BOUCLIER_ENERGETIQUE_REACTIF: return "bouclier_energetique_reactif";
        case TechnologyType::CHAMP_STASE_DEFENSIF:       return "champ_stase_defensif";
        case TechnologyType::CITADELLE_IMPENETRABLE:     return "citadelle_impenetrable";
        case TechnologyType::COUNT:
        default:                                         return "";
    }
}
int SpellGameController::GetTotalFood(int food, const EconomyManager& econ) {
    return std::max(0, food + econ.GetBread());
}
bool SpellGameController::CanAffordTech(const TechnologyCost& cost, int gold, int wood, int stone, int totalFood) {
    return gold >= cost.gold && wood >= cost.wood && stone >= cost.stone && totalFood >= cost.food;
}
void SpellGameController::SpendResources(int costGold, int costWood, int costStone, int costFood,
                                         int& gold, int& wood, int& stone, int& food) {
    gold = std::max(0, gold - costGold);
    wood = std::max(0, wood - costWood);
    stone = std::max(0, stone - costStone);
    food = std::max(0, food - costFood);
}
void SpellGameController::SpendTechCost(const TechnologyCost& cost, int& gold, int& wood, int& stone, int& food) {
    SpendResources(cost.gold, cost.wood, cost.stone, cost.food, gold, wood, stone, food);
}
void SpellGameController::SpendUnitCost(const UnitCost& cost, int& gold, int& wood, int& stone, int& food) {
    SpendResources(cost.gold, cost.wood, cost.stone, cost.food, gold, wood, stone, food);
}
void SpellGameController::SpendCavalryCost(const CavalryUnitCost& cost, int& gold, int& wood, int& stone, int& food) {
    SpendResources(cost.gold, cost.wood, cost.stone, cost.food, gold, wood, stone, food);
}
void SpellGameController::UpdateAndCast(SpellGameplayContext& ctx) {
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