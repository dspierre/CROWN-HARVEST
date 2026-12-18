//
// Created by pmboulnois on 25/11/2026.
//

#pragma once

#include <vector>
#include "raylib.h"
#include "BuildingData.h"
#include "BuildingSystem.h"
#include "EnemyManager.h"
#include "TowerManager.h"
#include "TowerPlacementRule.h"
#include "EcranSelectionPeuple.h"

enum class CampaignId {
    HOMMES = 0,
    ELFES  = 1,
    NAINS  = 2,
    CHAOS  = 3
};

struct CampaignConfig {
    CampaignId id = CampaignId::HOMMES;
    int levelStartId = 1;
    const char* campaignName = "Campagne des Hommes";

    // Bonus / Malus par peuple
    float farmFoodMultiplier = 1.0f;
    float buildingGoldCostMultiplier = 1.0f;
    float woodGatherMultiplier = 1.0f;
    float buildingHpMultiplier = 1.0f;
    float stoneGatherMultiplier = 1.0f;
    float towerDamageMultiplier = 1.0f;
    bool allowCavalry = true;
    float unitDamageMultiplier = 1.0f;
    int bonusGoldPerKill = 0;
    float farmOutputMultiplier = 1.0f;
};

struct GameState {
    int screenWidth = 1280;
    int screenHeight = 720;
    bool openChaosShopRequested = false;
    int gold = 1000;
    int wood = 1000;
    int stone = 1000;
    int food = 1000;
    int wheat = 1000;
    int flourSacks = 0;
    int bread = 0;
    int lives = 12;
    int maxPopulation = 10;

    bool millUnlocked = false;
    bool bakeryUnlocked = false;

    bool wavesStarted = false;
    float unitSpeedMultiplier = 1.0f;

    float limitBannerTimer = 0.0f;
    const char* limitBannerMessage = "Limite de construction deja atteinte";

    BuildingType activePlacingBuildingType = BuildingType::COUNT;
    PlacementResult lastPlacementResult = PlacementResult::VALID;

    CampaignId activeCampaign = CampaignId::HOMMES;
    CampaignConfig campaignConfig{};
    int currentDay = 1;

    bool IsNainCampaign() const {
        return activeCampaign == CampaignId::NAINS;
    }

    bool IsChaosCampaign() const {
        return activeCampaign == CampaignId::CHAOS;
    }

    void ApplyCampaignFromRace(SelectionPeuple::Peuple peuple) {
        CampaignConfig cfg{};
        switch (peuple) {
            case SelectionPeuple::Peuple::HOMMES:
                cfg.id = CampaignId::HOMMES;
                cfg.levelStartId = 1;
                cfg.campaignName = "Campagne des Hommes — L'Alliance Royale";
                cfg.farmFoodMultiplier = 1.20f;
                cfg.buildingGoldCostMultiplier = 0.85f;
                gold += 50;
                break;
            case SelectionPeuple::Peuple::ELFES:
                cfg.id = CampaignId::ELFES;
                cfg.levelStartId = 1;
                cfg.campaignName = "Campagne des Elfes — Gardiens Sylvestres";
                cfg.woodGatherMultiplier = 1.25f;
                cfg.buildingHpMultiplier = 0.80f;
                wood += 60;
                break;

            case SelectionPeuple::Peuple::NAINS:
                cfg.id = CampaignId::NAINS;
                cfg.levelStartId = 1;
                cfg.campaignName = "Campagne des Nains — Clans de la Montagne";
                cfg.stoneGatherMultiplier = 1.35f;
                cfg.towerDamageMultiplier = 1.30f;
                cfg.allowCavalry = false;
                stone += 70;
                break;

            case SelectionPeuple::Peuple::CHAOS:
            default:
                cfg.id = CampaignId::CHAOS;
                cfg.levelStartId = 1;
                cfg.campaignName = "Campagne du Chaos — Legions Sombres";
                cfg.unitDamageMultiplier = 1.30f;
                cfg.bonusGoldPerKill = 5;
                cfg.farmOutputMultiplier = 0.70f;
                gold += 40;
                break;
        }
        campaignConfig = cfg;
        activeCampaign = cfg.id;
    }

    void TriggerLimitBanner(const char* msg = "Limite de construction deja atteinte", float duration = 2.5f);
    void UpdateTimers(float dt);

    bool IsElfeCampaign();

    static TowerType MapBuildingToTowerType(BuildingType bType);
    static int GetEnemyGoldBounty(EnemyType type);
    static void HandleEnemyDefeated(Enemy& enemy, int& gold, float goldGatherMultiplier);
    static std::vector<Vector2> CollectExistingTowerPositions(const TowerManager& towerManager);
    static bool HasSingleBuildLimitReached(BuildingType type, const BuildingSystem& system);
};