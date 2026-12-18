// TowerManager.cpp
#include "TowerManager.h"

#include <algorithm>
#include <cmath>
#include <vector>

#include "EconomyManager.h"
#include "EnemyManager.h"
#include "Environment.h"
#include "LevelManager.h"
#include "TowerBalance.h"
#include "TowerUnifiedRenderer.h"
#include "raymath.h"

namespace {
constexpr float kDefaultTowerRadius = 20.0f;
constexpr float kDefaultTowerRange = 220.0f;
constexpr float kPadSnapRadius = 32.0f;
constexpr float kMinTowerSpacing = 6.0f;
constexpr float kShotVisualDuration = 0.25f;
} // namespace

TowerManager::TowerManager() {
    m_pads.clear();
    m_towers.clear();
    m_nextTowerId = 1;
    m_selectedPadIndex = -1;
}

void TowerManager::ClearTowers() {
    m_towers.clear();
    m_nextTowerId = 1;
    m_selectedPadIndex = -1;
    for (auto& pad : m_pads) {
        pad.tower = TowerType::NONE;
        pad.level = 1;
        pad.buildAnim = 0.0f;
        pad.flashTimer = 0.0f;
        pad.attackTimer = 0.0f;
    }
}

bool TowerManager::CanPlaceTowerAt(Vector2 pos,
                                   TowerType type,
                                   const Environment& env,
                                   const TowerPlacementRule& rule) const {
    if (type == TowerType::NONE) {
        return false;
    }

    const TowerConfig& cfg = TowerCatalog::GetConfig(type);
    const float radius = (cfg.collisionRadius > 0.0f) ? cfg.collisionRadius : kDefaultTowerRadius;

    if (OverlapsExistingTower(pos, radius, kMinTowerSpacing)) {
        return false;
    }

    std::vector<Vector2> existingPositions;
    existingPositions.reserve(m_towers.size());
    for (const auto& tower : m_towers) {
        existingPositions.push_back(tower.position);
    }

    const PlacementResult result = rule.EvaluatePlacement(pos, type, env, existingPositions);
    if (result != PlacementResult::VALID) {
        return false;
    }

    if (rule.AllowsFreePlacement()) {
        return true;
    }

    if (!m_pads.empty()) {
        for (const auto& pad : m_pads) {
            if (pad.tower == TowerType::NONE && Vector2Distance(pos, pad.position) <= kPadSnapRadius) {
                return true;
            }
        }
        return true;
    }

    return true;
}

bool TowerManager::TryPlaceTower(Vector2 pos,
                                 TowerType type,
                                 const Environment& env,
                                 EconomyManager& economy,
                                 const TowerPlacementRule& rule,
                                 const LevelManager* levelManager) {
    (void)economy;
    if (!CanPlaceTowerAt(pos, type, env, rule)) {
        return false;
    }

    const TowerConfig& cfg = TowerCatalog::GetConfig(type);
    const TowerBaseStats baseStats = GetTowerBaseStats(type);

    const float radius = (cfg.collisionRadius > 0.0f) ? cfg.collisionRadius : kDefaultTowerRadius;
    const float range = (baseStats.range > 0.0f) ? baseStats.range : cfg.attackRange;
    const float damage = levelManager
        ? GetEffectiveTowerDamage(type, *levelManager)
        : ((baseStats.damage > 0.0f) ? baseStats.damage : cfg.damage);
    const float fireRate = levelManager
        ? GetEffectiveTowerFireRate(type, *levelManager)
        : ((baseStats.fireRate > 0.0f) ? baseStats.fireRate : cfg.fireRate);
    const int cost = levelManager
        ? GetEffectiveTowerCost(type, *levelManager)
        : ((baseStats.cost > 0) ? baseStats.cost : cfg.buildCost);

    Tower newTower;
    newTower.id = m_nextTowerId++;
    newTower.type = type;
    newTower.position = pos;
    newTower.radius = radius;
    newTower.attackRange = (range > 0.0f) ? std::max(range, kDefaultTowerRange) : kDefaultTowerRange;
    newTower.damage = (damage > 0.0f) ? damage : 20.0f;
    newTower.fireRate = (fireRate > 0.0f) ? fireRate : 1.2f;
    newTower.fireTimer = 0.0f;
    newTower.shotVisualTimer = 0.0f;
    newTower.lastTargetPos = pos;
    newTower.level = 1;
    newTower.totalInvested = (cost > 0) ? cost : GetTowerCost(type);

    m_towers.push_back(newTower);
    return true;
}

void TowerManager::Update(float dt,
                          Vector2 mouse,
                          bool blockClick,
                          TowerType selectedType,
                          int& gold) {
    for (int i = 0; i < static_cast<int>(m_pads.size()); ++i) {
        BuildPad& pad = m_pads[i];

        if (pad.buildAnim < 1.0f) {
            pad.buildAnim = std::min(1.0f, pad.buildAnim + dt * 3.5f);
        }
        if (pad.flashTimer > 0.0f) {
            pad.flashTimer = std::max(0.0f, pad.flashTimer - dt);
        }
        if (pad.attackTimer > 0.0f) {
            pad.attackTimer = std::max(0.0f, pad.attackTimer - dt);
        }

        if (blockClick || !IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            continue;
        }

        if (Vector2Distance(mouse, pad.position) <= kPadSnapRadius) {
            if (pad.tower == TowerType::NONE && selectedType != TowerType::NONE) {
                const int cost = GetTowerCost(selectedType);
                if (gold >= cost) {
                    gold -= cost;
                    pad.tower = selectedType;
                    pad.level = 1;
                    pad.buildAnim = 0.0f;
                    pad.flashTimer = 0.15f;
                    m_selectedPadIndex = i;
                }
            } else if (pad.tower != TowerType::NONE) {
                m_selectedPadIndex = i;
            }
        }
    }
}

void TowerManager::UpdateCombat(float dt, std::vector<Enemy>& enemies) {
    const float safeDt = std::max(0.0f, dt);

    for (auto& tower : m_towers) {
        if (tower.fireTimer > 0.0f) {
            tower.fireTimer = std::max(0.0f, tower.fireTimer - safeDt);
        }
        if (tower.shotVisualTimer > 0.0f) {
            tower.shotVisualTimer = std::max(0.0f, tower.shotVisualTimer - safeDt);
        }

        const float effectiveFireRate = (tower.fireRate > 0.0f) ? tower.fireRate : 1.2f;
        const float effectiveRange = (tower.attackRange > 0.0f) ? tower.attackRange : kDefaultTowerRange;
        const float effectiveDamage = (tower.damage > 0.0f) ? tower.damage : 20.0f;

        Enemy* target = nullptr;
        float bestDist = effectiveRange;

        for (auto& enemy : enemies) {
            if (!enemy.active || enemy.health <= 0.0f) {
                continue;
            }
            const float dist = Vector2Distance(tower.position, enemy.position);
            if (dist <= bestDist) {
                bestDist = dist;
                target = &enemy;
            }
        }

        if (target != nullptr && tower.fireTimer <= 0.0f) {
            target->health = std::max(0.0f, target->health - effectiveDamage);
            target->hp = target->health;
            if (target->health <= 0.0f) {
                target->active = false;
            }
            tower.fireTimer = 1.0f / effectiveFireRate;
            tower.shotVisualTimer = kShotVisualDuration;
            tower.lastTargetPos = target->position;
        }
    }
}

void TowerManager::Draw(Vector2 mouse, float time, TowerType selectedType) const {
    if (selectedType != TowerType::NONE) {
        const float previewRange = GetTowerRange(selectedType);
        DrawCircleLines(static_cast<int>(mouse.x),
                        static_cast<int>(mouse.y),
                        previewRange,
                        Fade(SKYBLUE, 0.45f));
    }

    for (int i = 0; i < static_cast<int>(m_pads.size()); ++i) {
        const BuildPad& pad = m_pads[i];
        const bool hovered = Vector2Distance(mouse, pad.position) <= kPadSnapRadius;

        if (pad.tower == TowerType::NONE) {
            DrawCircleV(pad.position, 22.0f, Fade(LIGHTGRAY, 0.45f));
            DrawCircleLines(static_cast<int>(pad.position.x),
                            static_cast<int>(pad.position.y),
                            22.0f,
                            hovered ? YELLOW : GRAY);
        } else {
            DrawSingleTower(pad, time, hovered || (i == m_selectedPadIndex));
        }
    }
}

void TowerManager::DrawPlacedTowers(float time, int selectedTowerId) const {
    for (const auto& tower : m_towers) {
        const bool isSelected = (tower.id == selectedTowerId);
        const float range = (tower.attackRange > 0.0f) ? tower.attackRange : kDefaultTowerRange;

        DrawCircleLines(static_cast<int>(tower.position.x),
                        static_cast<int>(tower.position.y),
                        range,
                        Fade(SKYBLUE, 0.65f));

        TowerUnifiedRenderer::DrawUnifiedTower(tower.position,
                                               tower.type,
                                               tower.level,
                                               1.0f,
                                               time,
                                               isSelected);

        if (tower.shotVisualTimer > 0.0f) {
            DrawLineEx(tower.position, tower.lastTargetPos, 3.0f, GOLD);
            DrawCircleV(tower.lastTargetPos, 6.0f, ORANGE);
        }
    }
}

bool TowerManager::UpgradeTower(int towerId,
                                EconomyManager& economy,
                                const LevelManager* levelManager) {
    (void)economy;
    (void)levelManager;
    for (auto& tower : m_towers) {
        if (tower.id == towerId) {
            const int upgradeCost = GetUpgradeCost(tower);
            tower.level += 1;
            tower.damage *= 1.5f;
            tower.attackRange *= 1.1f;
            tower.totalInvested += upgradeCost;
            return true;
        }
    }
    return false;
}

bool TowerManager::SellTower(int towerId, EconomyManager& economy, float refundRatio) {
    (void)economy;
    for (auto it = m_towers.begin(); it != m_towers.end(); ++it) {
        if (it->id == towerId) {
            const int refund = static_cast<int>(
                std::round(static_cast<float>(it->totalInvested) * refundRatio));
            (void)refund;
            m_towers.erase(it);
            return true;
        }
    }
    return false;
}

void TowerManager::UpgradeTower(BuildPad& pad, int& gold) {
    if (pad.tower == TowerType::NONE) {
        return;
    }
    const int cost = 40 * pad.level;
    if (gold >= cost) {
        gold -= cost;
        pad.level += 1;
        pad.flashTimer = 0.15f;
    }
}

void TowerManager::SellTower(BuildPad& pad, int& gold) {
    if (pad.tower == TowerType::NONE) {
        return;
    }
    const int refund = static_cast<int>(
        std::round(static_cast<float>(GetTowerCost(pad.tower) * pad.level) * 0.7f));
    gold += refund;
    pad.tower = TowerType::NONE;
    pad.level = 1;
    pad.buildAnim = 0.0f;
}

int TowerManager::FindTowerAtPosition(Vector2 pos) const {
    for (auto it = m_towers.rbegin(); it != m_towers.rend(); ++it) {
        const float hitRadius = std::max(it->radius, 18.0f);
        if (Vector2Distance(pos, it->position) <= hitRadius) {
            return it->id;
        }
    }
    return -1;
}

const Tower* TowerManager::GetTowerById(int towerId) const {
    for (const auto& tower : m_towers) {
        if (tower.id == towerId) {
            return &tower;
        }
    }
    return nullptr;
}

const std::vector<Tower>& TowerManager::GetTowers() const {
    return m_towers;
}

int TowerManager::GetTowerCost(TowerType type) const {
    const TowerBaseStats stats = GetTowerBaseStats(type);
    if (stats.cost > 0) {
        return stats.cost;
    }
    const TowerConfig& cfg = TowerCatalog::GetConfig(type);
    return (cfg.buildCost > 0) ? cfg.buildCost : 75;
}

float TowerManager::GetTowerRange(TowerType type) const {
    const TowerBaseStats stats = GetTowerBaseStats(type);
    if (stats.range > 0.0f) {
        return stats.range;
    }
    const TowerConfig& cfg = TowerCatalog::GetConfig(type);
    return (cfg.attackRange > 0.0f) ? cfg.attackRange : kDefaultTowerRange;
}

int TowerManager::GetUpgradeCost(const Tower& tower) const {
    const int base = (tower.totalInvested > 0) ? tower.totalInvested : GetTowerCost(tower.type);
    return static_cast<int>(std::round(static_cast<float>(base) * 0.6f * static_cast<float>(tower.level)));
}

bool TowerManager::OverlapsExistingTower(Vector2 pos,
                                         float towerRadius,
                                         float spacing) const {
    for (const auto& tower : m_towers) {
        const float minDist = tower.radius + towerRadius + spacing;
        if (Vector2Distance(pos, tower.position) < minDist) {
            return true;
        }
    }
    return false;
}

void TowerManager::DrawSingleTower(const BuildPad& pad, float time, bool isHovered) const {
    const float s = 0.65f + 0.35f * pad.buildAnim;
    TowerUnifiedRenderer::DrawUnifiedTower(pad.position,
                                           pad.tower,
                                           pad.level,
                                           s,
                                           time,
                                           isHovered);
}