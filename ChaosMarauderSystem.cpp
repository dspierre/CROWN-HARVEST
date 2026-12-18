//
// Created by pmboulnois on 04/12/2026.
//
//
// Created for Chaos Marauder variants
//
#include "ChaosMarauderSystem.h"

#include <algorithm>
#include <cmath>

// Remplace cette structure minimale par ton vrai struct Enemy si tu ne l'as pas déjà inclus ailleurs
struct Enemy {
    Vector2 position = { 0.0f, 0.0f };
    int health = 100;
    int armor = 0;
    bool active = true;
};

namespace {
float DistanceSq(Vector2 a, Vector2 b) {
    const float dx = b.x - a.x;
    const float dy = b.y - a.y;
    return dx * dx + dy * dy;
}

Vector2 NormalizeOrZero(Vector2 v) {
    const float lenSq = v.x * v.x + v.y * v.y;
    if (lenSq <= 1e-6f) {
        return { 0.0f, 0.0f };
    }
    const float invLen = 1.0f / std::sqrt(lenSq);
    return { v.x * invLen, v.y * invLen };
}
} // namespace

void ChaosMarauderSystem::SpawnUnit(Vector2 spawnPos, ChaosMarauderType type) {
    const ChaosMarauderInfo& info = ChaosMarauderDatabase::GetInfo(type);

    ChaosMarauderInstance unit;
    unit.id = nextUnitId_++;
    unit.type = type;
    unit.name = info.name;
    unit.position = spawnPos;

    if (hasDefaultRallyPoint_) {
        unit.rallyPoint = defaultRallyPoint_;
        unit.hasRallyPoint = true;
        unit.targetPosition = defaultRallyPoint_;
        unit.hasMoveOrder = true;
        unit.order = ChaosMarauderTacticalOrder::ADVANCE;
    }

    unit.maxHealth = info.stats.maxHealth;
    unit.health = info.stats.maxHealth;
    unit.damage = info.stats.damage;
    unit.armor = info.stats.armor;
    unit.armorPenetration = info.stats.armorPenetration;
    unit.moveSpeed = info.stats.moveSpeed * 100.0f;
    unit.attackCooldown = info.stats.attackCooldown;
    unit.attackInterval = info.stats.attackCooldown;
    unit.lowHpDamageBonus = info.stats.lowHpDamageBonus;
    unit.lootGoldBonus = info.stats.lootGoldBonus;

    if (type == ChaosMarauderType::BLOOD_REAVER_RAIDER) {
        unit.attackRange = 32.0f;
    } else if (type == ChaosMarauderType::BLOOD_BERSERKER) {
        unit.attackRange = 30.0f;
    } else {
        unit.attackRange = 26.0f;
    }

    unit.active = true;
    units_.push_back(unit);
}

void ChaosMarauderSystem::SpawnSquad(Vector2 spawnPos, ChaosMarauderType type, int count, float spacing) {
    if (count <= 0) {
        return;
    }

    const int cols = std::max(1, static_cast<int>(std::ceil(std::sqrt(static_cast<float>(count)))));
    for (int i = 0; i < count; ++i) {
        const int row = i / cols;
        const int col = i % cols;
        const Vector2 offset{
            (static_cast<float>(col) - (cols - 1) * 0.5f) * spacing,
            (static_cast<float>(row)) * spacing
        };
        SpawnUnit({ spawnPos.x + offset.x, spawnPos.y + offset.y }, type);
    }
}

void ChaosMarauderSystem::SetRallyPoint(Vector2 point) {
    defaultRallyPoint_ = point;
    hasDefaultRallyPoint_ = true;

    for (auto& unit : units_) {
        if (!unit.active) {
            continue;
        }
        unit.rallyPoint = point;
        unit.hasRallyPoint = true;
        unit.targetPosition = point;
        unit.hasMoveOrder = true;
        unit.order = ChaosMarauderTacticalOrder::ADVANCE;
    }
}

void ChaosMarauderSystem::ClearRallyPoint() {
    hasDefaultRallyPoint_ = false;
    for (auto& unit : units_) {
        unit.hasRallyPoint = false;
    }
}

bool ChaosMarauderSystem::SelectUnitAt(Vector2 worldPos, float pickRadius) {
    const float radiusSq = pickRadius * pickRadius;
    for (auto& unit : units_) {
        if (!unit.active) {
            continue;
        }
        if (DistanceSq(unit.position, worldPos) <= radiusSq) {
            unit.selected = !unit.selected;
            return true;
        }
    }
    return false;
}

void ChaosMarauderSystem::SelectAll() {
    for (auto& unit : units_) {
        if (unit.active) {
            unit.selected = true;
        }
    }
}

void ChaosMarauderSystem::ClearSelection() {
    for (auto& unit : units_) {
        unit.selected = false;
    }
}

bool ChaosMarauderSystem::HasSelectedUnit() const {
    for (const auto& unit : units_) {
        if (unit.active && unit.selected) {
            return true;
        }
    }
    return false;
}

bool ChaosMarauderSystem::OrderSelectedUnitsToMove(Vector2 targetPos) {
    bool orderedAny = false;
    for (auto& unit : units_) {
        if (!unit.active || !unit.selected) {
            continue;
        }
        unit.targetPosition = targetPos;
        unit.hasMoveOrder = true;
        unit.order = ChaosMarauderTacticalOrder::ADVANCE;
        orderedAny = true;
    }
    return orderedAny;
}

void ChaosMarauderSystem::OrderAdvance(Vector2 targetPos, bool onlySelected) {
    for (auto& unit : units_) {
        if (!unit.active || !ShouldReceiveOrder(unit, onlySelected)) {
            continue;
        }
        unit.targetPosition = targetPos;
        unit.hasMoveOrder = true;
        unit.order = ChaosMarauderTacticalOrder::ADVANCE;
    }
}

void ChaosMarauderSystem::OrderRaidFlank(Vector2 targetPos, bool onlySelected) {
    for (auto& unit : units_) {
        if (!unit.active || !ShouldReceiveOrder(unit, onlySelected)) {
            continue;
        }
        unit.targetPosition = targetPos;
        unit.hasMoveOrder = true;
        unit.order = ChaosMarauderTacticalOrder::RAID_FLANK;
        unit.orderBoostTimer = 2.0f;
    }
}

void ChaosMarauderSystem::OrderAttackNearestEnemy(const std::vector<Enemy>& enemies, bool onlySelected) {
    for (auto& unit : units_) {
        if (!unit.active || !ShouldReceiveOrder(unit, onlySelected)) {
            continue;
        }
        const int idx = FindClosestEnemy(unit, enemies, 650.0f);
        unit.targetEnemyIndex = idx;
        unit.order = ChaosMarauderTacticalOrder::ATTACK_ENEMY;
        if (idx >= 0 && idx < static_cast<int>(enemies.size()) && enemies[idx].active) {
            unit.targetPosition = enemies[idx].position;
            unit.hasMoveOrder = true;
        }
    }
}

void ChaosMarauderSystem::OrderTacticalRetreat(Vector2 fallbackPos, float boostDuration) {
    for (auto& unit : units_) {
        if (!unit.active) {
            continue;
        }
        unit.targetPosition = fallbackPos;
        unit.hasMoveOrder = true;
        unit.order = ChaosMarauderTacticalOrder::TACTICAL_RETREAT;
        unit.orderBoostTimer = boostDuration;
    }
}

void ChaosMarauderSystem::Update(float dt, float speedMultiplier, std::vector<Enemy>& enemies) {
    const float effectiveDt = dt * speedMultiplier;
    if (effectiveDt <= 0.0f) {
        return;
    }

    for (auto& unit : units_) {
        if (!unit.active || unit.health <= 0) {
            unit.active = false;
            continue;
        }

        if (unit.cooldownTimer > 0.0f) {
            unit.cooldownTimer = std::max(0.0f, unit.cooldownTimer - effectiveDt);
        }
        if (unit.orderBoostTimer > 0.0f) {
            unit.orderBoostTimer = std::max(0.0f, unit.orderBoostTimer - effectiveDt);
        }

        const int closestIdx = FindClosestEnemy(unit, enemies, 260.0f);
        if (closestIdx >= 0) {
            Enemy& target = enemies[closestIdx];
            const float rangeSq = unit.attackRange * unit.attackRange;
            if (DistanceSq(unit.position, target.position) <= rangeSq) {
                unit.facingRight = (target.position.x >= unit.position.x);
                if (unit.cooldownTimer <= 0.0f) {
                    AttackEnemy(unit, target);
                    unit.cooldownTimer = GetEffectiveAttackCooldown(unit);
                }
                continue;
            }

            if (unit.order == ChaosMarauderTacticalOrder::ATTACK_ENEMY ||
                unit.order == ChaosMarauderTacticalOrder::RAID_FLANK) {
                unit.targetPosition = target.position;
                unit.hasMoveOrder = true;
            }
        }

        if (unit.hasMoveOrder) {
            const float dx = unit.targetPosition.x - unit.position.x;
            const float dy = unit.targetPosition.y - unit.position.y;
            const float distSq = dx * dx + dy * dy;
            const float arrivalThreshold = 6.0f;

            if (distSq > arrivalThreshold * arrivalThreshold) {
                const Vector2 dir = NormalizeOrZero({ dx, dy });
                float speed = unit.moveSpeed;
                if (unit.type == ChaosMarauderType::BLOOD_REAVER_RAIDER &&
                    unit.order == ChaosMarauderTacticalOrder::RAID_FLANK) {
                    speed *= 1.20f;
                }
                if (unit.orderBoostTimer > 0.0f) {
                    speed *= 1.25f;
                }

                unit.position.x += dir.x * speed * effectiveDt;
                unit.position.y += dir.y * speed * effectiveDt;
                if (std::fabs(dir.x) > 0.01f) {
                    unit.facingRight = (dir.x > 0.0f);
                }
            } else {
                unit.hasMoveOrder = false;
                if (unit.order != ChaosMarauderTacticalOrder::TACTICAL_RETREAT) {
                    unit.order = ChaosMarauderTacticalOrder::NONE;
                }
            }
        }
    }

    units_.erase(
        std::remove_if(units_.begin(), units_.end(), [](const ChaosMarauderInstance& u) {
            return !u.active;
        }),
        units_.end()
    );
}

void ChaosMarauderSystem::Clear() {
    units_.clear();
    nextUnitId_ = 1;
    pendingLootGold_ = 0;
}

int ChaosMarauderSystem::GetActiveUnitCount() const {
    int count = 0;
    for (const auto& unit : units_) {
        if (unit.active && unit.health > 0) {
            ++count;
        }
    }
    return count;
}

int ChaosMarauderSystem::ConsumeCollectedLootGold() {
    const int gold = pendingLootGold_;
    pendingLootGold_ = 0;
    return gold;
}

const ChaosMarauderInstance* ChaosMarauderSystem::FindUnitAtPosition(Vector2 pos, float extraRadius) const {
    for (const auto& unit : units_) {
        if (!unit.active) {
            continue;
        }
        const float r = 16.0f + extraRadius;
        if (DistanceSq(unit.position, pos) <= r * r) {
            return &unit;
        }
    }
    return nullptr;
}

bool ChaosMarauderSystem::ShouldReceiveOrder(const ChaosMarauderInstance& unit, bool onlySelected) {
    return !onlySelected || unit.selected;
}

float ChaosMarauderSystem::GetEffectiveDamage(const ChaosMarauderInstance& unit) {
    float dmg = static_cast<float>(unit.damage);
    if (unit.maxHealth > 0 && unit.health < unit.maxHealth) {
        const float missingRatio = 1.0f - (static_cast<float>(unit.health) / static_cast<float>(unit.maxHealth));
        const float furyScale = (unit.type == ChaosMarauderType::BLOOD_BERSERKER) ? (missingRatio * 2.0f) : missingRatio;
        dmg *= (1.0f + unit.lowHpDamageBonus * std::clamp(furyScale, 0.0f, 1.0f));
    }
    return dmg;
}

float ChaosMarauderSystem::GetEffectiveAttackCooldown(const ChaosMarauderInstance& unit) {
    float cd = unit.attackCooldown;
    if (unit.type == ChaosMarauderType::BLOOD_BERSERKER && unit.maxHealth > 0 && unit.health < unit.maxHealth) {
        const float missingRatio = 1.0f - (static_cast<float>(unit.health) / static_cast<float>(unit.maxHealth));
        cd *= std::max(0.55f, 1.0f - 0.35f * missingRatio);
    }
    return std::max(0.25f, cd);
}
int ChaosMarauderSystem::FindClosestEnemy(const ChaosMarauderInstance& unit, const std::vector<Enemy>& enemies, float maxSearchRadius) const {
    int bestIndex = -1;
    float bestDistSq = maxSearchRadius * maxSearchRadius;
    for (int i = 0; i < static_cast<int>(enemies.size()); ++i) {
        if (!enemies[i].active || enemies[i].health <= 0) {
            continue;
        }
        const float dSq = DistanceSq(unit.position, enemies[i].position);
        if (dSq < bestDistSq) {
            bestDistSq = dSq;
            bestIndex = i;
        }
    }
    return bestIndex;
}
void ChaosMarauderSystem::AttackEnemy(ChaosMarauderInstance& unit, Enemy& enemy) {
    const float rawDamage = GetEffectiveDamage(unit);
    const float effectiveArmor = static_cast<float>(enemy.armor) * (1.0f - std::clamp(unit.armorPenetration, 0.0f, 1.0f));
    const int finalDamage = std::max(1, static_cast<int>(std::round(rawDamage - effectiveArmor)));
    enemy.health -= finalDamage;
    if (enemy.health <= 0) {
        enemy.health = 0;
        enemy.active = false;
        pendingLootGold_ += unit.lootGoldBonus;
    }
}