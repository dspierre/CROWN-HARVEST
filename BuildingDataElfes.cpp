//
// Created by pmboulnois on 06/12/2026.
//
// BuildingDataElfes.cpp
#include "BuildingDataElfes.h"
#include <stdexcept>

namespace {
    std::vector<ElfBuildingInfo> CreateDefaultElfBuildings() {
        return {
            {
                ElfBuildingType::REFUGE_ARBORICOLE,
                "Refuge Arboricole",
                "Maison",
                "Héberge les Elfes et augmente la population maximale (+5 population max).",
                "+5 population max",
                false, -1,
                { 100, 0, 0, 0 },
                { 76, 153, 88, 255 }, { 0 }, 4.0f
            },
            {
                ElfBuildingType::PAVILLON_DES_ARCHERS_LONGS,
                "Pavillon des Archers Longs",
                "Archerie",
                "Bâtiment unique (1/1). Débloque le recrutement des unités à distance.",
                "Unique 1/1 — Unités à distance",
                true, 1,
                { 150, 40, 0, 0 },
                { 58, 125, 74, 255 }, { 0 }, 6.0f
            },
            {
                ElfBuildingType::SANCTUAIRE_DE_LA_SAGESSE,
                "Sanctuaire de la Sagesse",
                "Académie",
                "Bâtiment unique (1/1). Débloque la recherche des 36 technologies.",
                "Unique 1/1 — 36 technologies",
                true, 1,
                { 130, 120, 0, 0 },
                { 72, 130, 175, 255 }, { 0 }, 8.0f
            },
            {
                ElfBuildingType::ENCLOS_DES_GRANDS_CERFS,
                "Enclos des Grands Cerfs",
                "Écurie",
                "Bâtiment unique (1/1). Débloque la cavalerie d'élite.",
                "Unique 1/1 — Cavalerie d'élite",
                true, 1,
                { 140, 80, 0, 30 },
                { 118, 145, 68, 255 }, { 0 }, 6.5f
            },
            {
                ElfBuildingType::COMPTOIR_DE_L_AUBE,
                "Comptoir de l'Aube",
                "Marché",
                "Bâtiment unique (1/1). Permet les échanges commerciaux et génère de l'Or.",
                "Unique 1/1 — Commerce et Or",
                true, 1,
                { 110, 60, 0, 0 },
                { 212, 175, 55, 255 }, { 0 }, 5.5f
            },
            {
                ElfBuildingType::MIRADOR_SYLVESTRE,
                "Mirador Sylvestre",
                "Tour de défense",
                "Assure la défense à longue portée (+25 % portée).",
                "Défense longue portée (+25 %)",
                false, -1,
                { 120, 50, 0, 0 },
                { 92, 138, 82, 255 }, { 0 }, 5.5f
            },
            {
                ElfBuildingType::NEXUS_DES_ETOILES,
                "Nexus des Étoiles",
                "Tour des Arcanes",
                "Bâtiment unique (1/1). Augmente le Mana (+30 %) et débloque 4 sorts elfiques.",
                "Unique 1/1 — Mana +30 %, 4 sorts",
                true, 1,
                { 100, 100, 0, 0 },
                { 126, 92, 196, 255 }, { 0 }, 7.0f
            },
            {
                ElfBuildingType::CLAIRIERE_NOURRICIERE,
                "Clairière Nourricière",
                "Ferme",
                "Produit régulièrement des baies et des fruits pour la colonie.",
                "Production régulière de baies/fruits",
                false, -1,
                { 110, 0, 0, 20 },
                { 104, 178, 72, 255 }, { 0 }, 4.5f
            },
            {
                ElfBuildingType::ATELIER_DES_FACONNEURS,
                "Atelier des Façonneurs",
                "Scierie",
                "Augmente la récolte de Bois (+25 %).",
                "Récolte de Bois +25 %",
                false, -1,
                { 90, 20, 0, 0 },
                { 142, 96, 54, 255 }, { 0 }, 4.5f
            },
            {
                ElfBuildingType::BOSQUET_ANCIEN,
                "Bosquet Ancien",
                "Carrière",
                "Bâtiment unique (1/1). Remplace la Carrière et débloque le Tréant Ancien.",
                "Unique 1/1 — Débloque Tréant Ancien",
                true, 1,
                { 180, 100, 0, 40 },
                { 45, 110, 62, 255 }, { 0 }, 8.5f
            },
            {
                ElfBuildingType::VEINE_DE_MITHRIL,
                "Veine de Mithril",
                "Mine",
                "Extrait l'argent et les gemmes (Or).",
                "Extrait argent et gemmes (Or)",
                false, -1,
                { 140, 50, 0, 30 },
                { 130, 185, 215, 255 }, { 0 }, 6.0f
            },
        };
    }

    std::vector<ElfBuildingInfo>& GetMutableBuildings() {
        static std::vector<ElfBuildingInfo> buildings = CreateDefaultElfBuildings();
        return buildings;
    }
}

const ElfBuildingInfo& ElfBuildingDatabase::GetInfo(ElfBuildingType type) {
    auto& buildings = GetMutableBuildings();
    size_t index = static_cast<size_t>(type);
    if (index >= buildings.size()) {
        throw std::out_of_range("ElfBuildingType hors limites");
    }
    return buildings[index];
}

const std::vector<ElfBuildingInfo>& ElfBuildingDatabase::GetAllBuildings() {
    return GetMutableBuildings();
}

bool ElfBuildingDatabase::IsUniqueBuilding(ElfBuildingType type) {
    return GetInfo(type).isUnique;
}

void ElfBuildingDatabase::SetTexture(ElfBuildingType type, Texture2D texture) {
    auto& buildings = GetMutableBuildings();
    size_t index = static_cast<size_t>(type);
    if (index < buildings.size()) {
        buildings[index].texture = texture;
    }
}

void ElfBuildingDatabase::ClearTextures() {
    for (auto& b : GetMutableBuildings()) {
        b.texture = Texture2D{ 0 };
    }
}

void ElfBuildingDatabase::DrawBuildingVisual(ElfBuildingType type, Rectangle destRect, float roundness) {
    const auto& info = GetInfo(type);
    if (info.HasTexture()) {
        Rectangle srcRect{ 0.0f, 0.0f, static_cast<float>(info.texture.width), static_cast<float>(info.texture.height) };
        DrawTexturePro(info.texture, srcRect, destRect, Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);
    } else {
        DrawRectangleRounded(destRect, roundness, 8, info.placeholderColor);
        DrawRectangleRoundedLines(destRect, roundness, 8, DARKGREEN);
        DrawText(info.name.c_str(),
                 static_cast<int>(destRect.x + 8),
                 static_cast<int>(destRect.y + 8),
                 14,
                 RAYWHITE);
    }
}