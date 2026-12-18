#include "TechnologyEffectsElfe.h"

#include <algorithm>

class TechnologyTree;

ElfTechnologyEffects::ElfTechnologyEffects() {
    ResetToDefaults();
}

void ElfTechnologyEffects::ResetToDefaults() {
    m_goldGatherMultiplier = 1.0f;
    m_woodGatherMultiplier = 1.0f;
    m_stoneGatherMultiplier = 1.0f;
    m_foodGatherMultiplier = 1.0f;
    m_treeRegrowthMultiplier = 1.0f;
    m_workerMoveSpeedMultiplier = 1.0f;
    m_buildingWoodCostReduction = 0.0f;
    m_passiveEssenceIncome = 0.0f;
    m_constructionSpeedMultiplier = 1.0f;
    m_storageCapacityMultiplier = 1.0f;
    m_researchSpeedMultiplier = 1.0f;

    m_meleeDamageBonus = 0.0f;
    m_meleeDamageMultiplier = 1.0f;
    m_rangedDamageMultiplier = 1.0f;
    m_attackSpeedMultiplier = 1.0f;
    m_rangedRangeBonus = 0.0f;
    m_critChanceBonus = 0.0f;
    m_poisonDamagePerSec = 0.0f;
    m_ambushDamageMultiplier = 1.0f;
    m_armorPenetrationFactor = 0.0f;
    m_aoeStormMultiplier = 1.0f;

    m_structureArmorBonus = 0.0f;
    m_structureHealthMultiplier = 1.0f;
    m_refugeBonusCapacity = 0.0f;
    m_thornSlowFactor = 0.0f;
    m_visionRangeBonus = 0.0f;
    m_damageReductionFactor = 0.0f;
    m_allyHealPerSec = 0.0f;
    m_wardAbsorptionFactor = 0.0f;
}

void ElfTechnologyEffects::Recalculate(const ElfTechnologyTree& tree) {
    ResetToDefaults();

    // 1. Classe Verte — Economie sylvestre et croissance vivante
    if (tree.isUnlocked("recolte_seve_pure")) {
        m_woodGatherMultiplier += 0.15f;
        m_goldGatherMultiplier += 0.10f;
    }
    if (tree.isUnlocked("croissance_accelere_arbres")) {
        m_treeRegrowthMultiplier += 0.25f;
        m_woodGatherMultiplier += 0.10f;
    }
    if (tree.isUnlocked("culture_baies_lunaires")) {
        m_foodGatherMultiplier += 0.20f;
    }
    if (tree.isUnlocked("sentiers_de_rosee")) {
        m_workerMoveSpeedMultiplier += 0.15f;
    }
    if (tree.isUnlocked("harmonie_avec_les_bosquets")) {
        m_buildingWoodCostReduction += 0.15f;
    }
    if (tree.isUnlocked("essence_de_feuillage")) {
        m_passiveEssenceIncome += 1.5f;
    }
    if (tree.isUnlocked("ambre_vivant")) {
        m_goldGatherMultiplier += 0.20f;
        m_structureArmorBonus += 2.0f;
    }
    if (tree.isUnlocked("greffe_racinaire_rapide")) {
        m_constructionSpeedMultiplier += 0.20f;
        m_structureHealthMultiplier += 0.05f;
    }
    if (tree.isUnlocked("reserves_saisonnieres_elfiques")) {
        m_storageCapacityMultiplier += 0.25f;
        m_foodGatherMultiplier += 0.10f;
    }
    if (tree.isUnlocked("floraison_abondante")) {
        m_foodGatherMultiplier += 0.25f;
        m_treeRegrowthMultiplier += 0.15f;
    }
    if (tree.isUnlocked("symbiose_forestiere")) {
        m_woodGatherMultiplier += 0.20f;
        m_foodGatherMultiplier += 0.15f;
        m_passiveEssenceIncome += 2.0f;
    }
    if (tree.isUnlocked("coeur_de_la_foret_ancienne")) {
        m_goldGatherMultiplier += 0.25f;
        m_woodGatherMultiplier += 0.25f;
        m_foodGatherMultiplier += 0.20f;
        m_researchSpeedMultiplier += 0.20f;
    }

    // 2. Classe Rouge — Offensif, archerie et lames sylvestres
    if (tree.isUnlocked("fleches_de_bois_durci")) {
        m_rangedDamageMultiplier += 0.15f;
    }
    if (tree.isUnlocked("cordes_en_tendon_feerique")) {
        m_attackSpeedMultiplier += 0.15f;
        m_rangedRangeBonus += 1.5f;
    }
    if (tree.isUnlocked("lames_feuilles_aiguisees")) {
        m_meleeDamageBonus += 3.0f;
        m_meleeDamageMultiplier += 0.10f;
    }
    if (tree.isUnlocked("visee_crepusculaire")) {
        m_critChanceBonus += 0.15f;
    }
    if (tree.isUnlocked("venin_des_ronces")) {
        m_poisonDamagePerSec += 4.0f;
    }
    if (tree.isUnlocked("pas_silencieux_des_ombres")) {
        m_attackSpeedMultiplier += 0.15f;
        m_ambushDamageMultiplier += 0.10f;
    }
    if (tree.isUnlocked("volee_de_printemps")) {
        m_rangedDamageMultiplier += 0.20f;
        m_attackSpeedMultiplier += 0.10f;
    }
    if (tree.isUnlocked("embuscade_des_canopees")) {
        m_ambushDamageMultiplier += 0.30f;
    }
    if (tree.isUnlocked("pointe_argentee_lunaire")) {
        m_armorPenetrationFactor += 0.25f;
        m_rangedDamageMultiplier += 0.15f;
    }
    if (tree.isUnlocked("frappe_eclair_sylvestre")) {
        m_attackSpeedMultiplier += 0.25f;
        m_meleeDamageMultiplier += 0.15f;
    }
    if (tree.isUnlocked("esprit_du_chasseur_ancien")) {
        m_critChanceBonus += 0.20f;
        m_rangedRangeBonus += 2.0f;
        m_meleeDamageBonus += 5.0f;
    }
    if (tree.isUnlocked("tempete_de_feuilles_lames")) {
        m_aoeStormMultiplier += 0.35f;
        m_rangedDamageMultiplier += 0.20f;
        m_meleeDamageMultiplier += 0.20f;
    }

    // 3. Classe Bleue — Defense, refuges arbaricoles et magie naturelle
    if (tree.isUnlocked("ecorce_bouclier_vivante")) {
        m_structureArmorBonus += 3.0f;
        m_damageReductionFactor += 0.05f;
    }
    if (tree.isUnlocked("ronces_protectrices_entrelacees")) {
        m_thornSlowFactor += 0.20f;
        m_poisonDamagePerSec += 2.0f;
    }
    if (tree.isUnlocked("refuges_arbaricoles_renforces")) {
        m_refugeBonusCapacity += 2.0f;
        m_structureHealthMultiplier += 0.15f;
    }
    if (tree.isUnlocked("guetteurs_de_cime")) {
        m_visionRangeBonus += 3.5f;
        m_rangedRangeBonus += 1.0f;
    }
    if (tree.isUnlocked("voile_de_brume_feerique")) {
        m_damageReductionFactor += 0.12f;
    }
    if (tree.isUnlocked("racines_ancrees_profondes")) {
        m_structureHealthMultiplier += 0.25f;
        m_structureArmorBonus += 4.0f;
    }
    if (tree.isUnlocked("lumiere_d_etoile_curative")) {
        m_allyHealPerSec += 3.0f;
    }
    if (tree.isUnlocked("barriere_de_lierre_arcanique")) {
        m_wardAbsorptionFactor += 0.15f;
        m_structureHealthMultiplier += 0.15f;
    }
    if (tree.isUnlocked("chant_des_arbres_gardiens")) {
        m_damageReductionFactor += 0.10f;
        m_thornSlowFactor += 0.15f;
    }
    if (tree.isUnlocked("sanctuaire_de_feuilles_d_or")) {
        m_allyHealPerSec += 5.0f;
        m_structureArmorBonus += 5.0f;
    }
    if (tree.isUnlocked("aura_de_gaia_protectrice")) {
        m_damageReductionFactor += 0.15f;
        m_wardAbsorptionFactor += 0.15f;
        m_allyHealPerSec += 4.0f;
    }
    if (tree.isUnlocked("bois_sacre_imperissable")) {
        m_structureHealthMultiplier += 0.35f;
        m_structureArmorBonus += 8.0f;
        m_wardAbsorptionFactor += 0.20f;
        m_thornSlowFactor += 0.20f;
    }

    m_buildingWoodCostReduction = std::clamp(m_buildingWoodCostReduction, 0.0f, 0.75f);
    m_critChanceBonus = std::clamp(m_critChanceBonus, 0.0f, 0.85f);
    m_armorPenetrationFactor = std::clamp(m_armorPenetrationFactor, 0.0f, 0.90f);
    m_thornSlowFactor = std::clamp(m_thornSlowFactor, 0.0f, 0.85f);
    m_damageReductionFactor = std::clamp(m_damageReductionFactor, 0.0f, 0.85f);
    m_wardAbsorptionFactor = std::clamp(m_wardAbsorptionFactor, 0.0f, 0.85f);
}