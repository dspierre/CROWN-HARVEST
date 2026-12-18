//
// Created by pmboulnois on 04/12/2026.
//

#ifndef UNTITLED2_CHAOSMARAUDERSYSTEM_H
#define UNTITLED2_CHAOSMARAUDERSYSTEM_H

#endif //UNTITLED2_CHAOSMARAUDERSYSTEM_H
//
// Created for Chaos Marauder variants
//
#ifndef CHAOS_MARAUDER_SYSTEM_H
#define CHAOS_MARAUDER_SYSTEM_H

#include <string>
#include <vector>
#include "raylib.h"
#include "ChaosBarracksData.h"

struct Enemy;

enum class ChaosMarauderTacticalOrder {
    NONE = 0,
    ADVANCE,
    RAID_FLANK,
    ATTACK_ENEMY,
    TACTICAL_RETREAT
};

struct ChaosMarauderInstance {
    int id = 0;
    ChaosMarauderType type = ChaosMarauderType::BLOOD_MARAUDER;
    std::string name;

    Vector2 position = { 0.0f, 0.0f };
    Vector2 targetPosition = { 0.0f, 0.0f };
    bool hasMoveOrder = false;
    bool selected = false;
    ChaosMarauderTacticalOrder order = ChaosMarauderTacticalOrder::NONE;

    Vector2 rallyPoint = { 0.0f, 0.0f };
    bool hasRallyPoint = false;

    int health = 140;
    int maxHealth = 140;
    int damage = 28;
    int armor = 2;
    float armorPenetration = 0.20f;
    float attackRange = 28.0f;
    float attackCooldown = 1.05f;
    float cooldownTimer = 0.0f;
    float moveSpeed = 120.0f;

    float lowHpDamageBonus = 0.15f; // Furie / rage quand les PV baissent
    int lootGoldBonus = 10;         // Pillage / or gagné

    bool active = true;
    bool facingRight = true;
    int targetEnemyIndex = -1;
    float attackTimer = 0.0f;
    float attackInterval = 1.05f;
    float orderBoostTimer = 0.0f;
};

class ChaosMarauderSystem {
public:
    ChaosMarauderSystem() = default;

    void SpawnUnit(Vector2 spawnPos, ChaosMarauderType type);
    void SpawnSquad(Vector2 spawnPos, ChaosMarauderType type, int count, float spacing = 22.0f);

    void SetRallyPoint(Vector2 point);
    void ClearRallyPoint();
    [[nodiscard]] bool HasRallyPoint() const { return hasDefaultRallyPoint_; }
    [[nodiscard]] Vector2 GetRallyPoint() const { return defaultRallyPoint_; }
    bool SelectUnitAt(Vector2 worldPos, float pickRadius = 26.0f);
    void SelectAll();
    void ClearSelection();
    [[nodiscard]] bool HasSelectedUnit() const;
    bool OrderSelectedUnitsToMove(Vector2 targetPos);
    void OrderAdvance(Vector2 targetPos, bool onlySelected = false);
    void OrderRaidFlank(Vector2 targetPos, bool onlySelected = false);
    void OrderAttackNearestEnemy(const std::vector<Enemy>& enemies, bool onlySelected = false);
    void OrderTacticalRetreat(Vector2 fallbackPos, float boostDuration = 2.5f);
    void Update(float dt, float speedMultiplier, std::vector<Enemy>& enemies);
    void Clear();
    [[nodiscard]] const std::vector<ChaosMarauderInstance>& GetUnits() const { return units_; }
    [[nodiscard]] int GetActiveUnitCount() const;
    [[nodiscard]] int ConsumeCollectedLootGold();
    [[nodiscard]] const ChaosMarauderInstance* FindUnitAtPosition(Vector2 pos, float extraRadius = 8.0f) const;
private:
    static bool ShouldReceiveOrder(const ChaosMarauderInstance& unit, bool onlySelected);
    static float GetEffectiveDamage(const ChaosMarauderInstance& unit);
    static float GetEffectiveAttackCooldown(const ChaosMarauderInstance& unit);
    int FindClosestEnemy(const ChaosMarauderInstance& unit, const std::vector<Enemy>& enemies, float maxSearchRadius) const;
    void AttackEnemy(ChaosMarauderInstance& unit, Enemy& enemy);
    std::vector<ChaosMarauderInstance> units_;
    int nextUnitId_ = 1;
    Vector2 defaultRallyPoint_ = { 0.0f, 0.0f };
    bool hasDefaultRallyPoint_ = false;
    int pendingLootGold_ = 0;
};

#endif // CHAOS_MARAUDER_SYSTEM_H