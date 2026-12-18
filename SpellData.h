#ifndef SPELL_DATA_H
#define SPELL_DATA_H

#include <string>
#include <vector>

enum class SpellType {
    METEORES,
    BLIZZARD,
    BOUCLIER_ARCANIQUE,
    TRANSMUTATION_OR,
    SPECTRE,
    CHAINE_ECLAIRS,
    VORTEX,
    MUR_FEU,
    HATE_ARCANIQUE,
    MALEDICTION,
    BRUME,
    PUITS_GRAVITE,
    INVERSION_TEMPORELLE,
    SIPHON_VITAL,
    NOVA_CRYOGENIQUE,
    ESSAIM_SPECTRAL,
    RUNE_RESONANCE,
    FIREBALL,
    COUNT
};

struct SpellCost {
    int gold = 0;
    int stone = 0;
    int wood = 0;
    int food = 0;
};

struct SpellInfo {
    SpellType type = SpellType::METEORES;
    std::string name;
    std::string description;
    SpellCost cost;
    float cooldown = 20.0f;         // Temps de recharge total (en secondes)

    float directDamage = 0.0f;      // Dégâts directs (impact / explosion)
    float damagePerSecond = 0.0f;   // Dégâts continus par seconde
    float duration = 0.0f;          // Durée de l'effet en secondes
    float armorReduction = 0.0f;    // Réduction d'armure (ex: 0.50f = -50%)
    float radius = 0.0f;
    float damage = 0.0f;
};

class SpellDatabase {
public:
    [[nodiscard]] static const SpellInfo& GetInfo(SpellType type);
    [[nodiscard]] static const std::vector<SpellInfo>& GetAllSpells();
};

#endif