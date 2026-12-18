#include "spellCombat.h"
#include "SpellTargetEnemy.h"
#include "raymath.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace {

float ComputeArmorMitigation(float baseArmor, bool cursed, SpellType type) {
    float armor = std::clamp(baseArmor, 0.0f, 0.85f);
    if (cursed) {
        armor = std::clamp(armor * 0.75f, 0.0f, 0.85f);
    }
    if (type == SpellType::CHAINE_ECLAIRS) {
        armor *= 0.5f; // L eclair traverse partiellement l armure
    }
    return std::clamp(armor, 0.0f, 0.85f);
}

float ComputeBaseSpellDamage(SpellType type) {
    switch (type) {
        case SpellType::METEORES:         return 85.0f;
        case SpellType::CHAINE_ECLAIRS:   return 55.0f;
        case SpellType::MUR_FEU:          return 60.0f;
        case SpellType::SPECTRE:          return 70.0f;
        case SpellType::ESSAIM_SPECTRAL:  return 45.0f;
        case SpellType::RUNE_RESONANCE:   return 65.0f;
        case SpellType::BLIZZARD:         return 30.0f;
        case SpellType::VORTEX:           return 25.0f;
        case SpellType::MALEDICTION:      return 20.0f;
        case SpellType::PUITS_GRAVITE:    return 40.0f;
        case SpellType::NOVA_CRYOGENIQUE: return 35.0f;
        case SpellType::SIPHON_VITAL:     return 30.0f;
        default:                          return 0.0f;
    }
}

float ComputeDamageAgainstEnemy(SpellType type, const SpellTargetEnemy& enemy) {
    const float rawDamage = ComputeBaseSpellDamage(type);
    if (rawDamage <= 0.0f || !enemy.IsAlive()) {
        return 0.0f;
    }
    const float effectiveArmor = ComputeArmorMitigation(enemy.armor, enemy.cursed, type);
    return std::max(0.0f, rawDamage * (1.0f - effectiveArmor));
}

} // namespace

bool CastSpellOnEnemy(Spell& spell, Vector2 castPos, SpellTargetEnemy& enemy, float radius) {
    if (!SpellCombat::TryCastSpell(spell) || radius <= 0.0f) {
        return false;
    }
    if (Vector2Distance(castPos, enemy.position) <= radius) {
        const float dmg = ComputeDamageAgainstEnemy(spell.type, enemy);
        enemy.ApplyDamage(dmg);
    }
    return true;
}

namespace SpellCombat {

void UpdateAllSpells(std::vector<Spell>& spells, float dt) {
    if (dt <= 0.0f) return;
    for (Spell& spell : spells) {
        if (spell.cooldownTimer > 0.0f) {
            spell.cooldownTimer = std::max(0.0f, spell.cooldownTimer - dt);
        }
    }
}

bool TryCastSpell(Spell& spell) {
    if (spell.cooldownTimer > 0.0f || spell.type == SpellType::COUNT) {
        return false;
    }
    spell.cooldownTimer = std::max(0.0f, spell.cooldown);
    return true;
}

float ApplySpellToEnemy(const Spell& spell, SimpleEnemyTarget& enemy) {
    if (enemy.hp <= 0.0f) {
        return 0.0f;
    }
    const float rawDamage = ComputeBaseSpellDamage(spell.type);
    if (rawDamage <= 0.0f) {
        return 0.0f;
    }
    const float effectiveArmor = ComputeArmorMitigation(enemy.armor, enemy.cursed, spell.type);
    const float realDamage = std::max(0.0f, rawDamage * (1.0f - effectiveArmor));
    enemy.hp = std::max(0.0f, enemy.hp - realDamage);
    return realDamage;
}

void DrawSpellCardAndEnemyDamage(
    const Spell& spell,
    const SpellIcons& icons,
    Rectangle slot,
    float time,
    const SimpleEnemyTarget* targetEnemy
) {
    const bool ready = (spell.cooldownTimer <= 0.0f);
    DrawRectangleRec(slot, Color{ 38, 46, 62, 235 });
    DrawRectangleLinesEx(slot, 1.5f, ready ? GOLD : GRAY);

    const Rectangle iconRect = {
        slot.x + 6.0f,
        slot.y + 6.0f,
        slot.width - 12.0f,
        slot.width - 12.0f
    };
    icons.DrawSpellIcon(spell.type, iconRect, time, ready ? 1.0f : 0.45f);

    if (!ready) {
        char cdBuf[32];
        std::snprintf(cdBuf, sizeof(cdBuf), "%.1fs", spell.cooldownTimer);
        DrawText(cdBuf, static_cast<int>(slot.x + 8.0f), static_cast<int>(slot.y + 8.0f), 14, ORANGE);
    }

    if (targetEnemy != nullptr && targetEnemy->hp > 0.0f) {
        const float rawDamage = ComputeBaseSpellDamage(spell.type);
        const float effectiveArmor = ComputeArmorMitigation(targetEnemy->armor, targetEnemy->cursed, spell.type);
        const float previewDmg = std::max(0.0f, rawDamage * (1.0f - effectiveArmor));
        char dmgBuf[48];
        std::snprintf(dmgBuf, sizeof(dmgBuf), "Dgt: %.0f", previewDmg);
        DrawText(
            dmgBuf,
            static_cast<int>(slot.x + 8.0f),
            static_cast<int>(slot.y + slot.height - 20.0f),
            14,
            Color{ 255, 140, 110, 255 }
        );
    }
}

} // namespace SpellCombat