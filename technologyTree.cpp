//
// Created by pmboulnois on 18/11/2026.
//

#include "technologyTree.h"

#include <iostream>

TechnologyTree::TechnologyTree()
    : rootName("Organisation primitive") {
    initializeTree();
}

void TechnologyTree::initializeTree() {
    technologies.clear();

    // ============================================================
    // 1. CLASSE VERTE — ÉCONOMIE & RESSOURCES (ECONOMY)
    // ============================================================
    technologies["extraction_surface"] = {
        "extraction_surface", "Extraction de surface",
        "Permet de récolter facilement les filons de minerais affleurant à la croûte terrestre afin d'assurer un premier apport rapide en matières premières sans creuser en profondeur.",
        TechCategory::ECONOMY, false, {"organisation_primitive"}
    };
    technologies["sylviculture_optimisee"] = {
        "sylviculture_optimisee", "Sylviculture optimisée",
        "Améliore la gestion et l'exploitation des forêts grâce à des coupes planifiées et un renouvellement plus rapide du bois.",
        TechCategory::ECONOMY, false, {"extraction_surface"}
    };
    technologies["carrieres_outillees"] = {
        "carrieres_outillees", "Carrières outillées",
        "Équipe les travailleurs d'outils plus performants pour extraire la pierre et les matériaux de construction avec un meilleur rendement.",
        TechCategory::ECONOMY, false, {"sylviculture_optimisee"}
    };
    technologies["commercants_itinerants"] = {
        "commercants_itinerants", "Commerçants itinérants",
        "Ouvre les premières routes d'échange avec des marchands ambulants pour écouler les surplus et acquérir des ressources manquantes.",
        TechCategory::ECONOMY, false, {"carrieres_outillees"}
    };
    technologies["rationnement_tactique"] = {
        "rationnement_tactique", "Rationnement tactique",
        "Optimise la répartition des vivres et des réserves afin de limiter le gaspillage et de soutenir l'activité plus longtemps en période tendue.",
        TechCategory::ECONOMY, false, {"commercants_itinerants"}
    };
    technologies["cartographie_commerciale"] = {
        "cartographie_commerciale", "Cartographie commerciale",
        "Établit des cartes précises des voies d'approvisionnement et des marchés, réduisant les temps de trajet et sécurisant les échanges.",
        TechCategory::ECONOMY, false, {"rationnement_tactique"}
    };
    // 7e nœud : relié à Cartographie commerciale + embranchement Organisation primitive
    technologies["fourneaux_ameliores"] = {
        "fourneaux_ameliores", "Fourneaux améliorés",
        "Élève la température et l'efficacité des fours pour fondre les métaux plus vite et avec moins de combustible.",
        TechCategory::ECONOMY, false, {"cartographie_commerciale", "organisation_primitive"}
    };
    technologies["outils_acier_trempe"] = {
        "outils_acier_trempe", "Outils en acier trempé",
        "Dote les artisans et ouvriers d'équipements résistants qui s'usent moins vite et accélèrent la production.",
        TechCategory::ECONOMY, false, {"fourneaux_ameliores"}
    };
    technologies["standardisation_monnaies"] = {
        "standardisation_monnaies", "Standardisation des monnaies",
        "Unifie le poids, la valeur et la frappe des pièces pour fluidifier les transactions et stabiliser l'économie.",
        TechCategory::ECONOMY, false, {"outils_acier_trempe"}
    };
    technologies["optimisation_recoltes"] = {
        "optimisation_recoltes", "Optimisation des récoltes",
        "Perfectionne les techniques agricoles et d'irrigation afin d'augmenter significativement le rendement des cultures.",
        TechCategory::ECONOMY, false, {"standardisation_monnaies"}
    };
    technologies["logistique_militaire"] = {
        "logistique_militaire", "Logistique militaire",
        "Structure l'acheminement des vivres, munitions et renforts vers les troupes pour maintenir leur efficacité opérationnelle.",
        TechCategory::ECONOMY, false, {"optimisation_recoltes"}
    };
    technologies["maitrise_or_alchimique"] = {
        "maitrise_or_alchimique", "Maîtrise de l'or alchimique",
        "Allie savoir-faire économique et transmutation avancée pour générer de précieuses ressources aurifères à haut rendement.",
        TechCategory::ECONOMY, false, {"logistique_militaire"}
    };

    // ============================================================
    // 2. CLASSE ROUGE — OFFENSIF & COMBAT (MILITARY)
    // ============================================================
    technologies["pointes_fleches_durcies"] = {
        "pointes_fleches_durcies", "Pointes de flèches durcies",
        "Renforce la tête des projectiles afin d'accroître leur pénétration face aux armures légères et intermédiaires.",
        TechCategory::MILITARY, false, {"organisation_primitive"}
    };
    technologies["brise_boucliers"] = {
        "brise_boucliers", "Brise-boucliers",
        "Équipe les combattants d'armes et de techniques conçues pour fendre ou faire céder les défenses des unités adverses.",
        TechCategory::MILITARY, false, {"pointes_fleches_durcies"}
    };
    technologies["fanions_ralliement"] = {
        "fanions_ralliement", "Fanions de ralliement",
        "Déploie des étendards visibles sur le champ de bataille pour regrouper les troupes, maintenir la cohésion et stimuler le moral.",
        TechCategory::MILITARY, false, {"brise_boucliers"}
    };
    technologies["graisses_inflammables"] = {
        "graisses_inflammables", "Graisses inflammables",
        "Produit des enduits combustibles à appliquer sur les armes ou projectiles pour embraser les cibles et semer la confusion.",
        TechCategory::MILITARY, false, {"fanions_ralliement"}
    };
    technologies["construction_pieux"] = {
        "construction_pieux", "Construction de pieux",
        "Permet d'ériger rapidement des palissades et pieux défensifs ou de barrage pour freiner les assauts ennemis.",
        TechCategory::MILITARY, false, {"graisses_inflammables"}
    };
    technologies["guet_base"] = {
        "guet_base", "Guet de base",
        "Met en place des postes d'observation et de surveillance pour détecter plus tôt les mouvements adverses et éviter les surprises.",
        TechCategory::MILITARY, false, {"construction_pieux"}
    };
    // 7e nœud : relié à Guet de base + embranchement Organisation primitive
    technologies["poudre_noire_explosive"] = {
        "poudre_noire_explosive", "Poudre noire explosive",
        "Introduit des charges explosives capables de briser des obstacles, d'ouvrir des brèches et d'infliger de lourds dégâts de zone.",
        TechCategory::MILITARY, false, {"guet_base", "organisation_primitive"}
    };
    technologies["entrainement_veterans"] = {
        "entrainement_veterans", "Entraînement des vétérans",
        "Élève le niveau de discipline et de maîtrise martiale des troupes expérimentées pour en faire des unités d'élite.",
        TechCategory::MILITARY, false, {"poudre_noire_explosive"}
    };
    technologies["tactiques_embuscade"] = {
        "tactiques_embuscade", "Tactiques d'embuscade",
        "Développe des manœuvres de dissimulation et d'attaque surprise pour frapper l'ennemi lorsqu'il est vulnérable ou désorganisé.",
        TechCategory::MILITARY, false, {"entrainement_veterans"}
    };
    technologies["fonderie_precision"] = {
        "fonderie_precision", "Fonderie de précision",
        "Perfectionne le moulage et l'usinage des pièces métalliques afin d'obtenir un armement plus fiable et plus meurtrier.",
        TechCategory::MILITARY, false, {"tactiques_embuscade"}
    };
    technologies["balistique_avancee"] = {
        "balistique_avancee", "Balistique avancée",
        "Affine la portée, la trajectoire et la puissance des armes de tir et de siège pour frapper plus loin et plus juste.",
        TechCategory::MILITARY, false, {"fonderie_precision"}
    };
    technologies["affutage_lames"] = {
        "affutage_lames", "Affûtage des lames",
        "Optimise l'aiguisage et l'entretien des armes tranchantes pour maximiser les dégâts au corps à corps.",
        TechCategory::MILITARY, false, {"balistique_avancee"}
    };

    // ============================================================
    // 3. CLASSE BLEUE — DÉFENSE, FORTIFICATIONS & ARCANES (DEFENSE)
    // ============================================================
    technologies["herissons_anti_cavalerie"] = {
        "herissons_anti_cavalerie", "Hérissons anti-cavalerie",
        "Installe des obstacles hérissés de pointes pour briser les charges de cavalerie et canaliser les assaillants.",
        TechCategory::DEFENSE, false, {"organisation_primitive"}
    };
    technologies["gonds_renforces"] = {
        "gonds_renforces", "Gonds renforcés",
        "Consolide les attaches et mécanismes des portes et herses afin qu'elles résistent mieux aux béliers et aux tentatives d'effraction.",
        TechCategory::DEFENSE, false, {"herissons_anti_cavalerie"}
    };
    technologies["egouts_fortifies"] = {
        "egouts_fortifies", "Égouts fortifiés",
        "Sécurise les conduits souterrains par des grilles et défenses pour empêcher les infiltrations tout en conservant des accès discrets.",
        TechCategory::DEFENSE, false, {"gonds_renforces"}
    };
    technologies["eclaireurs_remparts"] = {
        "eclaireurs_remparts", "Éclaireurs de remparts",
        "Positionne des guetteurs aguerris le long des murailles pour repérer les engins de siège, les sapes et les assauts coordonnés.",
        TechCategory::DEFENSE, false, {"egouts_fortifies"}
    };
    technologies["renforcement_structurel"] = {
        "renforcement_structurel", "Renforcement structurel",
        "Ajoute des contreforts, poutres et consolidations pour accroître la solidité globale des bâtiments et des défenses.",
        TechCategory::DEFENSE, false, {"eclaireurs_remparts"}
    };
    technologies["reseau_communication"] = {
        "reseau_communication", "Réseau de communication",
        "Met en place un système de signaux et de transmissions rapides entre les postes pour coordonner la défense en temps réel.",
        TechCategory::DEFENSE, false, {"renforcement_structurel"}
    };
    // 7e nœud : relié à Réseau de communication + embranchement Organisation primitive
    technologies["maitrise_arcanique"] = {
        "maitrise_arcanique", "Maîtrise arcanique",
        "Éveille et canalise les énergies arcaniques pour alimenter des protections et des mécanismes défensifs non conventionnels.",
        TechCategory::DEFENSE, false, {"reseau_communication", "organisation_primitive"}
    };
    technologies["architecture_renforcee"] = {
        "architecture_renforcee", "Architecture renforcée",
        "Intègre des principes de construction avancés afin d'ériger des ouvrages capables d'encaisser des assauts prolongés.",
        TechCategory::DEFENSE, false, {"maitrise_arcanique"}
    };
    technologies["alchimie_fer"] = {
        "alchimie_fer", "Alchimie fer",
        "Combine procédés alchimiques et métallurgie du fer pour produire des blindages et renforts d'une résistance supérieure.",
        TechCategory::DEFENSE, false, {"architecture_renforcee"}
    };
    technologies["bouclier_energetique_reactif"] = {
        "bouclier_energetique_reactif", "Bouclier énergétique réactif",
        "Déploie une barrière arcanique qui s'active ou se renforce face aux impacts pour absorber une partie des chocs.",
        TechCategory::DEFENSE, false, {"alchimie_fer"}
    };
    technologies["champ_stase_defensif"] = {
        "champ_stase_defensif", "Champ de stase défensif",
        "Projette une zone de confinement ou de ralentissement afin de contenir les assaillants et freiner leur progression.",
        TechCategory::DEFENSE, false, {"bouclier_energetique_reactif"}
    };
    technologies["citadelle_impenetrable"] = {
        "citadelle_impenetrable", "Citadelle impénétrable",
        "Représente l'apogée des défenses et des arcanes, transformant le bastion en une forteresse extrêmement difficile à prendre.",
        TechCategory::DEFENSE, false, {"champ_stase_defensif"}
    };
}

bool TechnologyTree::canUnlock(const std::string& techId) const {
    auto it = technologies.find(techId);
    if (it == technologies.end()) {
        return false;
    }

    const Technology& tech = it->second;
    if (tech.isUnlocked) {
        return false;
    }

    for (const auto& preq : tech.prerequisites) {
        if (preq != "organisation_primitive" && !isUnlocked(preq)) {
            return false;
        }
    }

    return true;
}

bool TechnologyTree::unlockTechnology(const std::string& techId) {
    auto it = technologies.find(techId);
    if (it == technologies.end()) {
        std::cout << "Technologie introuvable : " << techId << std::endl;
        return false;
    }

    Technology& tech = it->second;
    if (tech.isUnlocked) {
        std::cout << "Technologie déjà débloquée : " << tech.name << std::endl;
        return false;
    }

    if (!canUnlock(techId)) {
        std::cout << "Prérequis non remplis pour : " << tech.name << std::endl;
        return false;
    }

    tech.isUnlocked = true;
    std::cout << "Technologie débloquée avec succès : " << tech.name << std::endl;
    return true;
}

bool TechnologyTree::isUnlocked(const std::string& techId) const {
    auto it = technologies.find(techId);
    if (it != technologies.end()) {
        return it->second.isUnlocked;
    }
    return false;
}