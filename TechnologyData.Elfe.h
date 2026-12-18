//
// Created by pmboulnois on 09/12/2026.
//

#ifndef ELF_TECHNOLOGY_DATA_H
#define ELF_TECHNOLOGY_DATA_H

#include "TechnologyData.h"
#include <string>
#include <vector>

enum class ElfTechnologyClass {
    GREEN_SYLVAN_ECONOMY,
    RED_SYLVAN_OFFENSE,
    BLUE_SYLVAN_DEFENSE
};

enum class ElfTechnologyType {
    // 1. Classe Verte — Économie Sylvestre & Croissance Vivante (12)
    RECOLTE_SEVE_PURE,
    CROISSANCE_ACCELERE_ARBRES,
    CULTURE_BAIES_LUNAIRES,
    SENTIERS_DE_ROSEE,
    HARMONIE_AVEC_LES_BOSQUETS,
    ESSENCE_DE_FEUILLAGE,
    AMBRE_VIVANT,
    GREFFE_RACINAIRE_RAPIDE,
    RESERVES_SAISONNIERES_ELFIQUES,
    FLORAISON_ABONDANTE,
    SYMBIOSE_FORESTIERE,
    COEUR_DE_LA_FORET_ANCIENNE,

    // 2. Classe Rouge — Offensif, Archerie & Lames Sylvestres (12)
    FLECHES_DE_BOIS_DURCI,
    CORDES_EN_TENDON_FEERIQUE,
    LAMES_FEUILLES_AIGUISEES,
    VISEE_CREPUSCULAIRE,
    VENIN_DES_RONCES,
    PAS_SILENCIEUX_DES_OMBRES,
    VOLEE_DE_PRINTEMPS,
    EMBUSCADE_DES_CANOPEES,
    POINTE_ARGENTEE_LUNAIRE,
    FRAPPE_ECLAIR_SYLVESTRE,
    ESPRIT_DU_CHASSEUR_ANCIEN,
    TEMPETE_DE_FEUILLES_LAMES,

    // 3. Classe Bleue — Défense, Refuges Arbaricoles & Magie Naturelle (12)
    ECORCE_BOUCLIER_VIVANTE,
    RONCES_PROTECTRICES_ENTRELACEES,
    REFUGES_ARBARICOLES_RENFORCES,
    GUETTEURS_DE_CIME,
    VOILE_DE_BRUME_FEERIQUE,
    RACINES_ANCREES_PROFONDES,
    LUMIERE_D_ETOILE_CURATIVE,
    BARRIERE_DE_LIERRE_ARCANIQUE,
    CHANT_DES_ARBRES_GARDIENS,
    SANCTUAIRE_DE_FEUILLES_D_OR,
    AURA_DE_GAIA_PROTECTRICE,
    BOIS_SACRE_IMPERISSABLE,

    COUNT, VISÉE_CREPUSCULAIRE, VOLÉE_DE_PRINTEMPS
};

struct ElfTechnologyCost {
    int gold = 0;
    int wood = 0;
    int stone = 0;
    int food = 0;
};

struct ElfTechnologyInfo {
    ElfTechnologyType type;
    ElfTechnologyClass techClass;
    std::string name;
    std::string description;
    ElfTechnologyCost cost;
    float researchTime; // en secondes
    int classIndex;
    std::string id;
};

class ElfTechnologyDatabase {
public:
    [[nodiscard]] static const ElfTechnologyInfo& GetInfo(ElfTechnologyType type);
    [[nodiscard]] static const std::vector<ElfTechnologyInfo>& GetAllTechnologies();
    [[nodiscard]] static const ElfTechnologyInfo* Find(const std::string& id);
};

#endif // ELF_TECHNOLOGY_DATA_H