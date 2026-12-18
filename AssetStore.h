#pragma once

#include <array>
#include "raylib.h"
#include "BuildingData.h"

class BuildingShop;

class AssetStore {
public:
    void LoadAll();
    void ApplyToShop(BuildingShop& shop) const;
    void UnloadAll();

    Texture2D peasantTexture{};

private:
    Texture2D textureMaison{};
    Texture2D textureArcherie{};
    Texture2D textureAcademie{};
    Texture2D textureCaserne{};
    Texture2D textureEcurie{};
    Texture2D textureCarriere{};
    Texture2D textureScierie{};
    Texture2D textureTourDefense{};
    Texture2D textureTourArcane{};
    Texture2D textureFerme{};
    Texture2D textureForge{};
    Texture2D textureMarche{};
    Texture2D textureMine{};
    Texture2D textureFabriqueDeSoie{};
    Texture2D textureVigne{};
    Texture2D texturePlantationDeRoseaux{};
};