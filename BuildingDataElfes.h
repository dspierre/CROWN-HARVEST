//
// Created by pmboulnois on 06/12/2026.
//

#ifndef UNTITLED2_BUILDINGDATAELFES_H
#define UNTITLED2_BUILDINGDATAELFES_H

#endif //UNTITLED2_BUILDINGDATAELFES_H
// BuildingDataElfes.h
#pragma once

#include <string>
#include <vector>
#include "raylib.h"

enum class ElfBuildingType {
    REFUGE_ARBORICOLE = 0,       // Remplace Maison
    PAVILLON_DES_ARCHERS_LONGS,  // Remplace Archerie
    SANCTUAIRE_DE_LA_SAGESSE,    // Remplace Académie
    ENCLOS_DES_GRANDS_CERFS,     // Remplace Écurie
    COMPTOIR_DE_L_AUBE,          // Remplace Marché
    MIRADOR_SYLVESTRE,           // Remplace Tour de défense
    NEXUS_DES_ETOILES,           // Remplace Tour des Arcanes
    CLAIRIERE_NOURRICIERE,       // Remplace Ferme
    ATELIER_DES_FACONNEURS,      // Remplace Scierie
    BOSQUET_ANCIEN,              // Remplace Carrière
    VEINE_DE_MITHRIL,            // Remplace Mine
       // Remplace Moulin// Remplace Boulangerie
    COUNT
};

struct ElfBuildingCost {
    int wood = 0;
    int gold = 0;
    int stone = 0;
    int food = 0;
};

struct ElfBuildingInfo {
    ElfBuildingType type = ElfBuildingType::REFUGE_ARBORICOLE;
    std::string name;
    std::string replaces;
    std::string description;
    std::string shortDescription;
    bool isUnique = false;
    int maxCount = -1; // -1 = illimité
    ElfBuildingCost cost{};
    Color placeholderColor{ 60, 140, 80, 255 };
    Texture2D texture{ 0 };
    float buildTime = 5.0f;

    ElfBuildingInfo() = default;

    ElfBuildingInfo(ElfBuildingType bType,
                    const std::string& bName,
                    const std::string& bReplaces,
                    const std::string& bDescription,
                    const std::string& bShortDescription,
                    bool bIsUnique,
                    int bMaxCount,
                    ElfBuildingCost bCost,
                    Color bPlaceholderColor,
                    Texture2D bTexture,
                    float bBuildTime = 5.0f)
        : type(bType),
          name(bName),
          replaces(bReplaces),
          description(bDescription),
          shortDescription(bShortDescription),
          isUnique(bIsUnique),
          maxCount(bMaxCount),
          cost(bCost),
          placeholderColor(bPlaceholderColor),
          texture(bTexture),
          buildTime(bBuildTime) {}

    bool HasTexture() const {
        return texture.id > 0;
    }
};

class ElfBuildingDatabase {
public:
    static const ElfBuildingInfo& GetInfo(ElfBuildingType type);
    static const std::vector<ElfBuildingInfo>& GetAllBuildings();
    static bool IsUniqueBuilding(ElfBuildingType type);
    static void SetTexture(ElfBuildingType type, Texture2D texture);
    static void ClearTextures();
    static void DrawBuildingVisual(ElfBuildingType type, Rectangle destRect, float roundness = 0.12f);
};