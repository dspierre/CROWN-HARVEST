#pragma once

#include <vector>
#include "raylib.h"
#include "SpellData.h"
#include "SpellIcons.h"

struct Spell {
    SpellType type = SpellType::COUNT;
    float cooldown = 5.0f;
    float cooldownTimer = 0.0f;
};

struct SimpleEnemyTarget {
    const char* name = "Ennemi";
    Vector2 position = { 0.0f, 0.0f };
    float hp = 100.0f;
    float armor = 0.0f; // Ex: 0.20f pour 20% d'armure
    bool cursed = false;
};

namespace SpellCombat {

    void UpdateAllSpells(std::vector<Spell>& spells, float dt);
    bool TryCastSpell(Spell& spell);
    // Retire les PV de l'ennemi selon le sort et retourne les degats reels infliges
    float ApplySpellToEnemy(const Spell& spell, SimpleEnemyTarget& enemy);
    // Affiche la case du sort, son cooldown et les degats contre l'ennemi si survole
    void DrawSpellCardAndEnemyDamage(
        const Spell& spell,
        const SpellIcons& icons,
        Rectangle slot,
        float time,
        const SimpleEnemyTarget* targetEnemy
    );

} // namespace SpellCombat