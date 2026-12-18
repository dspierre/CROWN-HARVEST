//
// Created by pmboulnois on 19/11/2026.
//
#include "TechnologyEffects.h"
#include "technologyTree.h"

#include <algorithm>

TechnologyEffects::TechnologyEffects() {
    ResetToDefaults();
}

void TechnologyEffects::ResetToDefaults() {
    m_goldGatherMultiplier = 1.0f;
    m_woodGatherMultiplier = 1.0f;
    m_stoneGatherMultiplier = 1.0f;
    m_foodGatherMultiplier = 1.0f;
    m_productionSpeedMultiplier = 1.0f;
    m_tradeEfficiencyMultiplier = 1.0f;
    m_resourceUpkeepReduction = 0.0f;
    m_researchSpeedMultiplier = 1.0f;

    m_meleeDamageBonus = 0.0f;
    m_meleeDamageMultiplier = 1.0f;
    m_rangedDamageMultiplier = 1.0f;
    m_rangedRangeBonus = 0.0f;
    m_shieldBreakerMultiplier = 1.0f;
    m_fireDamageBonus = 0.0f;
    m_explosiveDamageMultiplier = 1.0f;
    m_unitMoraleBonus = 0.0f;
    m_ambushDamageMultiplier = 1.0f;
    m_visionRangeBonus = 0.0f;

    m_structureArmorBonus = 0.0f;
    m_structureHealthMultiplier = 1.0f;
    m_gateResistanceMultiplier = 1.0f;
    m_cavalryDefenseMultiplier = 1.0f;
    m_arcaneWardReduction = 0.0f;
    m_stasisSlowFactor = 0.0f;
}

void TechnologyEffects::Recalculate(const TechnologyTree& tree) {
    ResetToDefaults();

    // ============================================================
    // 1. CLASSE VERTE — ÉCONOMIE & RESSOURCES
    // ============================================================
    if (tree.isUnlocked("extraction_surface")) {
        m_goldGatherMultiplier += 0.15f;
        m_stoneGatherMultiplier += 0.10f;
    }
    if (tree.isUnlocked("sylviculture_optimisee")) {
        m_woodGatherMultiplier += 0.20f;
    }
    if (tree.isUnlocked("carrieres_outillees")) {
        m_stoneGatherMultiplier += 0.20f;
    }
    if (tree.isUnlocked("commercants_itinerants")) {
        m_tradeEfficiencyMultiplier += 0.15f;
    }
    if (tree.isUnlocked("rationnement_tactique")) {
        m_resourceUpkeepReduction += 0.15f;
    }
    if (tree.isUnlocked("cartographie_commerciale")) {
        m_tradeEfficiencyMultiplier += 0.20f;
    }
    if (tree.isUnlocked("fourneaux_ameliores")) {
        m_productionSpeedMultiplier += 0.15f;
        m_goldGatherMultiplier += 0.10f;
    }
    if (tree.isUnlocked("outils_acier_trempe")) {
        m_productionSpeedMultiplier += 0.20f;
        m_goldGatherMultiplier += 0.10f;
        m_woodGatherMultiplier += 0.10f;
        m_stoneGatherMultiplier += 0.10f;
    }
    if (tree.isUnlocked("standardisation_monnaies")) {
        m_tradeEfficiencyMultiplier += 0.25f;
        m_goldGatherMultiplier += 0.15f;
    }
    if (tree.isUnlocked("optimisation_recoltes")) {
        m_foodGatherMultiplier += 0.25f;
    }
    if (tree.isUnlocked("logistique_militaire")) {
        m_resourceUpkeepReduction += 0.20f;
        m_productionSpeedMultiplier += 0.10f;
    }
    if (tree.isUnlocked("maitrise_or_alchimique")) {
        m_goldGatherMultiplier += 0.35f;
        m_researchSpeedMultiplier += 0.15f;
    }

    // ============================================================
    // 2. CLASSE ROUGE — OFFENSIF & COMBAT
    // ============================================================
    if (tree.isUnlocked("pointes_fleches_durcies")) {
        m_rangedDamageMultiplier += 0.15f;
    }
    if (tree.isUnlocked("brise_boucliers")) {
        m_shieldBreakerMultiplier += 0.25f;
        m_meleeDamageBonus += 2.0f;
    }
    if (tree.isUnlocked("fanions_ralliement")) {
        m_unitMoraleBonus += 15.0f;
    }
    if (tree.isUnlocked("graisses_inflammables")) {
        m_fireDamageBonus += 6.0f;
    }
    if (tree.isUnlocked("construction_pieux")) {
        m_cavalryDefenseMultiplier += 0.15f;
        m_structureHealthMultiplier += 0.05f;
    }
    if (tree.isUnlocked("guet_base")) {
        m_visionRangeBonus += 3.0f;
    }
    if (tree.isUnlocked("poudre_noire_explosive")) {
        m_explosiveDamageMultiplier += 0.30f;
    }
    if (tree.isUnlocked("entrainement_veterans")) {
        m_meleeDamageMultiplier += 0.15f;
        m_rangedDamageMultiplier += 0.15f;
        m_unitMoraleBonus += 15.0f;
    }
    if (tree.isUnlocked("tactiques_embuscade")) {
        m_ambushDamageMultiplier += 0.30f;
    }
    if (tree.isUnlocked("fonderie_precision")) {
        m_meleeDamageBonus += 5.0f;
        m_explosiveDamageMultiplier += 0.15f;
    }
    if (tree.isUnlocked("balistique_avancee")) {
        m_rangedDamageMultiplier += 0.20f;
        m_rangedRangeBonus += 2.5f;
    }
    if (tree.isUnlocked("affutage_lames")) {
        m_meleeDamageBonus += 7.0f;
        m_meleeDamageMultiplier += 0.15f;
    }

    // ============================================================
    // 3. CLASSE BLEUE — DÉFENSE, FORTIFICATIONS & ARCANES
    // ============================================================
    if (tree.isUnlocked("herissons_anti_cavalerie")) {
        m_cavalryDefenseMultiplier += 0.25f;
    }
    if (tree.isUnlocked("gonds_renforces")) {
        m_gateResistanceMultiplier += 0.25f;
    }
    if (tree.isUnlocked("egouts_fortifies")) {
        m_structureHealthMultiplier += 0.10f;
        m_visionRangeBonus += 1.5f;
    }
    if (tree.isUnlocked("eclaireurs_remparts")) {
        m_visionRangeBonus += 4.0f;
    }
    if (tree.isUnlocked("renforcement_structurel")) {
        m_structureHealthMultiplier += 0.20f;
        m_structureArmorBonus += 3.0f;
    }
    if (tree.isUnlocked("reseau_communication")) {
        m_unitMoraleBonus += 10.0f;
        m_visionRangeBonus += 2.0f;
    }
    if (tree.isUnlocked("maitrise_arcanique")) {
        m_arcaneWardReduction += 0.10f;
        m_researchSpeedMultiplier += 0.10f;
    }
    if (tree.isUnlocked("architecture_renforcee")) {
        m_structureHealthMultiplier += 0.25f;
        m_structureArmorBonus += 6.0f;
        m_gateResistanceMultiplier += 0.20f;
    }
    if (tree.isUnlocked("alchimie_fer")) {
        m_structureArmorBonus += 8.0f;
        m_arcaneWardReduction += 0.10f;
    }
    if (tree.isUnlocked("bouclier_energetique_reactif")) {
        m_arcaneWardReduction += 0.15f;
    }
    if (tree.isUnlocked("champ_stase_defensif")) {
        m_stasisSlowFactor += 0.35f;
    }
    if (tree.isUnlocked("citadelle_impenetrable")) {
        m_structureHealthMultiplier += 0.35f;
        m_structureArmorBonus += 10.0f;
        m_gateResistanceMultiplier += 0.35f;
        m_arcaneWardReduction += 0.15f;
    }

    // Bornage de sécurité pour les pourcentages/facteurs
    m_resourceUpkeepReduction = std::clamp(m_resourceUpkeepReduction, 0.0f, 0.85f);
    m_arcaneWardReduction = std::clamp(m_arcaneWardReduction, 0.0f, 0.85f);
    m_stasisSlowFactor = std::clamp(m_stasisSlowFactor, 0.0f, 0.90f);
}