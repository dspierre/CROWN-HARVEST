#include "SpellData.h"

#include <stdexcept>

namespace {

const std::vector<SpellInfo>& BuildSpells() {
    static const std::vector<SpellInfo> spells = {
        {
            SpellType::METEORES,
            "Tempête de Météores",
            "Frappe une zone ciblée en infligeant de lourds dégâts directs aux groupes d'ennemis et aux boss.",
            SpellCost{ 100, 50, 0, 0 },
            45.0f, // cooldown
            240.0f, // directDamage
            0.0f,   // damagePerSecond
            0.0f,   // duration
            0.0f    // armorReduction
        },
        {
            SpellType::BLIZZARD,
            "Blizzard / Gel",
            "Ralentit ou fige drastiquement la vitesse des ennemis dans une zone ciblée pendant 5 secondes.",
            SpellCost{ 80, 0, 40, 0 },
            30.0f,
            35.0f,
            15.0f,
            5.0f,
            0.0f
        },
        {
            SpellType::BOUCLIER_ARCANIQUE,
            "Bouclier Arcanique",
            "Absorbe l'intégralité des dégâts subis par la forteresse ou une section de remparts pendant 8 secondes.",
            SpellCost{ 60, 60, 0, 0 },
            40.0f,
            0.0f,
            0.0f,
            8.0f,
            0.0f
        },
        {
            SpellType::TRANSMUTATION_OR,
            "Transmutation d'Or",
            "Convertit de l'énergie magique en +75 pièces d'or instantanées pour financer vos défenses.",
            SpellCost{ 0, 0, 50, 50 },
            60.0f,
            0.0f,
            0.0f,
            0.0f,
            0.0f
        },
        {
            SpellType::SPECTRE,
            "Invocation de Spectre",
            "Matérialise un leurre spectral sur la route pour retenir et distraire la première ligne ennemie pendant 6 secondes.",
            SpellCost{ 40, 0, 0, 30 },
            25.0f,
            0.0f,
            0.0f,
            6.0f,
            0.0f
        },
        {
            SpellType::CHAINE_ECLAIRS,
            "Chaîne d'Éclairs",
            "Libère un arc électrique qui rebondit sur 5 cibles successives en infligeant des dégâts fulgurants.",
            SpellCost{ 90, 40, 0, 0 },
            20.0f,
            95.0f,
            0.0f,
            0.0f,
            0.0f
        },
        {
            SpellType::VORTEX,
            "Vortex Temporel",
            "Crée une faille qui aspire et regroupe les ennemis vers son centre, bloquant leur progression pendant 4 secondes.",
            SpellCost{ 110, 60, 0, 0 },
            50.0f,
            0.0f,
            25.0f,
            4.0f,
            0.0f
        },
        {
            SpellType::MUR_FEU,
            "Mur de Feu",
            "Trace une barrière enflammée sur la route, infligeant des dégâts continus aux unités qui la traversent.",
            SpellCost{ 50, 0, 70, 0 },
            35.0f,
            0.0f,
            45.0f,
            5.0f,
            0.0f
        },
        {
            SpellType::HATE_ARCANIQUE,
            "Hâte Arcanique",
            "Augmente la cadence de tir de toutes les tours adjacentes de +30 % pendant 6 secondes.",
            SpellCost{ 80, 0, 0, 50 },
            30.0f,
            0.0f,
            0.0f,
            6.0f,
            0.0f
        },
        {
            SpellType::MALEDICTION,
            "Malédiction de Ruine",
            "Réduit l'armure de la cible ou du boss de 50 % pendant 8 secondes, augmentant les dégâts subis.",
            SpellCost{ 90, 40, 0, 0 },
            40.0f,
            30.0f,
            0.0f,
            8.0f,
            0.50f
        },
        {
            SpellType::BRUME,
            "Brume d'Illusion",
            "Crée des spectres illusoires qui brouillent les pistes et désorientent les ennemis, réduisant leur cadence d'attaque.",
            SpellCost{ 60, 0, 40, 0 },
            35.0f,
            0.0f,
            0.0f,
            6.0f,
            0.0f
        },
        {
            SpellType::PUITS_GRAVITE,
            "Puits de gravité",
            "Attire tous les ennemis d'une large zone vers un point fixe pour maximiser l'efficacité des dégâts de zone.",
            SpellCost{ 100, 50, 0, 0 },
            45.0f,
            20.0f,
            20.0f,
            4.0f,
            0.0f
        },
        {
            SpellType::INVERSION_TEMPORELLE,
            "Inversion temporelle",
            "Fait reculer instantanément tous les ennemis d'une portion de chemin en arrière.",
            SpellCost{ 120, 70, 0, 0 },
            55.0f,
            0.0f,
            0.0f,
            0.0f,
            0.0f
        },
        {
            SpellType::SIPHON_VITAL,
            "Siphon vital",
            "Absorbe l'énergie des ennemis présents dans une zone pour restaurer des points de vie à la forteresse.",
            SpellCost{ 80, 0, 0, 50 },
            50.0f,
            40.0f,
            0.0f,
            0.0f,
            0.0f
        },
        {
            SpellType::NOVA_CRYOGENIQUE,
            "Nova cryogénique",
            "Déclenche une onde de choc glacée circulaire qui fige sur place tous les ennemis proches pendant 3 secondes.",
            SpellCost{ 95, 50, 0, 0 },
            40.0f,
            60.0f,
            0.0f,
            3.0f,
            0.0f
        },
        {
            SpellType::ESSAIM_SPECTRAL,
            "Essaim spectral",
            "Libère des corbeaux fantômes qui harcèlent la première ligne ennemie et réduisent leur vitesse de 40 % pendant 5 secondes.",
            SpellCost{ 70, 0, 0, 40 },
            30.0f,
            25.0f,
            18.0f,
            5.0f,
            0.0f
        },
        {
            SpellType::RUNE_RESONANCE,
            "Rune de résonance",
            "Trace un glyphe explosif au sol qui inflige des dégâts massifs dès qu'un seuil d'ennemis le traverse.",
            SpellCost{ 85, 50, 0, 0 },
            35.0f,
            210.0f,
            0.0f,
            10.0f,
            0.0f
        }
    };
    return spells;
}

} // namespace

const std::vector<SpellInfo>& SpellDatabase::GetAllSpells() {
    return BuildSpells();
}

const SpellInfo& SpellDatabase::GetInfo(SpellType type) {
    const auto& spells = BuildSpells();
    for (const auto& spell : spells) {
        if (spell.type == type) {
            return spell;
        }
    }
    throw std::out_of_range("SpellType inconnu dans SpellDatabase::GetInfo");
}