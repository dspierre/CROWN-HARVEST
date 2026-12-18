// TowerManager.h
#pragma once

#include <vector>

#include "raylib.h"
#include "TowerConfig.h"
#include "TowerPlacementRule.h"
#include "Types.h"

struct Enemy;
class Environment;
class EconomyManager;
class LevelManager;

struct BuildPad {
    Vector2 position{0.0f, 0.0f};
    TowerType tower = TowerType::NONE;
    int level = 1;
    float buildAnim = 0.0f;
    float rotation = 0.0f;
    float flashTimer = 0.0f;
    Vector2 lastTargetPos{0.0f, 0.0f};
    float attackTimer = 0.0f;
};

struct Tower {
    int id = 0;
    TowerType type = TowerType::ARCHER;
    Vector2 position{0.0f, 0.0f};
    float radius = 20.0f;
    float attackRange = 150.0f;
    float damage = 15.0f;
    float fireRate = 1.0f;
    float fireTimer = 0.0f;
    float shotVisualTimer = 0.0f;
    Vector2 lastTargetPos{0.0f, 0.0f};
    int level = 1;
    int totalInvested = 0;
};

class TowerManager {
public:
    TowerManager();

    bool CanPlaceTowerAt(Vector2 pos,
                         TowerType type,
                         const Environment& env,
                         const TowerPlacementRule& rule) const;

    bool TryPlaceTower(Vector2 pos,
                       TowerType type,
                       const Environment& env,
                       EconomyManager& economy,
                       const TowerPlacementRule& rule,
                       const LevelManager* levelManager = nullptr);

    void Update(float dt, Vector2 mouse, bool blockClick, TowerType selectedType, int& gold);
    void UpdateCombat(float dt, std::vector<Enemy>& enemies);
    void Draw(Vector2 mouse, float time, TowerType selectedType) const;
    void DrawPlacedTowers(float time, int selectedTowerId = -1) const;

    bool UpgradeTower(int towerId,
                      EconomyManager& economy,
                      const LevelManager* levelManager = nullptr);
    bool SellTower(int towerId, EconomyManager& economy, float refundRatio = 0.7f);
    void UpgradeTower(BuildPad& pad, int& gold);
    void SellTower(BuildPad& pad, int& gold);

    int FindTowerAtPosition(Vector2 pos) const;
    const Tower* GetTowerById(int towerId) const;
    const std::vector<Tower>& GetTowers() const;

    void ClearTowers();

private:
    int GetTowerCost(TowerType type) const;
    float GetTowerRange(TowerType type) const;
    int GetUpgradeCost(const Tower& tower) const;
    bool OverlapsExistingTower(Vector2 pos, float towerRadius, float spacing = 6.0f) const;
    void DrawSingleTower(const BuildPad& pad, float time, bool isHovered) const;

    std::vector<BuildPad> m_pads;
    std::vector<Tower> m_towers;
    int m_nextTowerId = 1;
    int m_selectedPadIndex = -1;
};