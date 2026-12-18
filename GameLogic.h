//
// Created by pmboulnois on 02/12/2026.
//

#ifndef UNTITLED2_GAMELOGIC_H
#define UNTITLED2_GAMELOGIC_H

#endif //UNTITLED2_GAMELOGIC_H
#pragma once

#include <vector>
#include <string>
#include <cmath>
#include <algorithm>

enum class SeasonType
{
    Spring, // Printemps
    Summer, // Été
    Autumn, // Automne
    Winter  // Hiver
};

enum class UnitRole
{
    Worker,
    Frontline,
    Ranged,    // Archers / Arbalétriers (seuls autorisés dans les tours)
    Artillery,
    Caster,    // Clerc, Maître des runes, Druide, Sorcier du Chaos
    Hero       // Roi, Seigneur des runes, Prince des sylves, Champion du Chaos
};

struct Vec2
{
    float x = 0.f;
    float y = 0.f;

    static float Distance(const Vec2& a, const Vec2& b)
    {
        const float dx = b.x - a.x;
        const float dy = b.y - a.y;
        return std::sqrt(dx * dx + dy * dy);
    }
};

class BaseUnit
{
public:
    std::string name;
    UnitRole role = UnitRole::Frontline;
    bool isEnemy = false;

    Vec2 position{0.f, 0.f};
    float maxHealth = 100.f;
    float currentHealth = 100.f;

    // Régénération lente entre les vagues
    float betweenWaveRegenPerSec = 1.5f;
    bool isBetweenWaves = false;

    // Saisons & Sorts
    float seasonRegenMultiplier = 1.0f;
    float seasonSpellMultiplier = 1.0f;
    float spellCooldown = 4.0f;
    float remainingSpellCooldown = 0.f;
    float spellRange = 250.f;
    float baseSpellPower = 25.f;

    // État en garnison
    bool isGarrisoned = false;

    BaseUnit(std::string unitName, UnitRole unitRole, bool enemy, Vec2 startPos, float hp = 100.f);

    void Update(float deltaTime);
    void ApplyDamage(float amount);
    void Heal(float amount);
    bool IsAlive() const { return currentHealth > 0.f; }

    bool CanCastSpell(const BaseUnit* target) const;
    bool TryCastSpell(BaseUnit* target);
};

class DefenseTower
{
public:
    Vec2 position{0.f, 0.f};
    int maxGarrisonCapacity = 3;
    std::vector<BaseUnit*> garrisonedArchers;

    float attackRange = 350.f;
    float baseFireInterval = 1.5f;
    float fireCooldownTimer = 0.f;
    float damagePerArcher = 18.f;

    float seasonRangeMultiplier = 1.0f;
    float seasonDamageMultiplier = 1.0f;

    explicit DefenseTower(Vec2 pos);

    bool AssignArcher(BaseUnit* unit);
    bool RemoveArcher(BaseUnit* unit);
    void ReleaseAllArchers();
    bool HasActiveGarrison() const;

    void Update(float deltaTime, std::vector<BaseUnit>& allUnits);
    BaseUnit* FindTargetEnemy(std::vector<BaseUnit>& allUnits) const;

private:
    void CleanupInvalidArchers();
};