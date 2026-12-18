//
// Created by pmboulnois on 04/12/2026.
//
//
// Created for Chaos Marauder variants (raylib)
//
#include "ChaosMarauderRenderer.h"
#include <algorithm>
#include <cstdio>
// À remplacer par les vrais #include de ton système et de ton instance
struct ChaosMarauderInstance {
    ChaosMarauderType type = ChaosMarauderType::BLOOD_MARAUDER;
    Vector2 position{0.0f, 0.0f};
    int currentHealth = 100;
    int maxHealth = 100;
    bool isSelected = false;
};
class ChaosMarauderSystem {
public:
    const std::vector<ChaosMarauderInstance>& GetUnits() const { return units_; }
private:
    std::vector<ChaosMarauderInstance> units_;
};
ChaosMarauderRenderer::~ChaosMarauderRenderer() {
    UnloadTextures();
}
void ChaosMarauderRenderer::LoadTextures(const std::string& baseFolder) {
    UnloadTextures();
    const std::array<std::string, static_cast<size_t>(ChaosMarauderType::COUNT)> files = {
        baseFolder + "/chaos_blood_marauder.png",
        baseFolder + "/chaos_blood_reaver_raider.png",
        baseFolder + "/chaos_blood_berserker.png",
        baseFolder + "/chaos_ragged_fanatic.png"
    };
    for (size_t i = 0; i < files.size(); ++i) {
        Texture2D tex = LoadTexture(files[i].c_str());
        textures_[i] = tex; // Si l'ID == 0, DrawUnit utilisera le rendu de secours (GetFallbackColor)
    }
    texturesLoaded_ = true;
}
void ChaosMarauderRenderer::UnloadTextures() {
    if (!texturesLoaded_) {
        return;
    }
    for (Texture2D& tex : textures_) {
        if (tex.id != 0) {
            UnloadTexture(tex);
            tex.id = 0;
        }
    }
    texturesLoaded_ = false;
}
void ChaosMarauderRenderer::Draw(const ChaosMarauderSystem& unitSystem, Vector2 mouse) const {
    for (const auto& unit : unitSystem.GetUnits()) {
        const float radius = GetUnitRadius(unit.type);
        const float dx = mouse.x - unit.position.x;
        const float dy = mouse.y - unit.position.y;
        const bool isHovered = (dx * dx + dy * dy) <= (radius * radius * 1.25f);

        DrawUnit(unit, isHovered);
        DrawHealthBar(unit);
    }
}
void ChaosMarauderRenderer::DrawSelectedMarauderOverlay(const ChaosMarauderSystem& unitSystem) const {
    for (const auto& unit : unitSystem.GetUnits()) {
        if (!unit.isSelected) {
            continue;
        }
        const float radius = GetUnitRadius(unit.type);
        DrawCircleLinesV(unit.position, radius + 5.0f, Color{190, 40, 220, 255});
        DrawCircleLinesV(unit.position, radius + 7.0f, Color{140, 15, 35, 220});
    }
}
void ChaosMarauderRenderer::DrawBarracksVariantsPreview(Vector2 panelOrigin, int selectedIndex) const {
    const auto& variants = ChaosMarauderDatabase::GetAllVariants();
    const float cardHeight = 68.0f;
    const float cardWidth = 360.0f;
    const float spacing = 8.0f;
    DrawRectangle(
        static_cast<int>(panelOrigin.x) - 10,
        static_cast<int>(panelOrigin.y) - 10,
        static_cast<int>(cardWidth) + 20,
        static_cast<int>((cardHeight + spacing) * static_cast<float>(variants.size())) + 24,
        Color{18, 14, 24, 235}
    );
    DrawRectangleLines(
        static_cast<int>(panelOrigin.x) - 10,
        static_cast<int>(panelOrigin.y) - 10,
        static_cast<int>(cardWidth) + 20,
        static_cast<int>((cardHeight + spacing) * static_cast<float>(variants.size())) + 24,
        Color{145, 45, 185, 255}
    );
    DrawText("CASERNE CHAOS - MARAUDEURS SANGLANTS",
             static_cast<int>(panelOrigin.x),
             static_cast<int>(panelOrigin.y) - 4,
             16,
             Color{225, 130, 255, 255});
    for (size_t i = 0; i < variants.size(); ++i) {
        const float y = panelOrigin.y + 20.0f + static_cast<float>(i) * (cardHeight + spacing);
        const bool isSelected = (static_cast<int>(i) == selectedIndex);
        const Color accent = GetFallbackColor(variants[i].type);
        DrawRectangle(
            static_cast<int>(panelOrigin.x),
            static_cast<int>(y),
            static_cast<int>(cardWidth),
            static_cast<int>(cardHeight),
            isSelected ? Color{55, 24, 68, 255} : Color{30, 25, 38, 240}
        );
        DrawRectangleLines(
            static_cast<int>(panelOrigin.x),
            static_cast<int>(y),
            static_cast<int>(cardWidth),
            static_cast<int>(cardHeight),
            isSelected ? Color{230, 70, 255, 255} : accent
        );
        DrawCircle(static_cast<int>(panelOrigin.x) + 26,
                   static_cast<int>(y + cardHeight * 0.5f),
                   14.0f,
                   accent);
        DrawText(variants[i].name.c_str(),
                 static_cast<int>(panelOrigin.x) + 52,
                 static_cast<int>(y) + 8,
                 15,
                 RAYWHITE);
        DrawText(variants[i].role.c_str(),
                 static_cast<int>(panelOrigin.x) + 52,
                 static_cast<int>(y) + 28,
                 12,
                 LIGHTGRAY);
        char costBuf[64];
        std::snprintf(costBuf, sizeof(costBuf), "Or: %d | Bois: %d | Nourriture: %d",
                      variants[i].cost.gold, variants[i].cost.wood, variants[i].cost.food);
        DrawText(costBuf,
                 static_cast<int>(panelOrigin.x) + 52,
                 static_cast<int>(y) + 46,
                 12,
                 Color{235, 180, 90, 255});
    }
}
void ChaosMarauderRenderer::DrawUnit(const ChaosMarauderInstance& unit, bool isHovered) const {
    const size_t idx = static_cast<size_t>(unit.type);
    const float radius = GetUnitRadius(unit.type);
    const Color fallback = GetFallbackColor(unit.type);

    if (idx < textures_.size() && textures_[idx].id != 0) {
        const Texture2D& tex = textures_[idx];
        const Rectangle src{0.0f, 0.0f, static_cast<float>(tex.width), static_cast<float>(tex.height)};
        const Rectangle dst{unit.position.x - radius, unit.position.y - radius, radius * 2.0f, radius * 2.0f};
        const Vector2 origin{0.0f, 0.0f};
        DrawTexturePro(tex, src, dst, origin, 0.0f, isHovered ? Color{255, 210, 255, 255} : WHITE);
    } else {
        DrawCircleV(unit.position, radius, fallback);
        DrawCircleLinesV(unit.position, radius, isHovered ? WHITE : Color{25, 15, 30, 255});
    }
}
void ChaosMarauderRenderer::DrawHealthBar(const ChaosMarauderInstance& unit) const {
    if (unit.maxHealth <= 0 || unit.currentHealth >= unit.maxHealth) {
        return;
    }
    const float radius = GetUnitRadius(unit.type);
    const float barWidth = radius * 2.0f;
    const float barHeight = 5.0f;
    const float ratio = std::clamp(
        static_cast<float>(unit.currentHealth) / static_cast<float>(unit.maxHealth),
        0.0f,
        1.0f
    );
    const int x = static_cast<int>(unit.position.x - barWidth * 0.5f);
    const int y = static_cast<int>(unit.position.y - radius - 12.0f);
    DrawRectangle(x, y, static_cast<int>(barWidth), static_cast<int>(barHeight), Color{35, 12, 16, 230});
    DrawRectangle(x, y, static_cast<int>(barWidth * ratio), static_cast<int>(barHeight), Color{185, 25, 45, 255});
    DrawRectangleLines(x, y, static_cast<int>(barWidth), static_cast<int>(barHeight), BLACK);
}
Color ChaosMarauderRenderer::GetFallbackColor(ChaosMarauderType type) {
    switch (type) {
        case ChaosMarauderType::BLOOD_MARAUDER:
            return Color{135, 35, 165, 255}; // Violet rituel / sang
        case ChaosMarauderType::BLOOD_REAVER_RAIDER:
            return Color{175, 30, 65, 255};  // Rouge sang / raid rapide
        case ChaosMarauderType::BLOOD_BERSERKER:
            return Color{210, 25, 35, 255};  // Rouge furie intense
        case ChaosMarauderType::RAGGED_FANATIC:
            return Color{75, 55, 85, 255};   // Sombre / haillons + lueur violette
        default:
            return MAGENTA;
    }
}
float ChaosMarauderRenderer::GetUnitRadius(ChaosMarauderType type) {
    switch (type) {
        case ChaosMarauderType::BLOOD_BERSERKER:
            return 18.0f; // Plus imposant (arme à deux mains / posture agressive)
        case ChaosMarauderType::BLOOD_MARAUDER:
            return 15.0f;
        case ChaosMarauderType::BLOOD_REAVER_RAIDER:
            return 13.0f; // Silhouette plus agile
        case ChaosMarauderType::RAGGED_FANATIC:
            return 12.0f; // Plus compact pour arriver en groupe
        default:
            return 14.0f;
    }
}