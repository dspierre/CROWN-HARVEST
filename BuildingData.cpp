//
// Created by pmboulnois on 17/11/2026.
//

#include "BuildingData.h"
#include "raylib.h"
#include <array>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {
constexpr size_t kBuildingCount = static_cast<size_t>(BuildingType::COUNT);

const std::array<BuildingInfo, kBuildingCount> kBuildingArray = {
    BuildingInfo{
        BuildingType::MAISON,
        std::string("Maison"),
        std::string("Héberge des habitants et augmente la population maximale."),
        std::string("Augmente la capacité d'accueil de la colonie."),
        false,
        0,
        BuildingCost{ 0, 100, 0, 0 },
        Color{ 142, 104, 68, 255 },
        Texture2D{ 0 }
    },
    BuildingInfo{
        BuildingType::ARCHERIE,
        std::string("Archerie"),
        std::string("Unique (1/1) — Débloque le recrutement des unités à distance."),
        std::string("Recrutement d'archers et soutien à distance."),
        true,
        1,
        BuildingCost{ 30, 140, 100, 0 },
        Color{ 62, 138, 84, 255 },
        Texture2D{ 0 }
    },
    BuildingInfo{
        BuildingType::ACADEMIE,
        std::string("Académie"),
        std::string("Unique (1/1) — Débloque la recherche de technologies."),
        std::string("Accès à l'arbre technologique et améliorations."),
        true,
        1,
        BuildingCost{ 120, 110, 90, 0 },
        Color{ 68, 102, 168, 255 },
        Texture2D{ 0 }
    },
    BuildingInfo{
        BuildingType::ECURIE,
        std::string("Écurie"),
        std::string("Unique (1/1) — Débloque le recrutement de la cavalerie."),
        std::string("Recrutement d'unités montées rapides."),
        true,
        1,
        BuildingCost{ 60, 120, 80, 0 },
        Color{ 156, 98, 56, 255 },
        Texture2D{ 0 }
    },
    BuildingInfo{
        BuildingType::MARCHE,
        std::string("Marché"),
        std::string("Facilite les échanges commerciaux et les flux économiques."),
        std::string("Optimise l'économie et les échanges."),
        false,
        0,
        BuildingCost{ 70, 100, 40, 0 },
        Color{ 186, 140, 52, 255 },
        Texture2D{ 0 }
    },
    BuildingInfo{
        BuildingType::TOUR_DEFENSE,
        std::string("Tour de défense"),
        std::string("Surveille les abords et attaque automatiquement les ennemis."),
        std::string("Défense automatique contre les vagues ennemies."),
        false,
        0,
        BuildingCost{ 50, 100, 50, 0 },
        Color{ 104, 116, 138, 255 },
        Texture2D{ 0 }
    },
    BuildingInfo{
        BuildingType::TOURS_ARCANE,
        std::string("Tour des Arcanes"),
        std::string("Soutient la magie et l'usage des sorts face aux vagues ennemies."),
        std::string("Soutien magique et gestion des sorts / mages."),
        false,
        0,
        BuildingCost{ 90, 80, 80, 0 },
        Color{ 126, 74, 174, 255 },
        Texture2D{ 0 }
    },
    BuildingInfo{
        BuildingType::FERME,
        std::string("Ferme"),
        std::string("Produit régulièrement de la nourriture pour la colonie."),
        std::string("Production continue de nourriture."),
        false,
        0,
        BuildingCost{ 0, 120, 40, 0 },
        Color{ 130, 162, 60, 255 },
        Texture2D{ 0 }
    },
    BuildingInfo{
        BuildingType::SCIERIE,
        std::string("Scierie"),
        std::string("Optimise la récolte et la transformation du bois."),
        std::string("Production et traitement du bois."),
        false,
        0,
        BuildingCost{ 0, 100, 30, 0 },
        Color{ 124, 84, 48, 255 },
        Texture2D{ 0 }
    },
    BuildingInfo{
        BuildingType::CARRIERE,
        std::string("Carrière"),
        std::string("Extrait de la pierre pour les constructions et fortifications."),
        std::string("Extraction de pierre de construction."),
        false,
        0,
        BuildingCost{ 20, 120, 60, 0 },
        Color{ 118, 124, 136, 255 },
        Texture2D{ 0 }
    },
    BuildingInfo{
        BuildingType::MINE,
        std::string("Mine"),
        std::string("Extrait des minerais et de l'or dans les profondeurs."),
        std::string("Extraction d'or et de minerais."),
        false,
        0,
        BuildingCost{ 50, 130, 80, 0 },
        Color{ 86, 80, 104, 255 },
        Texture2D{ 0 }
    },
    BuildingInfo{
        BuildingType::FABRIQUE_DE_SOIE,
        std::string("Fabrique de soie"),
        std::string("Unique (1/1) — Production de soie pour le commerce et le prestige."),
        std::string("Production de soie (limite 1/1)."),
        true,
        1,
        BuildingCost{ 80, 110, 40, 0 },
        Color{ 176, 84, 140, 255 },
        Texture2D{ 0 }
    },
    BuildingInfo{
        BuildingType::VIGNE,
        std::string("Vigne"),
        std::string("Unique (1/1) — Production de vigne / raisin pour le moral et l'échange."),
        std::string("Culture de la vigne (limite 1/1)."),
        true,
        1,
        BuildingCost{ 40, 90, 30, 0 },
        Color{ 132, 60, 102, 255 },
        Texture2D{ 0 }
    },
    BuildingInfo{
        BuildingType::PLANTATION_DE_ROSEAUX,
        std::string("Plantation de roseaux"),
        std::string("Unique (1/1) — Production de roseaux en zone humide."),
        std::string("Récolte de roseaux (limite 1/1)."),
        true,
        1,
        BuildingCost{ 0, 80, 20, 30 },
        Color{ 58, 148, 130, 255 },
        Texture2D{ 0 }
    },
    BuildingInfo{
        BuildingType::MOULIN,
        std::string("Moulin"),
        std::string("Débloqué à 250 blé — Moud le surplus de blé (3 blé = 1 sac de farine)."),
        std::string("Transformation du blé en sacs de farine."),
        true,
        1,
        BuildingCost{ 40, 110, 50, 0 },
        Color{ 196, 168, 98, 255 },
        Texture2D{ 0 }
    },
    BuildingInfo{
        BuildingType::BOULANGERIE,
        std::string("Boulangerie"),
        std::string("Débloquée avec les sacs de farine — Cuit la farine (1 sac = 5 pains)."),
        std::string("Production de pain pour éviter la famine."),
        true,
        1,
        BuildingCost{ 50, 100, 60, 0 },
        Color{ 212, 128, 62, 255 },
        Texture2D{ 0 }
    },
    BuildingInfo{
        BuildingType::CASERNE_CHAOS,
        std::string("Caserne du Chaos"),
        std::string("Unique (1/1) — Débloque l'infanterie de base et d'assaut du Chaos."),
        std::string("Recrutement d'infanterie du Chaos (limite 1/1)."),
        true,
        1,
        BuildingCost{ 50, 120, 60, 0 },
        Color{ 165, 42, 42, 255 },
        Texture2D{ 0 }
    },
    BuildingInfo{
        BuildingType::ATELIER_SIEGE_CHAOS,
        std::string("Atelier de Siège du Chaos"),
        std::string("Unique (1/1) — Débloque les engins de siège du Chaos."),
        std::string("Construction d'engins de siège du Chaos (limite 1/1)."),
        true,
        1,
        BuildingCost{ 70, 140, 90, 0 },
        Color{ 118, 52, 42, 255 },
        Texture2D{ 0 }
    }
};

std::vector<BuildingInfo> buildings(kBuildingArray.begin(), kBuildingArray.end());
} // namespace

const BuildingInfo& BuildingDatabase::GetInfo(BuildingType type) {
    const size_t index = static_cast<size_t>(type);
    if (type == BuildingType::COUNT || index >= buildings.size()) {
        throw std::out_of_range("BuildingType invalide.");
    }
    return buildings[index];
}

const std::vector<BuildingInfo>& BuildingDatabase::GetAllBuildings() {
    return buildings;
}

bool BuildingDatabase::IsUniqueBuilding(BuildingType type) {
    const size_t index = static_cast<size_t>(type);
    if (type == BuildingType::COUNT || index >= buildings.size()) {
        return false;
    }
    return buildings[index].isUnique;
}

void BuildingDatabase::SetTexture(BuildingType type, Texture2D texture) {
    const size_t index = static_cast<size_t>(type);
    if (type != BuildingType::COUNT && index < buildings.size()) {
        buildings[index].texture = texture;
    }
}
void BuildingDatabase::ClearTextures() {
    for (BuildingInfo& info : buildings) {
        info.texture = Texture2D{ 0 };
    }
}
void BuildingDatabase::DrawBuildingVisual(BuildingType type, Rectangle destRect, float roundness) {
    if (type == BuildingType::COUNT) return;
    const BuildingInfo& info = GetInfo(type);
    if (info.HasTexture()) {
        Rectangle srcRect = {
            0.0f,
            0.0f,
            static_cast<float>(info.texture.width),
            static_cast<float>(info.texture.height)
        };
        DrawTexturePro(info.texture, srcRect, destRect, Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);
    } else {
        DrawRectangleRounded(destRect, roundness, 8, info.placeholderColor);
        DrawRectangleRoundedLinesEx(destRect, roundness, 8, 1.2f, Fade(WHITE, 0.35f));
    }
}