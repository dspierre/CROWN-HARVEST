#pragma once

#include "raylib.h"
#include "Types.h"
#include "CavalryRendererElfe.h"
#include <vector>
#include <string>

enum class ElvenTacticalOrder {
    NONE = 0,
    ADVANCE,
    RETREAT_STEP,
    ATTACK_ENEMY,
    TACTICAL_RETREAT
};

struct ElvenCavalryUnitInstance {
    int id = 0;
    CavalryTypeElfe type = CavalryTypeElfe::ECLAIREUR_SYLVESTRE;
    std::string name;
    Vector2 position = { 0.0f, 0.0f };
    Vector2 targetPosition = { 0.0f, 0.0f };
    bool hasMoveOrder = false;
    bool selected = false;
    ElvenTacticalOrder order = ElvenTacticalOrder::NONE;
    int targetEnemyIndex = -1;

    int maxHealth = 100;
    int health = 100;
    int damage = 15;
    float chargeBonus = 1.2f;
    bool hasChargedTarget = false;
    float armorPenetration = 0.0f;
    float attackRange = 50.0f;
    float attackCooldown = 1.2f;
    float cooldownTimer = 0.0f;
    float moveSpeed = 125.0f;
    float attackInterval = 1.2f;
    float attackTimer = 0.0f;
    float orderBoostTimer = 0.0f;

    Vector2 lastShotTarget = { 0.0f, 0.0f };
    float shotVisualTimer = 0.0f;

    Vector2 rallyPoint = { 0.0f, 0.0f };
    bool hasRallyPoint = false;

    bool active = false;
    bool facingRight = true;
};

class ElvenCavalryUnitSystem {
public:
    static constexpr float kShotVisualDuration = 0.18f;

    ElvenCavalryUnitSystem() = default;
    ~ElvenCavalryUnitSystem() = default;

    void SpawnUnit(Vector2 spawnPos, CavalryTypeElfe type);
    void SpawnStagCavalryBatch(Vector2 enclosurePos, int count, float spacing = 28.0f);
    void OnStagEnclosureConstructed(Vector2 enclosurePos, int initialStagCavalryCount);
    bool IsStagEnclosureBuilt() const { return stagEnclosureBuilt_; }
    void SetStagEnclosureBuilt(bool built) { stagEnclosureBuilt_ = built; }

    void SetRallyPoint(Vector2 point);
    void ClearRallyPoint();

    bool SelectUnitAt(Vector2 worldPos, float pickRadius = 18.0f);
    void SelectAll();
    void ClearSelection();
    bool HasSelectedUnit() const;
    bool OrderSelectedUnitsToMove(Vector2 targetPos);
    void OrderAdvance(Vector2 targetPos, bool onlySelected = true);
    void OrderRetreatStep(float distance, bool onlySelected = true);
    void OrderAttackNearestEnemy(const std::vector<Enemy>& enemies, bool onlySelected = true);
    void OrderTacticalRetreat(Vector2 fallbackPos, float boostDuration = 2.5f);
    void ApplyEnemyDamageToElves(
        const std::vector<Enemy>& enemies,
        float enemyAttackRange,
        int enemyDamage,
        float enemyAttackInterval
    );
    void Update(float dt, float speedMultiplier, std::vector<Enemy>& enemies);
    void Clear();
    int GetActiveUnitCount() const;
    const ElvenCavalryUnitInstance* FindUnitAtPosition(Vector2 pos, float extraRadius = 6.0f) const;
    const std::vector<ElvenCavalryUnitInstance>& GetUnits() const { return units_; }
    std::vector<ElvenCavalryUnitInstance>& GetUnitsMutable() { return units_; }

private:
    static Vector2 MoveToward(Vector2 current, Vector2 target, float maxStep, bool& moved);
    static bool ShouldReceiveOrder(const ElvenCavalryUnitInstance& unit, bool onlySelected);

    std::vector<ElvenCavalryUnitInstance> units_;
    int nextUnitId_ = 1;
    Vector2 defaultRallyPoint_ = { 0.0f, 0.0f };
    bool hasDefaultRallyPoint_ = false;
    bool stagEnclosureBuilt_ = false;
    float enemyDamageTimer_ = 0.0f;
};