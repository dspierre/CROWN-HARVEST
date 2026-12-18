//
// Created by pmboulnois on 22/11/2026.
//

#pragma once

#include "raylib.h"
#include <array>
#include <string>
#include <vector>
#include "raylib.h"
#include "Environment.h"
#include "TowerManager.h"
#include "EnemyManager.h"
#include "LevelManager.h"
#include "HUD.h"
#include "Menu.h"
#include "BuildingShop.h"
#include "BuildingSystem.h"
#include "BuildingData.h"
#include "UnitSystem.h"
#include "EconomyManager.h"
#include "PeasantManager.h"
#include "BuildingInterfaceManager.h"
#include "SpellData.h"
#include "SpellSystem.h"
#include "SpellInterfaceManager.h"
#include "SpellRenderer.h"
#include "RangedUnitData.h"
#include "RangedUnitSystem.h"
#include "RangedUnitRenderer.h"
#include "RangerInterfaceManager.h"
#include "CavalryUnitData.h"
#include "CavalryUnitSystem.h"
#include "CavalryUnitRenderer.h"
#include "CavalryInterfaceManager.h"
#include "TechnologyData.h"
#include "technologyTree.h"
#include "TechnologyShop.h"
#include "TechnologyTreeView.h"
#include "ResearchManager.h"
#include "TechnologyEffects.h"

struct WorldSpellVisualEffect;

class MoteurJeu {
public:
    MoteurJeu();
    ~MoteurJeu();

    void Initialiser();
    void Executer();
    void Liberer();

private:
    void MettreAJour(float dt, float time, Vector2 mouse);
    void Afficher(float time, Vector2 mouse);

    static constexpr int screenWidth = 1280;
    static constexpr int screenHeight = 720;

    // Textures
    Texture2D textureMaison{ 0 };
    Texture2D textureArcherie{ 0 };
    Texture2D textureAcademie{ 0 };
    Texture2D textureCaserne{ 0 };
    Texture2D textureEcurie{ 0 };
    Texture2D textureCarriere{ 0 };
    Texture2D textureScierie{ 0 };
    Texture2D textureTourDefense{ 0 };
    Texture2D textureTourArcane{ 0 };
    Texture2D textureFerme{ 0 };
    Texture2D textureForge{ 0 };
    Texture2D textureMarche{ 0 };
    Texture2D textureMine{ 0 };
    Texture2D textureFabriqueDeSoie{ 0 };
    Texture2D textureVigne{ 0 };
    Texture2D texturePlantationDeRoseaux{ 0 };
    Texture2D peasantTexture{ 0 };

    // Systemes et managers
    BuildingSystem buildingSystem;
    UnitSystem unitSystem;
    EconomyManager economyManager;
    PeasantManager peasantManager;
    BuildingInterfaceManager buildingInterfaceManager;
    SpellSystem spellSystem;
    SpellInterfaceManager spellInterfaceManager;
    SpellRenderer spellRenderer;

    RangedUnitSystem rangedUnitSystem;
    RangedUnitRenderer rangedUnitRenderer;
    RangerInterfaceManager rangerInterfaceManager;

    CavalryUnitSystem cavalryUnitSystem;
    CavalryUnitRenderer cavalryUnitRenderer;
    CavalryInterfaceManager cavalryInterfaceManager;

    TechnologyTree techTree;
    TechnologyShop techShop;
    TechnologyTreeView techTreeView;
    ResearchManager researchManager;
    TechnologyEffects techEffects;

    Environment env;
    TowerManager towerManager;
    EnemyManager enemyManager;
    LevelManager levelManager;
    HUD hud;
    Menu menu;

    // Ressources et etat de partie
    int gold = 300;
    int wood = 300;
    int stone = 300;
    int food = 80;
    int wheat = 0;
    int totalFood = 80;
    int lives = 12;
    int maxPopulation = 10;
    bool canRecruit = true;
    bool wavesStarted = false;
    float unitSpeedMultiplier = 1.0f;

    // Debug Tour des Arcanes
    bool arcaneTowerTestActive = false;
    std::string arcaneTowerTestInfo;

    // Sorts en monde
    std::array<float, static_cast<size_t>(SpellType::COUNT)> spellCooldownTimers{};
    std::vector<WorldSpellVisualEffect> activeSpellEffects;
};