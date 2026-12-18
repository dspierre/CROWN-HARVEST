#include "RangedUnitSystem.h"
#include <algorithm>
#include <cmath>
#include "raymath.h"
namespace {
struct FactionShotProfile {
    float speed = 560.0f;
    float damageMult = 1.0f;
    float splashRadius = 0.0f;
    float lifetime = 2.2f;
    Color color = RAYWHITE;
    float thickness = 2.5f;
};
FactionShotProfile GetFactionProfile(RangedFaction faction) {
    switch (faction) {
        case RangedFaction::ELFES:
            return { 700.0f, 1.10f, 0.0f,  2.4f, LIME,    2.2f };
        case RangedFaction::NAINS:
            return { 520.0f, 1.25f, 0.0f,  2.2f, GOLD,    3.0f };
        case RangedFaction::CHAOS:
            return { 560.0f, 1.20f, 44.0f, 2.5f, MAROON,  3.6f };
        case RangedFaction::HOMMES:
        default:
            return { 580.0f, 1.00f, 0.0f,  2.2f, SKYBLUE, 2.5f };
    }
}
Vector2 SafeNormalize(Vector2 v, Vector2 fallback = { 1.0f, 0.0f }) {
    const float lenSq = v.x * v.x + v.y * v.y;
    if (lenSq <= 0.0001f) {
        return fallback;
    }
    const float invLen = 1.0f / std::sqrt(lenSq);
    return { v.x * invLen, v.y * invLen };
}
} // namespace
bool RangedUnitSystem::ShouldReceiveOrder(const RangedUnitInstance& u, bool onlySelected) {
    return !onlySelected || u.selected;
}
void RangedUnitSystem::SpawnUnit(Vector2 spawnPos, RangedUnitType type, RangedFaction faction) {
    const RangedUnitInfo info = RangedUnitDatabase::GetInfoForFaction(faction, type);
    RangedUnitInstance unit;
    unit.id = nextId_++;
    unit.faction = faction;
    unit.type = type;
    unit.position = spawnPos;
    unit.moveSpeed = info.moveSpeed > 0.0f ? info.moveSpeed : 110.0f;
    unit.range = info.range > 0.0f ? info.range : 260.0f;
    unit.damage = info.damage > 0.0f ? info.damage : 18.0f;
    unit.attackInterval = info.attackCooldown > 0.05f ? info.attackCooldown : 1.0f;
    unit.attackTimer = 0.0f;
    unit.active = 1;
    unit.maxHealth = info.stats.maxHealth > 0 ? info.stats.maxHealth : 100;
    unit.health = unit.maxHealth;
    if (hasRallyPoint_) {
        const float angle = static_cast<float>(units_.size()) * 1.1f;
        unit.targetPosition = {
            rallyPoint_.x + std::cos(angle) * 20.0f,
            rallyPoint_.y + std::sin(angle) * 20.0f
        };
        unit.hasMoveOrder = true;
        unit.order = RangedTacticalOrder::ADVANCE;
    } else {
        unit.targetPosition = spawnPos;
        unit.hasMoveOrder = false;
        unit.order = RangedTacticalOrder::NONE;
    }

    units_.push_back(unit);
}
void RangedUnitSystem::SetRallyPoint(Vector2 rallyPos) {
    rallyPoint_ = rallyPos;
    hasRallyPoint_ = true;
    for (size_t i = 0; i < units_.size(); ++i) {
        const float angle = static_cast<float>(i) * 1.1f;
        units_[i].targetPosition = { rallyPos.x + std::cos(angle) * 20.0f, rallyPos.y + std::sin(angle) * 20.0f };
        units_[i].hasMoveOrder = true;
        units_[i].order = RangedTacticalOrder::ADVANCE;
    }
}
bool RangedUnitSystem::SelectUnitAt(Vector2 worldPos, float pickRadius) {
    bool found = false;
    for (auto& u : units_) {
        if (!found && Vector2Distance(u.position, worldPos) <= pickRadius) {
            u.selected = true;
            found = true;
        } else {
            u.selected = false;
        }
    }
    return found;
}
void RangedUnitSystem::SelectAll() { for (auto& u : units_) u.selected = true; }
void RangedUnitSystem::ClearSelection() { for (auto& u : units_) u.selected = false; }
bool RangedUnitSystem::HasSelectedUnit() const {
    for (const auto& u : units_) if (u.selected) return true;
    return false;
}
bool RangedUnitSystem::OrderSelectedUnitsToMove(Vector2 targetPos) {
    int idx = 0;
    for (auto& u : units_) {
        if (!u.selected) continue;
        const float angle = static_cast<float>(idx++) * 1.1f;
        u.targetPosition = { targetPos.x + std::cos(angle) * 18.0f, targetPos.y + std::sin(angle) * 18.0f };
        u.hasMoveOrder = true;
        u.order = RangedTacticalOrder::ADVANCE;
    }
    return idx > 0;
}
void RangedUnitSystem::OrderAdvance(Vector2 targetPos, bool onlySelected) {
    int idx = 0;
    for (auto& u : units_) {
        if (!ShouldReceiveOrder(u, onlySelected)) continue;
        const float angle = static_cast<float>(idx++) * 1.1f;
        u.targetPosition = { targetPos.x + std::cos(angle) * 20.0f, targetPos.y + std::sin(angle) * 20.0f };
        u.hasMoveOrder = true;
        u.order = RangedTacticalOrder::ADVANCE;
    }
}

void RangedUnitSystem::OrderRetreatStep(float distance, bool onlySelected) {
    const float safeDist = std::max(10.0f, distance);
    for (auto& u : units_) {
        if (!ShouldReceiveOrder(u, onlySelected)) continue;
        const float backX = u.facingRight ? -safeDist : safeDist;
        u.targetPosition = { std::max(24.0f, u.position.x + backX), u.position.y };
        u.hasMoveOrder = true;
        u.order = RangedTacticalOrder::RETREAT_STEP;
    }
}

void RangedUnitSystem::OrderAttackNearestEnemy(const std::vector<Enemy>& enemies, bool onlySelected) {
    for (auto& u : units_) {
        if (!ShouldReceiveOrder(u, onlySelected)) continue;
        const Enemy* best = nullptr;
        float bestDist = 999999.0f;
        for (const auto& e : enemies) {
            if (!e.active || e.health <= 0.0f) continue;
            const float d = Vector2Distance(u.position, e.position);
            if (d < bestDist) { bestDist = d; best = &e; }
        }
        if (best != nullptr) {
            const Vector2 toEnemy = Vector2Subtract(best->position, u.position);
            const float dist = Vector2Length(toEnemy);
            if (dist > u.range * 0.85f && dist > 1.0f) {
                const Vector2 dir = SafeNormalize(toEnemy);
                u.targetPosition = Vector2Subtract(best->position, Vector2Scale(dir, u.range * 0.8f));
                u.hasMoveOrder = true;
            }
            u.facingRight = (best->position.x >= u.position.x);
            u.order = RangedTacticalOrder::ATTACK_ENEMY;
        }
    }
}

void RangedUnitSystem::OrderTacticalRetreat(Vector2 fallbackPos, float boostDuration) {
    const Vector2 destination = hasRallyPoint_ ? rallyPoint_ : fallbackPos;
    const float safeBoost = std::max(0.5f, boostDuration);
    for (size_t i = 0; i < units_.size(); ++i) {
        const float angle = static_cast<float>(i) * 1.1f;
        units_[i].targetPosition = { destination.x + std::cos(angle) * 20.0f, destination.y + std::sin(angle) * 20.0f };
        units_[i].hasMoveOrder = true;
        units_[i].order = RangedTacticalOrder::TACTICAL_RETREAT;
        units_[i].orderBoostTimer = safeBoost;
        units_[i].attackTimer = std::max(units_[i].attackTimer, 0.25f);
    }
}

const RangedUnitInstance* RangedUnitSystem::FindUnitAtPosition(Vector2 pos, float radius) const {
    for (const auto& u : units_) {
        if (Vector2Distance(u.position, pos) <= radius) return &u;
    }
    return nullptr;
}

void RangedUnitSystem::Update(float dt, float speedMultiplier, std::vector<Enemy>& enemies) {
    const float safeDt = std::clamp(dt, 0.0f, 0.05f);
    if (safeDt <= 0.0f) return;
    const float mult = speedMultiplier > 0.0f ? speedMultiplier : 1.0f;
    for (auto& u : units_) {
        if (u.active == 0 || u.health <= 0) continue;
        float tacticalMult = 1.0f;
        if (u.orderBoostTimer > 0.0f) {
            u.orderBoostTimer = std::max(0.0f, u.orderBoostTimer - safeDt);
            tacticalMult = 1.35f;
        }
        if (u.hasMoveOrder) {
            const Vector2 toTarget = Vector2Subtract(u.targetPosition, u.position);
            const float dist = Vector2Length(toTarget);
            const float step = u.moveSpeed * mult * tacticalMult * safeDt;
            if (dist <= step || dist < 2.0f) {
                u.position = u.targetPosition;
                u.hasMoveOrder = false;
                u.order = RangedTacticalOrder::NONE;
            } else {
                const Vector2 dir = SafeNormalize(toTarget);
                u.position = Vector2Add(u.position, Vector2Scale(dir, step));
                u.facingRight = (dir.x >= 0.0f);
            }
        }
        if (u.attackTimer > 0.0f) {
            u.attackTimer = std::max(0.0f, u.attackTimer - safeDt);
        }
        const bool inFullRetreat = (u.order == RangedTacticalOrder::TACTICAL_RETREAT && u.hasMoveOrder);
        if (!inFullRetreat) {
            Enemy* closestEnemy = nullptr;
            float closestDist = u.range;
            for (auto& e : enemies) {
                if (!e.active || e.health <= 0.0f) continue;
                const float d = Vector2Distance(u.position, e.position);
                if (d <= closestDist) {
                    closestDist = d;
                    closestEnemy = &e;
                }
            }
            if (closestEnemy != nullptr) {
                u.facingRight = (closestEnemy->position.x >= u.position.x);
                if (u.attackTimer <= 0.0f) {
                    u.attackTimer = u.attackInterval > 0.05f ? u.attackInterval : 1.0f;
                    const FactionShotProfile profile = GetFactionProfile(u.faction);
                    const Vector2 dir = SafeNormalize(Vector2Subtract(closestEnemy->position, u.position));
                    RangedProjectile arrow;
                    arrow.sourceFaction = u.faction;
                    arrow.sourceType = u.type;
                    arrow.position = u.position;
                    arrow.velocity = Vector2Scale(dir, profile.speed);
                    arrow.damage = u.damage * profile.damageMult;
                    arrow.splashRadius = profile.splashRadius;
                    arrow.lifetime = profile.lifetime;
                    arrow.active = true;
                    projectiles_.push_back(arrow);
                }
            }
        }
    }
    for (auto& p : projectiles_) {
        if (!p.active) continue;
        p.position = Vector2Add(p.position, Vector2Scale(p.velocity, safeDt));
        p.lifetime -= safeDt;
        if (p.lifetime <= 0.0f) {
            p.active = false;
            continue;
        }
        for (auto& e : enemies) {
            if (!e.active || e.health <= 0.0f) continue;
            const float hitR = (e.radius > 4.0f ? e.radius : 14.0f) + 8.0f;
            if (Vector2Distance(p.position, e.position) <= hitR) {
                if (p.splashRadius > 0.0f) {
                    const float r2 = p.splashRadius * p.splashRadius;
                    for (auto& splashTarget : enemies) {
                        if (!splashTarget.active || splashTarget.health <= 0.0f) continue;
                        const float dx = splashTarget.position.x - p.position.x;
                        const float dy = splashTarget.position.y - p.position.y;
                        if (dx * dx + dy * dy <= r2) {
                            splashTarget.health -= p.damage;
                        }
                    }
                } else {
                    e.health -= p.damage;
                }
                p.active = false;
                break;
            }
        }
    }
    projectiles_.erase(
        std::remove_if(projectiles_.begin(), projectiles_.end(), [](const RangedProjectile& p) { return !p.active; }),
        projectiles_.end()
    );
}
void RangedUnitSystem::DrawProjectiles() const {
    for (const auto& p : projectiles_) {
        if (!p.active) continue;
        const FactionShotProfile profile = GetFactionProfile(p.sourceFaction);
        const Vector2 tail{ p.position.x - p.velocity.x * 0.03f, p.position.y - p.velocity.y * 0.03f };
        DrawLineEx(tail, p.position, profile.thickness, profile.color);
        if (p.splashRadius > 0.0f) {
            DrawCircleV(p.position, 4.5f, profile.color);
        }
    }
}