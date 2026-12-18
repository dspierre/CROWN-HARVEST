//
// Created by pmboulnois on 02/12/2026.
//
#include "GameLogic.h"

BaseUnit::BaseUnit(std::string unitName, UnitRole unitRole, bool enemy, Vec2 startPos, float hp)
    : name(std::move(unitName)),
      role(unitRole),
      isEnemy(enemy),
      position(startPos),
      maxHealth(hp),
      currentHealth(hp)
{
}

void BaseUnit::Update(float deltaTime)
{
    if (!IsAlive())
    {
        return;
    }

    if (remainingSpellCooldown > 0.f)
    {
        remainingSpellCooldown = std::max(0.f, remainingSpellCooldown - deltaTime);
    }

    // Régénération très lente uniquement entre les vagues
    if (isBetweenWaves && currentHealth < maxHealth)
    {
        const float effectiveRegen = betweenWaveRegenPerSec * seasonRegenMultiplier;
        Heal(effectiveRegen * deltaTime);
    }
}

void BaseUnit::ApplyDamage(float amount)
{
    if (!IsAlive() || amount <= 0.f)
    {
        return;
    }

    currentHealth = std::max(0.f, currentHealth - amount);
}

void BaseUnit::Heal(float amount)
{
    if (!IsAlive() || amount <= 0.f || currentHealth >= maxHealth)
    {
        return;
    }

    currentHealth = std::min(maxHealth, currentHealth + amount);
}

bool BaseUnit::CanCastSpell(const BaseUnit* target) const
{
    if (!IsAlive() || remainingSpellCooldown > 0.f || !target || !target->IsAlive())
    {
        return false;
    }

    return Vec2::Distance(position, target->position) <= spellRange;
}

bool BaseUnit::TryCastSpell(BaseUnit* target)
{
    if (!CanCastSpell(target))
    {
        return false;
    }

    remainingSpellCooldown = spellCooldown;
    const float effectivePower = baseSpellPower * seasonSpellMultiplier;

    // Si c'est un sorcier allié, il soigne vite ; si c'est un ennemi (Chaos), il inflige des dégâts
    if (isEnemy)
    {
        target->ApplyDamage(effectivePower);
    }
    else
    {
        target->Heal(effectivePower);
    }

    return true;
}

DefenseTower::DefenseTower(Vec2 pos)
    : position(pos)
{
}

bool DefenseTower::AssignArcher(BaseUnit* unit)
{
    CleanupInvalidArchers();

    if (!unit || !unit->IsAlive() || unit->isEnemy)
    {
        return false;
    }

    // Seuls les tireurs à distance (archers / arbalétriers) entrent dans la tour
    if (unit->role != UnitRole::Ranged)
    {
        return false;
    }

    if (static_cast<int>(garrisonedArchers.size()) >= maxGarrisonCapacity)
    {
        return false;
    }

    if (std::find(garrisonedArchers.begin(), garrisonedArchers.end(), unit) != garrisonedArchers.end())
    {
        return false;
    }

    unit->isGarrisoned = true;
    unit->position = position;
    garrisonedArchers.push_back(unit);
    return true;
}

bool DefenseTower::RemoveArcher(BaseUnit* unit)
{
    if (!unit)
    {
        return false;
    }

    auto it = std::find(garrisonedArchers.begin(), garrisonedArchers.end(), unit);
    if (it == garrisonedArchers.end())
    {
        return false;
    }

    unit->isGarrisoned = false;
    unit->position = Vec2{position.x + 40.f, position.y};
    garrisonedArchers.erase(it);
    return true;
}

void DefenseTower::ReleaseAllArchers()
{
    for (BaseUnit* archer : garrisonedArchers)
    {
        if (archer)
        {
            archer->isGarrisoned = false;
            archer->position = Vec2{position.x + 40.f, position.y};
        }
    }
    garrisonedArchers.clear();
}

bool DefenseTower::HasActiveGarrison() const
{
    for (const BaseUnit* archer : garrisonedArchers)
    {
        if (archer && archer->IsAlive())
        {
            return true;
        }
    }
    return false;
}

void DefenseTower::Update(float deltaTime, std::vector<BaseUnit>& allUnits)
{
    CleanupInvalidArchers();

    // Sans archer en garnison, la tour reste inactive et ne tire pas
    if (!HasActiveGarrison())
    {
        fireCooldownTimer = 0.f;
        return;
    }

    if (fireCooldownTimer > 0.f)
    {
        fireCooldownTimer = std::max(0.f, fireCooldownTimer - deltaTime);
    }

    if (fireCooldownTimer <= 0.f)
    {
        if (BaseUnit* target = FindTargetEnemy(allUnits))
        {
            const int archerCount = static_cast<int>(garrisonedArchers.size());
            const float totalDamage = archerCount * damagePerArcher * seasonDamageMultiplier;
            target->ApplyDamage(totalDamage);
            fireCooldownTimer = baseFireInterval;
        }
    }
}

BaseUnit* DefenseTower::FindTargetEnemy(std::vector<BaseUnit>& allUnits) const
{
    const float effectiveRange = attackRange * seasonRangeMultiplier;
    BaseUnit* bestTarget = nullptr;
    float closestDist = effectiveRange;

    for (BaseUnit& candidate : allUnits)
    {
        if (!candidate.IsAlive() || !candidate.isEnemy)
        {
            continue;
        }

        const float dist = Vec2::Distance(position, candidate.position);
        if (dist <= closestDist)
        {
            closestDist = dist;
            bestTarget = &candidate;
        }
    }

    return bestTarget;
}

void DefenseTower::CleanupInvalidArchers()
{
    garrisonedArchers.erase(
        std::remove_if(garrisonedArchers.begin(), garrisonedArchers.end(),
                       [](const BaseUnit* unit) { return !unit || !unit->IsAlive(); }),
        garrisonedArchers.end());
}