#ifndef SPELL_SYSTEM_H
#define SPELL_SYSTEM_H

#include "raylib.h"
#include "SpellData.h"
#include "SpellCombat.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

struct ActiveSpellEffect {
    SpellType type = SpellType::COUNT;
    Vector2 position = { 0.0f, 0.0f };
    float radius = 80.0f;
    float duration = 0.0f;
    float elapsed = 0.0f;
    int chainPoints = 0;
    Vector2 origin = { 0.0f, 0.0f };
    bool directDamageApplied = false;
    bool instantEffectApplied = false;
};

namespace SpellSystemDetail {

constexpr float kPi = 3.14159265358979323846f;
constexpr float kKnockbackDistance = 55.0f;
constexpr float kHealPerEnemyHit = 12.0f;
constexpr int kRuneTriggerThreshold = 2;

template <typename T, typename = void>
struct HasHp : std::false_type {};
template <typename T>
struct HasHp<T, std::void_t<decltype(std::declval<T>().hp)>> : std::true_type {};

template <typename T, typename = void>
struct HasHealth : std::false_type {};
template <typename T>
struct HasHealth<T, std::void_t<decltype(std::declval<T>().health)>> : std::true_type {};

template <typename T, typename = void>
struct HasArmor : std::false_type {};
template <typename T>
struct HasArmor<T, std::void_t<decltype(std::declval<T>().armor)>> : std::true_type {};

template <typename T, typename = void>
struct HasActive : std::false_type {};
template <typename T>
struct HasActive<T, std::void_t<decltype(std::declval<T>().active)>> : std::true_type {};

template <typename T, typename = void>
struct HasSpeed : std::false_type {};
template <typename T>
struct HasSpeed<T, std::void_t<decltype(std::declval<T>().speed)>> : std::true_type {};

template <typename T, typename = void>
struct HasSlowTimer : std::false_type {};
template <typename T>
struct HasSlowTimer<T, std::void_t<decltype(std::declval<T>().slowTimer)>> : std::true_type {};

template <typename T, typename = void>
struct HasFrozenTimer : std::false_type {};
template <typename T>
struct HasFrozenTimer<T, std::void_t<decltype(std::declval<T>().frozenTimer)>> : std::true_type {};

template <typename T, typename = void>
struct HasAttackRateMult : std::false_type {};
template <typename T>
struct HasAttackRateMult<T, std::void_t<decltype(std::declval<T>().attackRateMultiplier)>> : std::true_type {};

template <typename T, typename = void>
struct HasCursed : std::false_type {};
template <typename T>
struct HasCursed<T, std::void_t<decltype(std::declval<T>().cursed)>> : std::true_type {};

template <typename T, typename = void>
struct HasFireRateMult : std::false_type {};
template <typename T>
struct HasFireRateMult<T, std::void_t<decltype(std::declval<T>().fireRateMultiplier)>> : std::true_type {};

inline const SpellInfo* TryGetSpellInfo(SpellType type) {
    if (type == SpellType::COUNT) {
        return nullptr;
    }
    try {
        return &SpellDatabase::GetInfo(type);
    } catch (...) {
        return nullptr;
    }
}

inline float DistSq(Vector2 a, Vector2 b) {
    const float dx = a.x - b.x;
    const float dy = a.y - b.y;
    return dx * dx + dy * dy;
}

inline float CalcRealDamage(float rawDamage, float baseArmor, float armorReduction) {
    if (rawDamage <= 0.0f) {
        return 0.0f;
    }
    const float effectiveArmor = std::clamp(baseArmor - armorReduction, 0.0f, 0.85f);
    return std::max(1.0f, rawDamage * (1.0f - effectiveArmor));
}

template <typename TEnemy>
inline bool IsEnemyAlive(const TEnemy& enemy) {
    if constexpr (HasActive<TEnemy>::value) {
        if (!enemy.active) {
            return false;
        }
    }
    if constexpr (HasHp<TEnemy>::value) {
        return enemy.hp > 0.0f;
    } else if constexpr (HasHealth<TEnemy>::value) {
        return enemy.health > 0.0f;
    }
    return true;
}

template <typename TEnemy>
inline void ApplyEnemyDamage(TEnemy& enemy, float amount) {
    if (amount <= 0.0f) {
        return;
    }
    if constexpr (HasHp<TEnemy>::value) {
        enemy.hp = std::max(0.0f, enemy.hp - amount);
        if (enemy.hp <= 0.0f) {
            if constexpr (HasActive<TEnemy>::value) {
                enemy.active = false;
            }
        }
    } else if constexpr (HasHealth<TEnemy>::value) {
        enemy.health = std::max(0.0f, enemy.health - amount);
        if (enemy.health <= 0.0f) {
            if constexpr (HasActive<TEnemy>::value) {
                enemy.active = false;
            }
        }
    }
}

template <typename TEnemy>
inline float GetEnemyArmorSafe(const TEnemy& enemy) {
    if constexpr (HasArmor<TEnemy>::value) {
        return enemy.armor;
    }
    return 0.0f;
}

template <typename TEnemy>
inline void ReduceEnemyArmorSafe(TEnemy& enemy, float reduction) {
    if constexpr (HasArmor<TEnemy>::value) {
        enemy.armor = std::max(0.0f, enemy.armor - reduction);
    }
}

template <typename TEnemy>
inline void InflictSlowOrFreeze(TEnemy& enemy, float duration, float slowFactor, bool freeze) {
    if constexpr (HasSlowTimer<TEnemy>::value) {
        enemy.slowTimer = std::max(enemy.slowTimer, duration);
    }
    if constexpr (HasFrozenTimer<TEnemy>::value) {
        if (freeze) {
            enemy.frozenTimer = std::max(enemy.frozenTimer, duration);
        }
    }
    if constexpr (HasSpeed<TEnemy>::value) {
        if (freeze) {
            enemy.speed = 0.0f;
        } else {
            enemy.speed = std::max(0.0f, enemy.speed * (1.0f - slowFactor));
        }
    }
}

template <typename TEnemy>
inline void InflictDisorient(TEnemy& enemy, float duration, float reductionFactor) {
    if constexpr (HasAttackRateMult<TEnemy>::value) {
        enemy.attackRateMultiplier = std::max(0.2f, enemy.attackRateMultiplier * (1.0f - reductionFactor));
    }
    (void)duration;
}

template <typename TEnemy>
inline void InflictKnockback(TEnemy& enemy, Vector2 center, float distance) {
    const float dx = enemy.position.x - center.x;
    const float dy = enemy.position.y - center.y;
    const float len = std::sqrt(dx * dx + dy * dy);
    if (len > 0.001f) {
        enemy.position.x += (dx / len) * distance;
        enemy.position.y += (dy / len) * distance;
    } else {
        enemy.position.x -= distance;
    }
}

template <typename TEnemy>
inline void PullEnemyToward(TEnemy& enemy, Vector2 center, float pullStep) {
    const float dx = center.x - enemy.position.x;
    const float dy = center.y - enemy.position.y;
    const float dist = std::sqrt(dx * dx + dy * dy);
    if (dist > 4.0f) {
        const float step = std::min(dist, pullStep);
        enemy.position.x += (dx / dist) * step;
        enemy.position.y += (dy / dist) * step;
    }
}

} // namespace SpellSystemDetail

class SpellSystem {
public:
    static constexpr int MaxMages = 1;
    static constexpr int SpellCount = static_cast<int>(SpellType::COUNT);

    SpellSystem();

    void Update(float dt);

    template <typename TEnemy, typename TTower>
    void UpdateCombat(
        float dt,
        std::vector<TEnemy>& enemies,
        std::vector<TTower>& towers,
        float* fortressHp = nullptr,
        float fortressMaxHp = 100.0f
    );

    template <typename TEnemy>
    void UpdateCombat(float dt, std::vector<TEnemy>& enemies);

    // Magicien unique (0 = absent, 1 = actif)
    void SetMageCount(int count);
    void AddMage(int delta = 1);
    void UnlockMage();
    [[nodiscard]] int GetMageCount() const;
    [[nodiscard]] bool HasMage() const;

    // Cooldowns et couts
    [[nodiscard]] bool IsReady(SpellType type) const;
    [[nodiscard]] float GetRemainingCooldown(SpellType type) const;
    [[nodiscard]] float GetCooldownRemaining(SpellType spell);
    void SetCooldownRemaining(SpellType spell, float cooldown_timer);

    [[nodiscard]] bool CanAfford(SpellType type, int gold, int stone, int wood, int food) const;
    bool TryCastSpell(
        SpellType type,
        Vector2 targetPos,
        int& gold,
        int& stone,
        int& wood,
        int& food,
        int& outGoldGain,
        std::string* outMessage = nullptr
    );

    void Reset();
    [[nodiscard]] const std::vector<ActiveSpellEffect>& GetActiveEffects() const;
    [[nodiscard]] std::vector<ActiveSpellEffect>& GetMutableActiveEffects();

    void DrawAnimations() const;
    void DrawTargetingPreview(SpellType selectedSpell, Vector2 mousePos) const;
    void DrawCooldownOnSlot(SpellType type, Rectangle slot) const;

private:
    int mageCount = 0;
    std::array<float, SpellCount> remainingCooldowns{};
    std::vector<ActiveSpellEffect> activeEffects;

    void ApplySpellEffect(
        SpellType type,
        Vector2 targetPos,
        int& outGoldGain,
        std::string* outMessage
    );
};

template <typename TEnemy, typename TTower>
void SpellSystem::UpdateCombat(
    float dt,
    std::vector<TEnemy>& enemies,
    std::vector<TTower>& towers,
    float* fortressHp,
    float fortressMaxHp
) {
    using namespace SpellSystemDetail;

    const float clampedDt = std::max(0.0f, dt);

    for (ActiveSpellEffect& effect : activeEffects) {
        const SpellInfo* info = TryGetSpellInfo(effect.type);
        const float radiusSq = effect.radius * effect.radius;
        const float armorRed = (info != nullptr) ? info->armorReduction : 0.0f;
        const float directDmg = (info != nullptr) ? info->directDamage : 0.0f;
        const float dps = (info != nullptr) ? info->damagePerSecond : 0.0f;
        const float dur = (info != nullptr && info->duration > 0.0f) ? info->duration : effect.duration;

        // 1. Effets instantanes au lancement
        if (!effect.instantEffectApplied) {
            if (effect.type == SpellType::INVERSION_TEMPORELLE) {
                for (TEnemy& enemy : enemies) {
                    if (!IsEnemyAlive(enemy)) {
                        continue;
                    }
                    if (DistSq(enemy.position, effect.position) <= radiusSq) {
                        InflictKnockback(enemy, effect.position, kKnockbackDistance);
                    }
                }
            } else if (effect.type == SpellType::SIPHON_VITAL && fortressHp != nullptr) {
                int hits = 0;
                for (const TEnemy& enemy : enemies) {
                    if (IsEnemyAlive(enemy) && DistSq(enemy.position, effect.position) <= radiusSq) {
                        ++hits;
                    }
                }
                if (hits > 0) {
                    const float heal = static_cast<float>(hits) * kHealPerEnemyHit;
                    *fortressHp = std::min(fortressMaxHp, *fortressHp + heal);
                }
            } else if (effect.type == SpellType::HATE_ARCANIQUE) {
                for (TTower& tower : towers) {
                    if constexpr (HasFireRateMult<TTower>::value) {
                        if (DistSq(tower.position, effect.position) <= radiusSq) {
                            tower.fireRateMultiplier *= 1.30f;
                        }
                    }
                }
            }
            effect.instantEffectApplied = true;
        }

        // 2. Degats directs immediats (hors RUNE_RESONANCE)
        if (!effect.directDamageApplied &&
            effect.type != SpellType::RUNE_RESONANCE &&
            (directDmg > 0.0f || armorRed > 0.0f || effect.type == SpellType::NOVA_CRYOGENIQUE)) {
            for (TEnemy& enemy : enemies) {
                if (!IsEnemyAlive(enemy)) {
                    continue;
                }
                if (DistSq(enemy.position, effect.position) <= radiusSq) {
                    if (directDmg > 0.0f) {
                        const float dmg = CalcRealDamage(directDmg, GetEnemyArmorSafe(enemy), armorRed);
                        ApplyEnemyDamage(enemy, dmg);
                    }
                    if (armorRed > 0.0f) {
                        if constexpr (HasCursed<TEnemy>::value) {
                            enemy.cursed = true;
                        }
                        ReduceEnemyArmorSafe(enemy, armorRed);
                    }
                    if (effect.type == SpellType::NOVA_CRYOGENIQUE) {
                        InflictSlowOrFreeze(enemy, dur > 0.0f ? dur : 3.0f, 1.0f, true);
                    }
                }
            }
            effect.directDamageApplied = true;
        }

        // 3. Rune de resonance : explosion des qu'un seuil d'ennemis traverse la zone
        if (effect.type == SpellType::RUNE_RESONANCE && !effect.directDamageApplied) {
            int inZone = 0;
            for (const TEnemy& enemy : enemies) {
                if (IsEnemyAlive(enemy) && DistSq(enemy.position, effect.position) <= radiusSq) {
                    ++inZone;
                }
            }
            if (inZone >= kRuneTriggerThreshold) {
                const float runeDmg = (directDmg > 0.0f) ? directDmg : 210.0f;
                for (TEnemy& enemy : enemies) {
                    if (!IsEnemyAlive(enemy)) {
                        continue;
                    }
                    if (DistSq(enemy.position, effect.position) <= radiusSq) {
                        const float dmg = CalcRealDamage(runeDmg, GetEnemyArmorSafe(enemy), armorRed);
                        ApplyEnemyDamage(enemy, dmg);
                    }
                }
                effect.directDamageApplied = true;
                effect.elapsed = effect.duration;
            }
        }

        // 4. Effets continus (DoT, attraction, ralentissement, brume, spectre)
        for (TEnemy& enemy : enemies) {
            if (!IsEnemyAlive(enemy)) {
                continue;
            }
            if (DistSq(enemy.position, effect.position) <= radiusSq) {
                if (dps > 0.0f) {
                    const float dmg = CalcRealDamage(dps * clampedDt, GetEnemyArmorSafe(enemy), armorRed);
                    ApplyEnemyDamage(enemy, dmg);
                }
                if (effect.type == SpellType::VORTEX || effect.type == SpellType::PUITS_GRAVITE) {
                    const float pullSpeed = (effect.type == SpellType::PUITS_GRAVITE) ? 140.0f : 95.0f;
                    PullEnemyToward(enemy, effect.position, pullSpeed * clampedDt);
                } else if (effect.type == SpellType::BLIZZARD) {
                    InflictSlowOrFreeze(enemy, dur > 0.0f ? dur : 5.0f, 0.50f, false);
                } else if (effect.type == SpellType::ESSAIM_SPECTRAL) {
                    InflictSlowOrFreeze(enemy, dur > 0.0f ? dur : 5.0f, 0.40f, false);
                } else if (effect.type == SpellType::BRUME) {
                    InflictDisorient(enemy, dur > 0.0f ? dur : 6.0f, 0.35f);
                } else if (effect.type == SpellType::SPECTRE) {
                    InflictSlowOrFreeze(enemy, 0.25f, 0.65f, false);
                }
            }
        }
    }

    Update(clampedDt);
}

template <typename TEnemy>
void SpellSystem::UpdateCombat(float dt, std::vector<TEnemy>& enemies) {
    std::vector<int> noTowers;
    UpdateCombat(dt, enemies, noTowers, nullptr, 100.0f);
}

#endif // SPELL_SYSTEM_H