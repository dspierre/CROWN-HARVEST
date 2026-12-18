#include "TechnologyData.h"

#include <stdexcept>

const std::vector<TechnologyInfo>& TechnologyDatabase::GetAllTechnologies() {
    static const std::vector<TechnologyInfo> kTechnologies = {
        // ============================================================
        // 1. CLASSE VERTE — ÉCONOMIE & RESSOURCES (12)
        // ============================================================
        {
            TechnologyType::EXTRACTION_SURFACE,
            TechnologyClass::GREEN_ECONOMY,
            "Extraction de surface",
            "Ameliore la recolte initiale de minerais en surface.",
            {40, 20, 0, 0},
            5.0f
        },
        {
            TechnologyType::SYLVICULTURE_OPTIMISEE,
            TechnologyClass::GREEN_ECONOMY,
            "Sylviculture optimisee",
            "Augmente le rendement de coupe de bois des paysans.",
            {35, 30, 0, 0},
            5.0f
        },
        {
            TechnologyType::CARRIERES_OUTILLEES,
            TechnologyClass::GREEN_ECONOMY,
            "Carrieres outillees",
            "Accelere l'extraction de pierre dans les carrieres.",
            {50, 25, 10, 0},
            6.0f
        },
        {
            TechnologyType::COMMERCANTS_ITINERANTS,
            TechnologyClass::GREEN_ECONOMY,
            "Commercants itinerants",
            "Genere un bonus d'or regulier lors des echanges.",
            {60, 20, 0, 15},
            7.0f
        },
        {
            TechnologyType::RATIONNEMENT_TACTIQUE,
            TechnologyClass::GREEN_ECONOMY,
            "Rationnement tactique",
            "Reduit la consommation de nourriture entre les vagues.",
            {45, 15, 0, 25},
            6.0f
        },
        {
            TechnologyType::CARTOGRAPHIE_COMMERCIALE,
            TechnologyClass::GREEN_ECONOMY,
            "Cartographie commerciale",
            "Optimise les routes d'approvisionnement et gains d'or.",
            {80, 40, 20, 0},
            8.0f
        },
        {
            TechnologyType::FOURNEAUX_AMELIORES,
            TechnologyClass::GREEN_ECONOMY,
            "Fourneaux ameliores",
            "Augmente le rendement de transformation des ressources.",
            {90, 30, 40, 0},
            9.0f
        },
        {
            TechnologyType::OUTILS_ACIER_TREMPE,
            TechnologyClass::GREEN_ECONOMY,
            "Outils en acier trempe",
            "Renforce l'efficacite de tous les outils de recolte.",
            {110, 50, 50, 0},
            10.0f
        },
        {
            TechnologyType::STANDARDISATION_MONNAIES,
            TechnologyClass::GREEN_ECONOMY,
            "Standardisation des monnaies",
            "Augmente les revenus d'or sur les eliminations et echanges.",
            {130, 40, 30, 20},
            11.0f
        },
        {
            TechnologyType::OPTIMISATION_RECOLTES,
            TechnologyClass::GREEN_ECONOMY,
            "Optimisation des recoltes",
            "Augmente fortement la production agricole et de ressources.",
            {140, 70, 50, 40},
            12.0f
        },
        {
            TechnologyType::LOGISTIQUE_MILITAIRE,
            TechnologyClass::GREEN_ECONOMY,
            "Logistique militaire",
            "Fluidifie le ravitaillement et reduit les couts d'entretien.",
            {160, 80, 60, 30},
            13.0f
        },
        {
            TechnologyType::MAITRISE_OR_ALCHIMIQUE,
            TechnologyClass::GREEN_ECONOMY,
            "Maitrise de l'or alchimique",
            "Maximise les gains d'or et l'efficacite economique globale.",
            {200, 90, 80, 50},
            15.0f
        },

        // ============================================================
        // 2. CLASSE ROUGE — OFFENSIF & COMBAT (12)
        // ============================================================
        {
            TechnologyType::POINTES_FLECHES_DURCIES,
            TechnologyClass::RED_OFFENSE,
            "Pointes de fleches durcies",
            "Augmente les degats des attaques a distance et tours.",
            {45, 30, 0, 0},
            5.0f
        },
        {
            TechnologyType::BRISE_BOUCLIERS,
            TechnologyClass::RED_OFFENSE,
            "Brise-boucliers",
            "Inflige des degats supplementaires aux ennemis proteges.",
            {55, 20, 20, 0},
            6.0f
        },
        {
            TechnologyType::FANIONS_RALLIEMENT,
            TechnologyClass::RED_OFFENSE,
            "Fanions de ralliement",
            "Ameliore la cadence et la coordination des unites alliees.",
            {50, 25, 0, 15},
            6.0f
        },
        {
            TechnologyType::GRAISSES_INFLAMMABLES,
            TechnologyClass::RED_OFFENSE,
            "Graisses inflammables",
            "Ajoute des degats incendiaires sur les cibles.",
            {70, 35, 15, 0},
            7.0f
        },
        {
            TechnologyType::CONSTRUCTION_PIEUX,
            TechnologyClass::RED_OFFENSE,
            "Construction de pieux",
            "Renforce les pieux offensifs le long des voies d'attaque.",
            {65, 50, 20, 0},
            7.0f
        },
        {
            TechnologyType::GUET_BASE,
            TechnologyClass::RED_OFFENSE,
            "Guet de base",
            "Ameliore la detection et la portee d'engagement des tours.",
            {75, 30, 25, 0},
            8.0f
        },
        {
            TechnologyType::POUDRE_NOIRE_EXPLOSIVE,
            TechnologyClass::RED_OFFENSE,
            "Poudre noire explosive",
            "Augmente la puissance explosive des tirs lourds.",
            {100, 40, 45, 0},
            9.0f
        },
        {
            TechnologyType::ENTRAINEMENT_VETERANS,
            TechnologyClass::RED_OFFENSE,
            "Entrainement de veterans",
            "Augmente la puissance d'attaque des troupes experimentees.",
            {115, 45, 30, 30},
            10.0f
        },
        {
            TechnologyType::TACTIQUES_EMBUSCADE,
            TechnologyClass::RED_OFFENSE,
            "Tactiques d'embuscade",
            "Inflige de lourds degats sur les premieres frappes.",
            {125, 55, 35, 0},
            11.0f
        },
        {
            TechnologyType::FONDERIE_PRECISION,
            TechnologyClass::RED_OFFENSE,
            "Fonderie de precision",
            "Affine la precision des projectiles et reduit les ratés.",
            {145, 60, 65, 0},
            12.0f
        },
        {
            TechnologyType::BALISTIQUE_AVANCEE,
            TechnologyClass::RED_OFFENSE,
            "Balistique avancee",
            "Augmente nettement la portee et la velocite des projectiles.",
            {170, 75, 70, 0},
            13.0f
        },
        {
            TechnologyType::AFFUTAGE_LAMES,
            TechnologyClass::RED_OFFENSE,
            "Affutage des lames",
            "Maximise les degats tranchants et critiques au combat.",
            {210, 80, 80, 40},
            15.0f
        },

        // ============================================================
        // 3. CLASSE BLEUE — DÉFENSE, FORTIFICATIONS & ARCANES (12)
        // ============================================================
        {
            TechnologyType::HERISSONS_ANTI_CAVALERIE,
            TechnologyClass::BLUE_DEFENSE,
            "Herissons anti-cavalerie",
            "Ralentit et blesse les charges rapides ennemies.",
            {45, 25, 25, 0},
            5.0f
        },
        {
            TechnologyType::GONDS_RENFORCES,
            TechnologyClass::BLUE_DEFENSE,
            "Gonds renforces",
            "Augmente la resistance des portes et points d'acces.",
            {50, 20, 35, 0},
            6.0f
        },
        {
            TechnologyType::EGOUTS_FORTIFIES,
            TechnologyClass::BLUE_DEFENSE,
            "Egouts fortifies",
            "Securise les passages souterrains et limite les infiltrations.",
            {60, 25, 40, 0},
            6.0f
        },
        {
            TechnologyType::ECLAIREURS_REMPARTS,
            TechnologyClass::BLUE_DEFENSE,
            "Eclaireurs des remparts",
            "Offre une meilleure anticipation des vagues entrantes.",
            {65, 30, 30, 15},
            7.0f
        },
        {
            TechnologyType::RENFORCEMENT_STRUCTUREL,
            TechnologyClass::BLUE_DEFENSE,
            "Renforcement structurel",
            "Augmente la solidite globale des structures defensives.",
            {80, 35, 55, 0},
            8.0f
        },
        {
            TechnologyType::RESEAU_COMMUNICATION,
            TechnologyClass::BLUE_DEFENSE,
            "Reseau de communication",
            "Synchronise les defenses et accelere les reactions.",
            {90, 40, 40, 15},
            8.0f
        },
        {
            TechnologyType::MAITRISE_ARCANIQUE,
            TechnologyClass::BLUE_DEFENSE,
            "Maitrise arcanique",
            "Renforce les defenses magiques et les tours des arcanes.",
            {110, 45, 45, 20},
            10.0f
        },
        {
            TechnologyType::ARCHITECTURE_RENFORCEE,
            TechnologyClass::BLUE_DEFENSE,
            "Architecture renforcee",
            "Offre une resistance superieure aux impacts lourds.",
            {130, 50, 80, 0},
            11.0f
        },
        {
            TechnologyType::ALCHIMIE_FER,
            TechnologyClass::BLUE_DEFENSE,
            "Alchimie du fer",
            "Durcit les alliages defensifs contre les degats physiques.",
            {145, 55, 85, 20},
            12.0f
        },
        {
            TechnologyType::BOUCLIER_ENERGETIQUE_REACTIF,
            TechnologyClass::BLUE_DEFENSE,
            "Bouclier energetique reactif",
            "Ajoute une barriere protectrice reactive face aux assauts.",
            {165, 60, 80, 30},
            13.0f
        },
        {
            TechnologyType::CHAMP_STASE_DEFENSIF,
            TechnologyClass::BLUE_DEFENSE,
            "Champ de stase defensif",
            "Freine les menaces proches de la zone fortifiee.",
            {185, 70, 95, 35},
            14.0f
        },
        {
            TechnologyType::CITADELLE_IMPENETRABLE,
            TechnologyClass::BLUE_DEFENSE,
            "Citadelle impenetrable",
            "Offre la fortification ultime pour proteger la base.",
            {220, 90, 120, 50},
            16.0f
        }
    };

    return kTechnologies;
}

const TechnologyInfo& TechnologyDatabase::GetInfo(TechnologyType type) {
    const auto& techs = GetAllTechnologies();
    for (const auto& tech : techs) {
        if (tech.type == type) {
            return tech;
        }
    }
    throw std::out_of_range("TechnologyDatabase::GetInfo : type de technologie invalide");
}