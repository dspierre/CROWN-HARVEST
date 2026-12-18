#include "CavalryUnitSystemElfe.h"
#include <algorithm>
#include <cmath>
#include <limits>

namespace {
bool IsMountedArcher(CavalryTypeElfe type) {
    return type == CavalryTypeElfe::ARCHER_MONTE_AVELORN;
}

float GetEffectiveAttackRange(const ElvenCavalryUnitInstance& unit) {
    if (IsMountedArcher(unit.type)) {
        return std::max(220.0f, unit.attackRange);
    }
    return std::max(46.0f, unit.attackRange);
}

float GetEffectiveAttackInterval(const ElvenCavalryUnitInstance& unit) {
    float raw = unit.attackInterval > 0.0f ? unit.attackInterval : unit.attackCooldown;
    if (IsMountedArcher(unit.type)) {
        return raw > 0.0f ? std::min(raw, 1.05f) : 0.95f;
    }
    return raw > 0.0f ? raw : 1.25f;
}

Vector2 GetFormationOffset(size_t index, size_t total) {
    if (total <= 1) {
        return { 0.0f, 0.0f };
    }
    constexpr int cols = 3;
    int col = static_cast<int>(index) % cols;
    int row = static_cast<int>(index) / cols;
    constexpr float spacingX = 26.0f;
    constexpr float spacingY = 24.0f;
    float offsetX = (static_cast<float>(col) - 1.0f) * spacingX;
    float offsetY = static_cast<float>(row) * spacingY;
    return { offsetX, offsetY };
}
} // namespace

Vector2 ElvenCavalryUnitSystem::MoveToward(Vector2 current, Vector2 target, float maxStep, bool& moved) {
    float dx = target.x - current.x;
    float dy = target.y - current.y;
    float distSq = dx * dx + dy * dy;

    if (distSq <= 0.0001f || maxStep <= 0.0f) {
        moved = false;
        return current;
    }

    float dist = std::sqrt(distSq);
    if (dist <= maxStep) {
        moved = true;
        return target;
    }

    float invDist = 1.0f / dist;
    moved = true;
    return {
        current.x + dx * invDist * maxStep,
        current.y + dy * invDist * maxStep
    };
}

void ElvenCavalryUnitSystem::SpawnUnit(Vector2 spawnPos, CavalryTypeElfe type) {
    CavalryUnitInfo info = CavalryRendererElfe::BuildUnitInfo(type);
    ElvenCavalryUnitInstance unit{};
    unit.id = nextUnitId_++;
    unit.type = type;
    unit.name = info.name;
    unit.position = spawnPos;
    unit.targetPosition = spawnPos;
    unit.hasMoveOrder = false;
    unit.selected = false;
    unit.order = ElvenTacticalOrder::NONE;
    unit.maxHealth = info.maxHealth > 0 ? info.maxHealth : (IsMountedArcher(type) ? 105 : 95);
    unit.health = unit.maxHealth;
    unit.damage = info.damage > 0 ? info.damage : (IsMountedArcher(type) ? 21 : 16);
    unit.chargeBonus = info.chargeBonus > 0.0f ? info.chargeBonus : 1.2f;
    unit.hasChargedTarget = false;
    unit.armorPenetration = IsMountedArcher(type)
        ? std::max(0.35f, info.armorPenetration)
        : info.armorPenetration;
    unit.attackRange = IsMountedArcher(type)
        ? std::max(220.0f, info.attackRange)
        : std::max(46.0f, info.attackRange);
    unit.attackCooldown = info.attackCooldown > 0.0f ? info.attackCooldown : (IsMountedArcher(type) ? 0.95f : 1.25f);
    unit.cooldownTimer = 0.0f;
    unit.moveSpeed = info.moveSpeed > 0.0f ? std::max(115.0f, info.moveSpeed) : 125.0f;
    unit.attackInterval = unit.attackCooldown;
    unit.attackTimer = 0.0f;
    unit.orderBoostTimer = 0.0f;
    unit.lastShotTarget = spawnPos;
    unit.shotVisualTimer = 0.0f;
    unit.active = true;
    unit.facingRight = true;

    if (hasDefaultRallyPoint_) {
        unit.rallyPoint = defaultRallyPoint_;
        unit.hasRallyPoint = true;
        unit.targetPosition = defaultRallyPoint_;
        unit.hasMoveOrder = true;
    }

    units_.push_back(unit);
}

void ElvenCavalryUnitSystem::SpawnStagCavalryBatch(Vector2 enclosurePos, int count, float spacing) {
    int actualCount = std::max(1, count);
    auto countFloat = static_cast<float>(actualCount);
    for (int i = 0; i < actualCount; ++i) {
        auto iFloat = static_cast<float>(i);
        float offset = (iFloat - (countFloat - 1.0f) * 0.5f) * spacing;
        Vector2 pos = { enclosurePos.x + offset, enclosurePos.y + spacing };
        SpawnUnit(pos, CavalryTypeElfe::CAVALIER_GRAND_CERF);
    }
}

void ElvenCavalryUnitSystem::OnStagEnclosureConstructed(Vector2 enclosurePos, int initialStagCavalryCount) {
    stagEnclosureBuilt_ = true;
    SpawnStagCavalryBatch(enclosurePos, initialStagCavalryCount, 28.0f);
}

void ElvenCavalryUnitSystem::SetRallyPoint(Vector2 point) {
    defaultRallyPoint_ = point;
    hasDefaultRallyPoint_ = true;
    for (auto& unit : units_) {
        if (unit.active && unit.health > 0) {
            unit.rallyPoint = point;
            unit.hasRallyPoint = true;
        }
    }
}

void ElvenCavalryUnitSystem::ClearRallyPoint() {
    hasDefaultRallyPoint_ = false;
    for (auto& unit : units_) {
        unit.hasRallyPoint = false;
    }
}

bool ElvenCavalryUnitSystem::SelectUnitAt(Vector2 worldPos, float pickRadius) {
    for (auto it = units_.rbegin(); it != units_.rend(); ++it) {
        if (!it->active || it->health <= 0) {
            continue;
        }
        float radius = std::max(pickRadius, CavalryRendererElfe::GetUnitRadius(it->type) + 8.0f);
        float dx = worldPos.x - it->position.x;
        float dy = worldPos.y - it->position.y;
        if (dx * dx + dy * dy <= radius * radius) {
            ClearSelection();
            it->selected = true;
            return true;
        }
    }
    return false;
}

void ElvenCavalryUnitSystem::SelectAll() {
    for (auto& unit : units_) {
        if (unit.active && unit.health > 0) {
            unit.selected = true;
        }
    }
}

void ElvenCavalryUnitSystem::ClearSelection() {
    for (auto& unit : units_) {
        unit.selected = false;
    }
}

bool ElvenCavalryUnitSystem::HasSelectedUnit() const {
    return std::any_of(units_.begin(), units_.end(), [](const ElvenCavalryUnitInstance& u) {
        return u.active && u.health > 0 && u.selected;
    });
}

bool ElvenCavalryUnitSystem::OrderSelectedUnitsToMove(Vector2 targetPos) {
    size_t total = units_.size();
    size_t idx = 0;
    bool orderedAny = false;
    for (auto& unit : units_) {
        if (unit.active && unit.health > 0 && unit.selected) {
            Vector2 offset = GetFormationOffset(idx++, total);
            unit.targetPosition = { targetPos.x + offset.x, targetPos.y + offset.y };
            unit.hasMoveOrder = true;
            unit.order = ElvenTacticalOrder::ADVANCE;
            unit.targetEnemyIndex = -1;
            orderedAny = true;
        }
    }
    return orderedAny;
}

void ElvenCavalryUnitSystem::OrderAdvance(Vector2 targetPos, bool onlySelected) {
    bool applyToAll = !onlySelected || !HasSelectedUnit();
    size_t total = units_.size();
    size_t idx = 0;

    for (auto& unit : units_) {
        if (!unit.active || unit.health <= 0 || (!applyToAll && !unit.selected)) {
            continue;
        }
        Vector2 offset = GetFormationOffset(idx++, total);
        unit.targetPosition = { targetPos.x + offset.x, targetPos.y + offset.y };
        unit.hasMoveOrder = true;
        unit.order = ElvenTacticalOrder::ADVANCE;
        unit.targetEnemyIndex = -1;
    }
}

void ElvenCavalryUnitSystem::OrderRetreatStep(float distance, bool onlySelected) {
    bool applyToAll = !onlySelected || !HasSelectedUnit();
    for (auto& unit : units_) {
        if (!unit.active || unit.health <= 0 || (!applyToAll && !unit.selected)) {
            continue;
        }
        float dirX = unit.facingRight ? -1.0f : 1.0f;
        unit.targetPosition = { unit.position.x + dirX * distance, unit.position.y };
        unit.hasMoveOrder = true;
        unit.order = ElvenTacticalOrder::RETREAT_STEP;
        unit.targetEnemyIndex = -1;
    }
}

void ElvenCavalryUnitSystem::OrderAttackNearestEnemy(const std::vector<Enemy>& enemies, bool onlySelected) {
    bool applyToAll = !onlySelected || !HasSelectedUnit();
    std::vector<int> targetLoad(enemies.size(), 0);

    for (auto& unit : units_) {
        if (!unit.active || unit.health <= 0 || (!applyToAll && !unit.selected)) {
            continue;
        }
        unit.order = ElvenTacticalOrder::ATTACK_ENEMY;
        unit.hasMoveOrder = false;

        int bestIdx = -1;
        float bestScore = std::numeric_limits<float>::max();

        for (int i = 0; i < static_cast<int>(enemies.size()); ++i) {
            const auto& enemy = enemies[static_cast<size_t>(i)];
            if (!enemy.active || enemy.health <= 0) {
                continue;
            }
            float dx = enemy.position.x - unit.position.x;
            float dy = enemy.position.y - unit.position.y;
            float dist = std::sqrt(dx * dx + dy * dy);
            float crowdPenalty = static_cast<float>(targetLoad[static_cast<size_t>(i)]) * 35.0f;
            float score = dist + crowdPenalty;

            if (score < bestScore) {
                bestScore = score;
                bestIdx = i;
            }
        }

        unit.targetEnemyIndex = bestIdx;
        if (bestIdx >= 0) {
            targetLoad[static_cast<size_t>(bestIdx)] += 1;
        }
    }
}

void ElvenCavalryUnitSystem::OrderTacticalRetreat(Vector2 fallbackPos, float boostDuration) {
    size_t total = units_.size();
    size_t idx = 0;
    for (auto& unit : units_) {
        if (!unit.active || unit.health <= 0) {
            continue;
        }
        Vector2 offset = GetFormationOffset(idx++, total);
        unit.targetPosition = { fallbackPos.x + offset.x, fallbackPos.y + offset.y };
        unit.hasMoveOrder = true;
        unit.orderBoostTimer = boostDuration;
        unit.order = ElvenTacticalOrder::TACTICAL_RETREAT;
        unit.targetEnemyIndex = -1;
    }
}

void ElvenCavalryUnitSystem::ApplyEnemyDamageToElves(
    const std::vector<Enemy>& enemies,
    float enemyAttackRange,
    int enemyDamage,
    float enemyAttackInterval
) {
    (void)enemyAttackInterval;

    if (enemyDamage <= 0 || enemies.empty() || units_.empty()) {
        return;
    }

    float rangeSq = enemyAttackRange * enemyAttackRange;

    for (const auto& enemy : enemies) {
        if (!enemy.active || enemy.health <= 0) {
            continue;
        }

        ElvenCavalryUnitInstance* closestElf = nullptr;
        float bestDistSq = rangeSq;

        for (auto& unit : units_) {
            if (!unit.active || unit.health <= 0) {
                continue;
            }
            float dx = unit.position.x - enemy.position.x;
            float dy = unit.position.y - enemy.position.y;
            float dSq = dx * dx + dy * dy;
            if (dSq <= bestDistSq) {
                bestDistSq = dSq;
                closestElf = &unit;
            }
        }

        if (closestElf != nullptr) {
            closestElf->health -= enemyDamage;
            if (closestElf->health <= 0) {
                closestElf->health = 0;
                closestElf->active = false;
                closestElf->selected = false;
            }
        }
    }
}

void ElvenCavalryUnitSystem::Update(float dt, float speedMultiplier, std::vector<Enemy>& enemies) {
    float effectiveDt = dt * std::max(0.0f, speedMultiplier);
    if (effectiveDt <= 0.0f) {
        return;
    }

    enemyDamageTimer_ = std::max(0.0f, enemyDamageTimer_ - effectiveDt);
    if (enemyDamageTimer_ <= 0.0f) {
        ApplyEnemyDamageToElves(enemies, 34.0f, 12, 1.4f);
        enemyDamageTimer_ = 1.4f;
    }

    bool hasActiveEnemies = std::any_of(enemies.begin(), enemies.end(), [](const Enemy& e) {
        return e.active && e.health > 0;
    });

    for (auto& unit : units_) {
        if (!unit.active || unit.health <= 0) {
            unit.active = false;
            continue;
        }

        if (unit.cooldownTimer > 0.0f) {
            unit.cooldownTimer = std::max(0.0f, unit.cooldownTimer - effectiveDt);
        }
        if (unit.attackTimer > 0.0f) {
            unit.attackTimer = std::max(0.0f, unit.attackTimer - effectiveDt);
        }
        if (unit.orderBoostTimer > 0.0f) {
            unit.orderBoostTimer = std::max(0.0f, unit.orderBoostTimer - effectiveDt);
        }
        if (unit.shotVisualTimer > 0.0f) {
            unit.shotVisualTimer = std::max(0.0f, unit.shotVisualTimer - effectiveDt);
        }

        float baseSpeed = unit.moveSpeed > 0.0f ? unit.moveSpeed : 125.0f;
        float speed = baseSpeed * (unit.orderBoostTimer > 0.0f ? 1.35f : 1.0f);
        float effectiveRange = GetEffectiveAttackRange(unit);
        float rangeSq = effectiveRange * effectiveRange;

        bool mountedArcher = IsMountedArcher(unit.type);
        bool shouldEngageEnemy = (unit.order == ElvenTacticalOrder::ATTACK_ENEMY)
            || (mountedArcher && unit.order != ElvenTacticalOrder::TACTICAL_RETREAT)
            || (hasActiveEnemies && unit.order != ElvenTacticalOrder::TACTICAL_RETREAT);

        if (shouldEngageEnemy) {
            int nearestEnemyIdx = -1;
            float bestDistSq = std::numeric_limits<float>::max();

            for (int i = 0; i < static_cast<int>(enemies.size()); ++i) {
                const auto& enemy = enemies[static_cast<size_t>(i)];
                if (!enemy.active || enemy.health <= 0) {
                    continue;
                }
                float dx = enemy.position.x - unit.position.x;
                float dy = enemy.position.y - unit.position.y;
                float dSq = dx * dx + dy * dy;
                if (dSq < bestDistSq) {
                    bestDistSq = dSq;
                    nearestEnemyIdx = i;
                }
            }

            unit.targetEnemyIndex = nearestEnemyIdx;

            if (nearestEnemyIdx >= 0) {
                auto& targetEnemy = enemies[static_cast<size_t>(nearestEnemyIdx)];
                float dx = targetEnemy.position.x - unit.position.x;
                float dy = targetEnemy.position.y - unit.position.y;
                float distSq = dx * dx + dy * dy;

                if (dx > 0.01f) {
                    unit.facingRight = true;
                } else if (dx < -0.01f) {
                    unit.facingRight = false;
                }

                if (distSq > rangeSq) {
                    bool moved = false;
                    Vector2 nextPos = MoveToward(unit.position, targetEnemy.position, speed * effectiveDt, moved);

                    const float minSep = CavalryRendererElfe::GetUnitRadius(unit.type) * 1.65f;
                    for (const auto& other : units_) {
                        if (&other == &unit || !other.active || other.health <= 0) {
                            continue;
                        }
                        float sx = nextPos.x - other.position.x;
                        float sy = nextPos.y - other.position.y;
                        float sDistSq = sx * sx + sy * sy;
                        if (sDistSq > 0.0001f && sDistSq < minSep * minSep) {
                            float sDist = std::sqrt(sDistSq);
                            float push = (minSep - sDist) * 0.22f;
                            nextPos.x += (sx / sDist) * push;
                            nextPos.y += (sy / sDist) * push;
                        }
                    }

                    float oldDistSq = dx * dx + dy * dy;
                    float newDx = targetEnemy.position.x - nextPos.x;
                    float newDy = targetEnemy.position.y - nextPos.y;
                    float newDistSq = newDx * newDx + newDy * newDy;
                    if (newDistSq >= oldDistSq && oldDistSq > 0.0001f) {
                        bool fallbackMoved = false;
                        nextPos = MoveToward(unit.position, targetEnemy.position, speed * effectiveDt * 0.65f, fallbackMoved);
                    }

                    if (nextPos.x > unit.position.x + 0.01f) {
                        unit.facingRight = true;
                    } else if (nextPos.x < unit.position.x - 0.01f) {
                        unit.facingRight = false;
                    }
                    unit.position = nextPos;

                    float postDx = targetEnemy.position.x - unit.position.x;
                    float postDy = targetEnemy.position.y - unit.position.y;
                    distSq = postDx * postDx + postDy * postDy;
                }

                if (distSq <= rangeSq && unit.attackTimer <= 0.0f) {
                    float baseDmg = static_cast<float>(unit.damage > 0 ? unit.damage : (mountedArcher ? 21 : 16));
                    float chargeMult = mountedArcher
                        ? 1.0f
                        : (unit.hasChargedTarget ? 1.0f : std::max(1.0f, unit.chargeBonus));
                    float penBonus = 1.0f + std::clamp(unit.armorPenetration, 0.0f, 1.0f) * 0.35f;
                    int dealtDamage = std::max(
                        1,
                        static_cast<int>(std::round(baseDmg * chargeMult * penBonus))
                    );

                    targetEnemy.health -= dealtDamage;
                    if (targetEnemy.health <= 0) {
                        targetEnemy.health = 0;
                        targetEnemy.active = false;
                        unit.hasChargedTarget = false;
                    } else {
                        unit.hasChargedTarget = true;
                    }

                    if (mountedArcher) {
                        unit.lastShotTarget = targetEnemy.position;
                        unit.shotVisualTimer = kShotVisualDuration;
                    }

                    float interval = GetEffectiveAttackInterval(unit);
                    unit.attackTimer = std::max(0.1f, interval);
                    unit.cooldownTimer = unit.attackTimer;
                }

                if (unit.order == ElvenTacticalOrder::ATTACK_ENEMY || hasActiveEnemies) {
                    continue;
                }
            }
        }

        if (unit.hasMoveOrder) {
            bool moved = false;
            Vector2 nextPos = MoveToward(unit.position, unit.targetPosition, speed * effectiveDt, moved);

            const float minSep = CavalryRendererElfe::GetUnitRadius(unit.type) * 1.65f;
            for (const auto& other : units_) {
                if (&other == &unit || !other.active || other.health <= 0) {
                    continue;
                }
                float sx = nextPos.x - other.position.x;
                float sy = nextPos.y - other.position.y;
                float sDistSq = sx * sx + sy * sy;
                if (sDistSq > 0.0001f && sDistSq < minSep * minSep) {
                    float sDist = std::sqrt(sDistSq);
                    float push = (minSep - sDist) * 0.22f;
                    nextPos.x += (sx / sDist) * push;
                    nextPos.y += (sy / sDist) * push;
                }
            }

            if (nextPos.x > unit.position.x + 0.01f) {
                unit.facingRight = true;
            } else if (nextPos.x < unit.position.x - 0.01f) {
                unit.facingRight = false;
            }

            unit.position = nextPos;

            float fdx = unit.targetPosition.x - unit.position.x;
            float fdy = unit.targetPosition.y - unit.position.y;
            if (!moved || (fdx * fdx + fdy * fdy) <= 4.0f) {
                unit.hasMoveOrder = false;
                if (unit.order == ElvenTacticalOrder::ADVANCE || unit.order == ElvenTacticalOrder::RETREAT_STEP) {
                    unit.order = ElvenTacticalOrder::NONE;
                }
            }
        }
    }
}

void ElvenCavalryUnitSystem::Clear() {
    units_.clear();
    nextUnitId_ = 1;
    hasDefaultRallyPoint_ = false;
    enemyDamageTimer_ = 0.0f;
}

int ElvenCavalryUnitSystem::GetActiveUnitCount() const {
    return static_cast<int>(std::count_if(units_.begin(), units_.end(), [](const ElvenCavalryUnitInstance& u) {
        return u.active && u.health > 0;
    }));
}

const ElvenCavalryUnitInstance* ElvenCavalryUnitSystem::FindUnitAtPosition(Vector2 pos, float extraRadius) const {
    for (auto it = units_.rbegin(); it != units_.rend(); ++it) {
        if (!it->active || it->health <= 0) {
            continue;
        }
        float r = CavalryRendererElfe::GetUnitRadius(it->type) + extraRadius;
        float dx = pos.x - it->position.x;
        float dy = pos.y - it->position.y;
        if (dx * dx + dy * dy <= r * r) {
            return &(*it);
        }
    }
    return nullptr;
}

bool ElvenCavalryUnitSystem::ShouldReceiveOrder(const ElvenCavalryUnitInstance& unit, bool onlySelected) {
    return !onlySelected || unit.selected;
}