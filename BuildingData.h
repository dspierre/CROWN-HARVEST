// BuildingData.h
#pragma once

#include <string>
#include <vector>
#include "raylib.h"

enum class BuildingType {
    MAISON = 0,
    House,
    FERME,
    MOULIN,
    BOULANGERIE,
    MINE,
    SCIERIE,
    CASERNE,
    CAMP_ARCHERS,
    ARCHERIE,
    ACADEMIE,
    ECURIE,
    TOUR_MAGE,
    TOUR_DEFENSE,
    TOURS_ARCANE,
    CARRIERE,
    MARCHE,
    FORGE,
    FABRIQUE_DE_SOIE,
    VIGNE,
    PLANTATION_DE_ROSEAUX,
    CASERNE_CHAOS,       // Caserne des Maraudeurs du Chaos
    ATELIER_SIEGE_CHAOS, // Atelier de Siège du Chaos
    AUTEL_CHAOS,
    TOWN_HALL,
    COUNT, ARCHER_TOWER, CANNON_TOWER, MAGE_TOWER, FROST_TOWER, LIGHTNING_TOWER, BOMBARD_TOWER, MARKET, TOUR_DE_DEFENSE, TOUR_DES_ARCANES
};

struct BuildingCost {
    int gold = 0;
    int wood = 0;
    int stone = 0;
    int food = 0;
};

struct BuildingInfo {
    BuildingType type = BuildingType::MAISON;
    std::string name;
    std::string description;
    std::string shortDescription;
    bool isUnique = false;
    int maxCount = -1; // -1 = illimité
    BuildingCost cost{};
    Color placeholderColor{ 128, 128, 128, 255 };
    Texture2D texture{ 0 };
    bool isChaosOnly = false;
    float buildTime = 5.0f;

    BuildingInfo() = default;

    BuildingInfo(BuildingType bType,
                 const std::string& bName,
                 const std::string& bDescription,
                 const std::string& bShortDescription,
                 bool bIsUnique,
                 int bMaxCount,
                 BuildingCost bCost,
                 Color bPlaceholderColor,
                 Texture2D bTexture)
        : type(bType),
          name(bName),
          description(bDescription),
          shortDescription(bShortDescription),
          isUnique(bIsUnique),
          maxCount(bMaxCount),
          cost(bCost),
          placeholderColor(bPlaceholderColor),
          texture(bTexture),
          isChaosOnly(bType == BuildingType::CASERNE_CHAOS ||
                      bType == BuildingType::ATELIER_SIEGE_CHAOS ||
                      bType == BuildingType::AUTEL_CHAOS) {}

    bool HasTexture() const {
        return texture.id > 0;
    }
};

class BuildingDatabase {
public:
    static const BuildingInfo& GetInfo(BuildingType type);
    static const std::vector<BuildingInfo>& GetAllBuildings();
    static bool IsUniqueBuilding(BuildingType type);
    static void SetTexture(BuildingType type, Texture2D texture);
    static void ClearTextures();
    static void DrawBuildingVisual(BuildingType type, Rectangle destRect, float roundness = 0.12f);
};