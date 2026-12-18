//
// Created by pmboulnois on 09/12/2026.
//
#include "technologyTree.Elfe.h"

ElfTechnologyTree::ElfTechnologyTree()
    : rootName("Clairiere ancestrale") {
    initializeTree();
}

void ElfTechnologyTree::initializeTree() {
    technologies.clear();

    // =========================================================================
    // 1. CLASSE VERTE — ECONOMIE SYLVESTRE & CROISSANCE VIVANTE (12)
    // =========================================================================
    technologies["recolte_seve_pure"] = {
        "recolte_seve_pure",
        "Recolte de seve pure",
        "Extrais une seve doree sans blesser l'arbre, augmentant le rendement de bois et d'or sylvestre.",
        ElfTechCategory::SYLVAN_ECONOMY,
        false,
        {}
    };
    technologies["croissance_accelere_arbres"] = {
        "croissance_accelere_arbres",
        "Croissance acceleree des arbres",
        "Stimule la vitalite des bosquets afin d'accelerer la regeneration des ressources ligneuses.",
        ElfTechCategory::SYLVAN_ECONOMY,
        false,
        { "recolte_seve_pure" }
    };
    technologies["culture_baies_lunaires"] = {
        "culture_baies_lunaires",
        "Culture de baies lunaires",
        "Cultive des baies nourrissantes sous la lune, augmentant la production de nourriture.",
        ElfTechCategory::SYLVAN_ECONOMY,
        false,
        { "recolte_seve_pure" }
    };
    technologies["sentiers_de_rosee"] = {
        "sentiers_de_rosee",
        "Sentiers de rosee",
        "Trace des chemins humides qui accroissent la vitesse de deplacement des travailleurs en foret.",
        ElfTechCategory::SYLVAN_ECONOMY,
        false,
        { "croissance_accelere_arbres" }
    };
    technologies["harmonie_avec_les_bosquets"] = {
        "harmonie_avec_les_bosquets",
        "Harmonie avec les bosquets",
        "Reduit le cout en bois des constructions elfiques grace a la cooperation des esprits sylvestres.",
        ElfTechCategory::SYLVAN_ECONOMY,
        false,
        { "culture_baies_lunaires" }
    };
    technologies["essence_de_feuillage"] = {
        "essence_de_feuillage",
        "Essence de feuillage",
        "Condense l'energie des feuilles anciennes pour generer un supplement de ressources a chaque cycle.",
        ElfTechCategory::SYLVAN_ECONOMY,
        false,
        { "sentiers_de_rosee", "harmonie_avec_les_bosquets" }
    };
    technologies["ambre_vivant"] = {
        "ambre_vivant",
        "Ambre vivant",
        "Faconne de l'ambre resistant qui sert de materiau noble et accroit les gains d'or.",
        ElfTechCategory::SYLVAN_ECONOMY,
        false,
        { "essence_de_feuillage" }
    };
    technologies["greffe_racinaire_rapide"] = {
        "greffe_racinaire_rapide",
        "Greffe racinaire rapide",
        "Accelere l'ancrage et l'achevement des structures vivantes et refuges sylvestres.",
        ElfTechCategory::SYLVAN_ECONOMY,
        false,
        { "essence_de_feuillage" }
    };
    technologies["reserves_saisonnieres_elfiques"] = {
        "reserves_saisonnieres_elfiques",
        "Reserves saisonnieres elfiques",
        "Preserve les recoltes contre les aleas des vagues, augmentant la capacite de stockage et de vivres.",
        ElfTechCategory::SYLVAN_ECONOMY,
        false,
        { "ambre_vivant" }
    };
    technologies["floraison_abondante"] = {
        "floraison_abondante",
        "Floraison abondante",
        "Declenche une floraison fertile qui multiplie le rendement des sources de nourriture et de seve.",
        ElfTechCategory::SYLVAN_ECONOMY,
        false,
        { "greffe_racinaire_rapide" }
    };
    technologies["symbiose_forestiere"] = {
        "symbiose_forestiere",
        "Symbiose forestiere",
        "Relie etroitement l'economie du clan a la foret entiere pour un gain continu sur toutes les ressources.",
        ElfTechCategory::SYLVAN_ECONOMY,
        false,
        { "reserves_saisonnieres_elfiques", "floraison_abondante" }
    };
    technologies["coeur_de_la_foret_ancienne"] = {
        "coeur_de_la_foret_ancienne",
        "Coeur de la foret ancienne",
        "Eveille le coeur ancestral de la foret, maximisant l'efficacite economique et la prosperite du peuple elfe.",
        ElfTechCategory::SYLVAN_ECONOMY,
        false,
        { "symbiose_forestiere" }
    };

    // =========================================================================
    // 2. CLASSE ROUGE — OFFENSIF, ARCHERIE & LAMES SYLVESTRES (12)
    // =========================================================================
    technologies["fleches_de_bois_durci"] = {
        "fleches_de_bois_durci",
        "Fleches de bois durci",
        "Durcit les futs au feu doux et a la resine pour accroitre les degats des archers elfiques.",
        ElfTechCategory::SYLVAN_MILITARY,
        false,
        {}
    };
    technologies["cordes_en_tendon_feerique"] = {
        "cordes_en_tendon_feerique",
        "Cordes en tendon feerique",
        "Tisse des cordes souples et resistantes qui augmentent la cadence de tir et la portee des arcs.",
        ElfTechCategory::SYLVAN_MILITARY,
        false,
        { "fleches_de_bois_durci" }
    };
    technologies["lames_feuilles_aiguisees"] = {
        "lames_feuilles_aiguisees",
        "Lames-feuilles aiguisees",
        "Affute les tranchants elfiques en forme de feuille pour des frappes rapides et precises au corps-a-corps.",
        ElfTechCategory::SYLVAN_MILITARY,
        false,
        { "fleches_de_bois_durci" }
    };
    technologies["visee_crepusculaire"] = {
        "visee_crepusculaire",
        "Visee crepusculaire",
        "Entraine les tireurs a frapper les points faibles au crepuscule, augmentant les chances de coup critique.",
        ElfTechCategory::SYLVAN_MILITARY,
        false,
        { "cordes_en_tendon_feerique" }
    };
    technologies["venin_des_ronces"] = {
        "venin_des_ronces",
        "Venin des ronces",
        "Enduit les pointes et lames d'un extrait de ronces qui inflige des degats sur la duree aux ennemis.",
        ElfTechCategory::SYLVAN_MILITARY,
        false,
        { "lames_feuilles_aiguisees" }
    };
    technologies["pas_silencieux_des_ombres"] = {
        "pas_silencieux_des_ombres",
        "Pas silencieux des ombres",
        "Permet aux unites offensives de se faufiler sans bruit et d'augmenter leur vitesse d'attaque.",
        ElfTechCategory::SYLVAN_MILITARY,
        false,
        { "visee_crepusculaire", "venin_des_ronces" }
    };
    technologies["volee_de_printemps"] = {
        "volee_de_printemps",
        "Volee de printemps",
        "Libere des salves rapides et groupees qui submergent les groupes d'adversaires.",
        ElfTechCategory::SYLVAN_MILITARY,
        false,
        { "pas_silencieux_des_ombres" }
    };
    technologies["embuscade_des_canopees"] = {
        "embuscade_des_canopees",
        "Embuscade des canopees",
        "Les attaques lancees depuis les abords boises infligent de lourds degats bonus d'ouverture.",
        ElfTechCategory::SYLVAN_MILITARY,
        false,
        { "pas_silencieux_des_ombres" }
    };
    technologies["pointe_argentee_lunaire"] = {
        "pointe_argentee_lunaire",
        "Pointe argentee lunaire",
        "Benit les projectiles sous la lumiere lunaire pour percer les armures et defenses lourdes.",
        ElfTechCategory::SYLVAN_MILITARY,
        false,
        { "volee_de_printemps" }
    };
    technologies["frappe_eclair_sylvestre"] = {
        "frappe_eclair_sylvestre",
        "Frappe eclair sylvestre",
        "Impregne les frappes d'une vivacite foudroyante, accelerant fortement l'enchainement des coups.",
        ElfTechCategory::SYLVAN_MILITARY,
        false,
        { "embuscade_des_canopees" }
    };
    technologies["esprit_du_chasseur_ancien"] = {
        "esprit_du_chasseur_ancien",
        "Esprit du chasseur ancien",
        "Invoque l'instinct des anciens chasseurs pour decupler la precision et la puissance offensive.",
        ElfTechCategory::SYLVAN_MILITARY,
        false,
        { "pointe_argentee_lunaire", "frappe_eclair_sylvestre" }
    };
    technologies["tempete_de_feuilles_lames"] = {
        "tempete_de_feuilles_lames",
        "Tempete de feuilles-lames",
        "Dechaine un tourbillon tranchant de feuilles et de traits qui ravage les lignes ennemies.",
        ElfTechCategory::SYLVAN_MILITARY,
        false,
        { "esprit_du_chasseur_ancien" }
    };

    // =========================================================================
    // 3. CLASSE BLEUE — DEFENSE, REFUGES ARBARICOLES & MAGIE NATURELLE (12)
    // =========================================================================
    technologies["ecorce_bouclier_vivante"] = {
        "ecorce_bouclier_vivante",
        "Ecorce bouclier vivante",
        "Recouvre les defenseurs et structures d'une ecorce epaisse qui absorbe une partie des degats.",
        ElfTechCategory::SYLVAN_DEFENSE,
        false,
        {}
    };
    technologies["ronces_protectrices_entrelacees"] = {
        "ronces_protectrices_entrelacees",
        "Ronces protectrices entrelacees",
        "Tisse des fourres epineux autour des positions cles pour ralentir et blesser les assaillants.",
        ElfTechCategory::SYLVAN_DEFENSE,
        false,
        { "ecorce_bouclier_vivante" }
    };
    technologies["refuges_arbaricoles_renforces"] = {
        "refuges_arbaricoles_renforces",
        "Refuges arboricoles renforces",
        "Consolide la charpente vivante des Refuges Arbaricoles, augmentant leur resistance et leur accueil.",
        ElfTechCategory::SYLVAN_DEFENSE,
        false,
        { "ecorce_bouclier_vivante" }
    };
    technologies["guetteurs_de_cime"] = {
        "guetteurs_de_cime",
        "Guetteurs de cime",
        "Place des sentinelles dans les hautes branches pour elargir le champ de vision et la portee defensive.",
        ElfTechCategory::SYLVAN_DEFENSE,
        false,
        { "ronces_protectrices_entrelacees" }
    };
    technologies["voile_de_brume_feerique"] = {
        "voile_de_brume_feerique",
        "Voile de brume feerique",
        "Deploie une brume argentee qui brouille la visee ennemie et reduit les degats subis.",
        ElfTechCategory::SYLVAN_DEFENSE,
        false,
        { "refuges_arbaricoles_renforces" }
    };
    technologies["racines_ancrees_profondes"] = {
        "racines_ancrees_profondes",
        "Racines ancrees profondes",
        "Enfonce les racines profondement dans le sol pour accroitre la solidite des fortifications naturelles.",
        ElfTechCategory::SYLVAN_DEFENSE,
        false,
        { "guetteurs_de_cime", "voile_de_brume_feerique" }
    };
    technologies["lumiere_d_etoile_curative"] = {
        "lumiere_d_etoile_curative",
        "Lumiere d'etoile curative",
        "Canalise la lueur stellaire pour regenerer progressivement la sante des allies proches.",
        ElfTechCategory::SYLVAN_DEFENSE,
        false,
        { "racines_ancrees_profondes" }
    };
    technologies["barriere_de_lierre_arcanique"] = {
        "barriere_de_lierre_arcanique",
        "Barriere de lierre arcanique",
        "Tisse un rempart de lierre enchante capable d'absorber et de repousser les assauts.",
        ElfTechCategory::SYLVAN_DEFENSE,
        false,
        { "racines_ancrees_profondes" }
    };
    technologies["chant_des_arbres_gardiens"] = {
        "chant_des_arbres_gardiens",
        "Chant des arbres gardiens",
        "Resonne dans les frondaisons pour renforcer la tenacite des unites et defenses de zone.",
        ElfTechCategory::SYLVAN_DEFENSE,
        false,
        { "lumiere_d_etoile_curative" }
    };
    technologies["sanctuaire_de_feuilles_d_or"] = {
        "sanctuaire_de_feuilles_d_or",
        "Sanctuaire de feuilles d'or",
        "Consacre la zone defensive par des feuilles dorees qui augmentent la resistance et la regeneration.",
        ElfTechCategory::SYLVAN_DEFENSE,
        false,
        { "barriere_de_lierre_arcanique" }
    };
    technologies["aura_de_gaia_protectrice"] = {
        "aura_de_gaia_protectrice",
        "Aura de Gaia protectrice",
        "Enveloppe le territoire d'une aura protectrice qui protege durablement l'ensemble des forces elfiques.",
        ElfTechCategory::SYLVAN_DEFENSE,
        false,
        { "chant_des_arbres_gardiens", "sanctuaire_de_feuilles_d_or" }
    };
    technologies["bois_sacre_imperissable"] = {
        "bois_sacre_imperissable",
        "Bois sacre imperissable",
        "Eveille la protection supreme du bois sacre, conferant une resilience exceptionnelle face aux pires assauts.",
        ElfTechCategory::SYLVAN_DEFENSE,
        false,
        { "aura_de_gaia_protectrice" }
    };
}

bool ElfTechnologyTree::isUnlocked(const std::string& techId) const {
    const auto it = technologies.find(techId);
    if (it == technologies.end()) {
        return false;
    }
    return it->second.isUnlocked;
}

bool ElfTechnologyTree::canUnlock(const std::string& techId) const {
    const auto it = technologies.find(techId);
    if (it == technologies.end()) {
        return false;
    }
    if (it->second.isUnlocked) {
        return false;
    }
    for (const auto& prereqId : it->second.prerequisites) {
        if (!isUnlocked(prereqId)) {
            return false;
        }
    }
    return true;
}
bool ElfTechnologyTree::unlockTechnology(const std::string& techId) {
    if (!canUnlock(techId)) {
        return false;
    }
    technologies[techId].isUnlocked = true;
    return true;
}