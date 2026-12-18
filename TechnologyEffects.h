#pragma once

#include "TechnologyData.h"

class TechnologyTree;

class TechnologyEffects {
public:
    TechnologyEffects();

    // Recalcule l'ensemble des effets à partir de l'état courant de l'arbre technologique
    void Recalculate(const TechnologyTree& tree);

    // --- Effets Économie & Ressources (Classe Verte) ---
    float GetGoldGatherMultiplier() const { return m_goldGatherMultiplier; }
    float GetWoodGatherMultiplier() const { return m_woodGatherMultiplier; }
    float GetStoneGatherMultiplier() const { return m_stoneGatherMultiplier; }
    float GetFoodGatherMultiplier() const { return m_foodGatherMultiplier; }
    float GetProductionSpeedMultiplier() const { return m_productionSpeedMultiplier; }
    float GetTradeEfficiencyMultiplier() const { return m_tradeEfficiencyMultiplier; }
    float GetResourceUpkeepReduction() const { return m_resourceUpkeepReduction; } // ex: 0.15f = -15% de gaspillage/entretien
    float GetResearchSpeedMultiplier() const { return m_researchSpeedMultiplier; }

    // --- Effets Offensif & Combat (Classe Rouge) ---
    float GetMeleeDamageBonus() const { return m_meleeDamageBonus; }           // Bonus additif
    float GetMeleeDamageMultiplier() const { return m_meleeDamageMultiplier; } // Multiplicateur
    float GetRangedDamageMultiplier() const { return m_rangedDamageMultiplier; }
    float GetRangedRangeBonus() const { return m_rangedRangeBonus; }
    float GetShieldBreakerMultiplier() const { return m_shieldBreakerMultiplier; }
    float GetFireDamageBonus() const { return m_fireDamageBonus; }
    float GetExplosiveDamageMultiplier() const { return m_explosiveDamageMultiplier; }
    float GetUnitMoraleBonus() const { return m_unitMoraleBonus; }
    float GetAmbushDamageMultiplier() const { return m_ambushDamageMultiplier; }
    float GetVisionRangeBonus() const { return m_visionRangeBonus; }

    // --- Effets Défense, Fortifications & Arcanes (Classe Bleue) ---
    float GetStructureArmorBonus() const { return m_structureArmorBonus; }
    float GetStructureHealthMultiplier() const { return m_structureHealthMultiplier; }
    float GetGateResistanceMultiplier() const { return m_gateResistanceMultiplier; }
    float GetCavalryDefenseMultiplier() const { return m_cavalryDefenseMultiplier; }
    float GetArcaneWardReduction() const { return m_arcaneWardReduction; } // ex: 0.20f = -20% dégâts subis
    float GetStasisSlowFactor() const { return m_stasisSlowFactor; }       // ex: 0.35f = ralentissement de 35%

private:
    void ResetToDefaults();

    // Économie
    float m_goldGatherMultiplier = 1.0f;
    float m_woodGatherMultiplier = 1.0f;
    float m_stoneGatherMultiplier = 1.0f;
    float m_foodGatherMultiplier = 1.0f;
    float m_productionSpeedMultiplier = 1.0f;
    float m_tradeEfficiencyMultiplier = 1.0f;
    float m_resourceUpkeepReduction = 0.0f;
    float m_researchSpeedMultiplier = 1.0f;

    // Offensif
    float m_meleeDamageBonus = 0.0f;
    float m_meleeDamageMultiplier = 1.0f;
    float m_rangedDamageMultiplier = 1.0f;
    float m_rangedRangeBonus = 0.0f;
    float m_shieldBreakerMultiplier = 1.0f;
    float m_fireDamageBonus = 0.0f;
    float m_explosiveDamageMultiplier = 1.0f;
    float m_unitMoraleBonus = 0.0f;
    float m_ambushDamageMultiplier = 1.0f;
    float m_visionRangeBonus = 0.0f;

    // Défense & Arcanes
    float m_structureArmorBonus = 0.0f;
    float m_structureHealthMultiplier = 1.0f;
    float m_gateResistanceMultiplier = 1.0f;
    float m_cavalryDefenseMultiplier = 1.0f;
    float m_arcaneWardReduction = 0.0f;
    float m_stasisSlowFactor = 0.0f;
};
