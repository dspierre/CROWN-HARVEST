#ifndef RANGED_UNIT_SYSTEM_H
#define RANGED_UNIT_SYSTEM_H

#include <vector>
#include "raylib.h"
#include "RangedUnitData.h"
#include "EnemyManager.h"

enum class RangedTacticalOrder {
    NONE = 0,
    ADVANCE,
    RETREAT_STEP,
    ATTACK_ENEMY,
    TACTICAL_RETREAT
};

struct RangedProjectile {
    RangedFaction sourceFaction = RangedFaction::HOMMES;
    RangedUnitType sourceType = RangedUnitType::ARCHER;
    Vector2 position{};
    Vector2 velocity{};
    float damage = 15.0f;
    float splashRadius = 0.0f; // > 0.0f pour la 4e classe (Chaos)
    float lifetime = 2.0f;
    bool active = true;
};

struct RangedUnitInstance {
    int id = 0;
    RangedFaction faction = RangedFaction::HOMMES;
    RangedUnitType type = RangedUnitType::ARCHER;
    Vector2 position{};
    Vector2 targetPosition{};
    bool hasMoveOrder = false;
    bool selected = false;
    RangedTacticalOrder order = RangedTacticalOrder::NONE;
    float moveSpeed = 110.0f;
    float range = 220.0f;
    float damage = 18.0f;
    float attackInterval = 1.1f;
    float attackTimer = 0.0f;
    float orderBoostTimer = 0.0f;
    bool facingRight = true;
    int active = 1;
    int health = 100;
    int maxHealth = 100;
};

class RangedUnitSystem {
public:
    void SpawnUnit(Vector2 spawnPos, RangedUnitType type, RangedFaction faction = RangedFaction::HOMMES);
    void SetRallyPoint(Vector2 rallyPos);
    [[nodiscard]] Vector2 GetRallyPoint() const { return rallyPoint_; }
    [[nodiscard]] bool HasRallyPoint() const { return hasRallyPoint_; }

    bool SelectUnitAt(Vector2 worldPos, float pickRadius = 24.0f);
    void SelectAll();
    void ClearSelection();
    bool OrderSelectedUnitsToMove(Vector2 targetPos);
    [[nodiscard]] bool HasSelectedUnit() const;

    // Ordres tactiques : Avance, Recul, Attaque ennemis, Repli tactique (R)
    void OrderAdvance(Vector2 targetPos, bool onlySelected = false);
    void OrderRetreatStep(float distance = 85.0f, bool onlySelected = false);
    void OrderAttackNearestEnemy(const std::vector<Enemy>& enemies, bool onlySelected = false);
    void OrderTacticalRetreat(Vector2 fallbackPos, float boostDuration = 2.5f);

    void Update(float dt, float speedMultiplier, std::vector<Enemy>& enemies);
    void DrawProjectiles() const;

    [[nodiscard]] const std::vector<RangedUnitInstance>& GetUnits() const { return units_; }
    [[nodiscard]] const std::vector<RangedProjectile>& GetProjectiles() const { return projectiles_; }
    [[nodiscard]] int GetActiveUnitCount() const { return static_cast<int>(units_.size()); }
    [[nodiscard]] const RangedUnitInstance* FindUnitAtPosition(Vector2 pos, float radius = 24.0f) const;

private:
    static bool ShouldReceiveOrder(const RangedUnitInstance& u, bool onlySelected);

    std::vector<RangedUnitInstance> units_;
    std::vector<RangedProjectile> projectiles_;
    Vector2 rallyPoint_{ 0.0f, 0.0f };
    bool hasRallyPoint_ = false;
    int nextId_ = 1;
};

#endif // RANGED_UNIT_SYSTEM_H