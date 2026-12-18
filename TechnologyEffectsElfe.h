#pragma once

#include "TechnologyData.Elfe.h"
#include "technologyTree.Elfe.h"

class ElfTechnologyEffects {
public:
    ElfTechnologyEffects();

    void Recalculate(const ElfTechnologyTree& tree);

    // --- Économie Sylvestre (Vert) ---
    float GetGoldGatherMultiplier() const { return m_goldGatherMultiplier; }
    float GetWoodGatherMultiplier() const { return m_woodGatherMultiplier; }
    float GetStoneGatherMultiplier() const { return m_stoneGatherMultiplier; }
    float GetFoodGatherMultiplier() const { return m_foodGatherMultiplier; }
    float GetTreeRegrowthMultiplier() const { return m_treeRegrowthMultiplier; }
    float GetWorkerMoveSpeedMultiplier() const { return m_workerMoveSpeedMultiplier; }
    float GetBuildingWoodCostReduction() const { return m_buildingWoodCostReduction; }
    float GetPassiveEssenceIncome() const { return m_passiveEssenceIncome; }
    float GetConstructionSpeedMultiplier() const { return m_constructionSpeedMultiplier; }
    float GetStorageCapacityMultiplier() const { return m_storageCapacityMultiplier; }
    float GetResearchSpeedMultiplier() const { return m_researchSpeedMultiplier; }

    // --- Offensif Sylvestre (Rouge) ---
    float GetMeleeDamageBonus() const { return m_meleeDamageBonus; }
    float GetMeleeDamageMultiplier() const { return m_meleeDamageMultiplier; }
    float GetRangedDamageMultiplier() const { return m_rangedDamageMultiplier; }
    float GetAttackSpeedMultiplier() const { return m_attackSpeedMultiplier; }
    float GetRangedRangeBonus() const { return m_rangedRangeBonus; }
    float GetCritChanceBonus() const { return m_critChanceBonus; }
    float GetPoisonDamagePerSec() const { return m_poisonDamagePerSec; }
    float GetAmbushDamageMultiplier() const { return m_ambushDamageMultiplier; }
    float GetArmorPenetrationFactor() const { return m_armorPenetrationFactor; }
    float GetAoeStormMultiplier() const { return m_aoeStormMultiplier; }

    // --- Défense & Magie Naturelle (Bleu) ---
    float GetStructureArmorBonus() const { return m_structureArmorBonus; }
    float GetStructureHealthMultiplier() const { return m_structureHealthMultiplier; }
    float GetRefugeBonusCapacity() const { return m_refugeBonusCapacity; }
    float GetThornSlowFactor() const { return m_thornSlowFactor; }
    float GetVisionRangeBonus() const { return m_visionRangeBonus; }
    float GetDamageReductionFactor() const { return m_damageReductionFactor; }
    float GetAllyHealPerSec() const { return m_allyHealPerSec; }
    float GetWardAbsorptionFactor() const { return m_wardAbsorptionFactor; }

private:
    void ResetToDefaults();

    float m_goldGatherMultiplier = 1.0f;
    float m_woodGatherMultiplier = 1.0f;
    float m_stoneGatherMultiplier = 1.0f;
    float m_foodGatherMultiplier = 1.0f;
    float m_treeRegrowthMultiplier = 1.0f;
    float m_workerMoveSpeedMultiplier = 1.0f;
    float m_buildingWoodCostReduction = 0.0f;
    float m_passiveEssenceIncome = 0.0f;
    float m_constructionSpeedMultiplier = 1.0f;
    float m_storageCapacityMultiplier = 1.0f;
    float m_researchSpeedMultiplier = 1.0f;

    float m_meleeDamageBonus = 0.0f;
    float m_meleeDamageMultiplier = 1.0f;
    float m_rangedDamageMultiplier = 1.0f;
    float m_attackSpeedMultiplier = 1.0f;
    float m_rangedRangeBonus = 0.0f;
    float m_critChanceBonus = 0.0f;
    float m_poisonDamagePerSec = 0.0f;
    float m_ambushDamageMultiplier = 1.0f;
    float m_armorPenetrationFactor = 0.0f;
    float m_aoeStormMultiplier = 1.0f;

    float m_structureArmorBonus = 0.0f;
    float m_structureHealthMultiplier = 1.0f;
    float m_refugeBonusCapacity = 0.0f;
    float m_thornSlowFactor = 0.0f;
    float m_visionRangeBonus = 0.0f;
    float m_damageReductionFactor = 0.0f;
    float m_allyHealPerSec = 0.0f;
    float m_wardAbsorptionFactor = 0.0f;
};