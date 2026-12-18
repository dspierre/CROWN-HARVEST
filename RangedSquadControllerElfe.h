//
// Created by pmboulnois on 08/12/2026.
//

#ifndef UNTITLED2_RANGEDSQUADCONTROLLERELFE_H
#define UNTITLED2_RANGEDSQUADCONTROLLERELFE_H

#include <vector>
#include "RangedUnitDataElfe.h"
#include "raylib.h"

struct ElfControlledArcher {
    int id = 0;
    ElfRangedUnitType type = ElfRangedUnitType::ECLAIREUR_AETHELGARD;
    Vector2 position{ 0.0f, 0.0f };
    Vector2 moveTarget{ 0.0f, 0.0f };
    bool hasMoveOrder = false;
    bool isRetreating = false;
    bool selected = false;
    bool active = true;

    float health = 100.0f;
    float maxHealth = 100.0f;
    float moveSpeed = 140.0f;
    float range = 240.0f;
    float attackCooldown = 1.1f;
    float attackTimer = 0.0f;
    int damage = 18;
    float armorPenetration = 0.25f;
    int targetEnemyId = -1;
};

struct ElfEnemyTarget {
    int id = 0;
    Vector2 position{ 0.0f, 0.0f };
    float radius = 16.0f;
    float health = 120.0f;
    float armor = 0.2f;
    bool active = true;
    float burnRemaining = 0.0f;
    float burnDps = 0.0f;
};

struct ElfArrowProjectile {
    Vector2 position{ 0.0f, 0.0f };
    Vector2 velocity{ 0.0f, 0.0f };
    int damage = 18;
    float armorPenetration = 0.25f;
    int targetEnemyId = -1;
    float life = 1.5f;
    bool active = false;
    bool isFlaming = true;
    float burnDuration = 3.0f;
    float burnDps = 8.0f;
};

struct ElfBurningVisual {
    Vector2 position{ 0.0f, 0.0f };
    float radius = 16.0f;
    float burnRemaining = 0.0f;
};

class ElfRangedSquadController {
public:
    void SpawnUnit(ElfRangedUnitType type, Vector2 spawnPos, Vector2* rallyPoint = nullptr);
    void SetRetreatPoint(Vector2 pos) { retreatPoint_ = pos; hasRetreatPoint_ = true; }
    void OrderRetreatSelected();
    void OrderStepBackSelected(Vector2 referencePos, float distance = 85.0f);
    void OrderMoveSelected(Vector2 worldPos);
    void Update(float dt, Vector2 mouse, bool uiBlocksWorld, std::vector<ElfEnemyTarget>& enemies);
    void DrawWorld(Vector2 mouse) const;

    [[nodiscard]] int GetActiveCount() const {
        int count = 0;
        for (const auto& u : units_) {
            if (u.active) ++count;
        }
        return count;
    }

    [[nodiscard]] int GetSelectedCount() const {
        int count = 0;
        for (const auto& u : units_) {
            if (u.active && u.selected) ++count;
        }
        return count;
    }

    [[nodiscard]] const std::vector<ElfControlledArcher>& GetUnits() const { return units_; }
    [[nodiscard]] const std::vector<ElfArrowProjectile>& GetProjectiles() const { return projectiles_; }

private:
    void UpdateSelection(Vector2 mouse);
    void UpdateMovement(float dt, Vector2 mouse);
    void UpdateAutoTargetingAndShooting(float dt, std::vector<ElfEnemyTarget>& enemies);
    void UpdateProjectiles(float dt, std::vector<ElfEnemyTarget>& enemies);
    void UpdateBurningEnemies(float dt, std::vector<ElfEnemyTarget>& enemies);

    int nextId_ = 1;
    bool isDraggingSelect_ = false;
    Vector2 dragStart_{ 0.0f, 0.0f };
    Vector2 dragCurrent_{ 0.0f, 0.0f };
    Vector2 retreatPoint_{ 340.0f, 520.0f };
    bool hasRetreatPoint_ = false;
    std::vector<ElfControlledArcher> units_;
    std::vector<ElfArrowProjectile> projectiles_;
    std::vector<ElfBurningVisual> burningTargets_;
};

#endif // UNTITLED2_RANGEDSQUADCONTROLLERELFE_H