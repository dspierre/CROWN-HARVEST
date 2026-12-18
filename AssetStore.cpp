#include "AssetStore.h"

#include "BuildingShop.h"

void AssetStore::LoadAll() {
    textureMaison = LoadTexture("asset/batiment/maison (2).jpg");
    textureArcherie = LoadTexture("asset/batiment/archerie.png");
    textureAcademie = LoadTexture("asset/batiment/academie.png");
    textureCaserne = LoadTexture("asset/batiment/Caserne.png");
    textureEcurie = LoadTexture("asset/batiment/ecurie.png");
    textureCarriere = LoadTexture("asset/batiment/forge.png");
    textureScierie = LoadTexture("asset/batiment/marché.png");
    textureTourDefense = LoadTexture("asset/batiment/tours.png");
    textureTourArcane = LoadTexture("asset/batiment/tours_arcane.png");
    textureFerme = LoadTexture("asset/batiment/ferme.png");

    if (FileExists("asset/peasant.png")) {
        peasantTexture = LoadTexture("asset/peasant.png");
    }
}

void AssetStore::ApplyToShop(BuildingShop& shop) const {
    std::array<Texture2D, static_cast<size_t>(BuildingType::COUNT)> shopTextures{};
    shopTextures[static_cast<size_t>(BuildingType::MAISON)] = textureMaison;
    shopTextures[static_cast<size_t>(BuildingType::ARCHERIE)] = textureArcherie;
    shopTextures[static_cast<size_t>(BuildingType::ACADEMIE)] = textureAcademie;
    shopTextures[static_cast<size_t>(BuildingType::ECURIE)] = textureEcurie;
    shopTextures[static_cast<size_t>(BuildingType::TOUR_DEFENSE)] = textureTourDefense;
    shopTextures[static_cast<size_t>(BuildingType::TOURS_ARCANE)] = textureTourArcane;
    shopTextures[static_cast<size_t>(BuildingType::FERME)] = textureFerme;
    shopTextures[static_cast<size_t>(BuildingType::SCIERIE)] = textureScierie;
    shopTextures[static_cast<size_t>(BuildingType::CARRIERE)] = textureCarriere;
    shopTextures[static_cast<size_t>(BuildingType::MARCHE)] = textureMarche;
    shopTextures[static_cast<size_t>(BuildingType::MINE)] = textureMine;
    shopTextures[static_cast<size_t>(BuildingType::FABRIQUE_DE_SOIE)] = textureFabriqueDeSoie;
    shopTextures[static_cast<size_t>(BuildingType::VIGNE)] = textureVigne;
    shopTextures[static_cast<size_t>(BuildingType::PLANTATION_DE_ROSEAUX)] = texturePlantationDeRoseaux;
    shop.SetTextures(shopTextures);
}

void AssetStore::UnloadAll() {
    Texture2D* texturesToUnload[] = {
        &textureMaison, &textureArcherie, &textureAcademie, &textureCaserne,
        &textureEcurie, &textureCarriere, &textureScierie, &textureTourDefense,
        &textureTourArcane, &textureFerme, &textureForge, &textureMarche,
        &textureMine, &textureFabriqueDeSoie, &textureVigne, &texturePlantationDeRoseaux,
        &peasantTexture
    };
    for (Texture2D* tex : texturesToUnload) {
        if (tex != nullptr && tex->id != 0) {
            UnloadTexture(*tex);
            *tex = Texture2D{ 0 };
        }
    }
}