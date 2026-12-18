//
// Created by pmboulnois on 06/12/2026.
//
#include "BuildingRendererElfe.h"
#include "BuildingSystemElfe.h"
#include <algorithm>
#include <cmath>
void BuildingRendererElfe::DrawBuilding(ElfBuildingType type, Vector2 position, float time) {
    if (type == ElfBuildingType::COUNT) {
        return;
    }
    const auto& info = ElfBuildingDatabase::GetInfo(type);
    const Rectangle dest{ position.x - 24.0f, position.y - 24.0f, 48.0f, 48.0f };
    if (info.HasTexture()) {
        const Rectangle src{
            0.0f,
            0.0f,
            static_cast<float>(info.texture.width),
            static_cast<float>(info.texture.height)
        };
        DrawTexturePro(info.texture, src, dest, Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);
    } else {
        ElfBuildingDatabase::DrawBuildingVisual(type, dest, 0.15f);
    }
    const float auraPulse = 1.0f + 0.04f * std::sin(time * 2.5f);
    DrawCircleLines(static_cast<int>(position.x),
                    static_cast<int>(position.y),
                    26.0f * auraPulse,
                    Fade(Color{ 130, 225, 155, 255 }, 0.35f));
}

void BuildingRendererElfe::DrawPlacedBuilding(const PlacedElfBuilding& placed_building,
                                              float time,
                                              bool is_selected) const {
    const auto& info = ElfBuildingDatabase::GetInfo(placed_building.type);
    const Rectangle dest{
        placed_building.position.x - 24.0f,
        placed_building.position.y - 24.0f,
        48.0f,
        48.0f
    };
    if (info.HasTexture()) {
        const Rectangle src{
            0.0f,
            0.0f,
            static_cast<float>(info.texture.width),
            static_cast<float>(info.texture.height)
        };
        const Color tint = placed_building.underConstruction ? Fade(WHITE, 0.72f) : WHITE;
        DrawTexturePro(info.texture, src, dest, Vector2{ 0.0f, 0.0f }, 0.0f, tint);
    } else {
        const Color fill = placed_building.underConstruction
            ? Color{ 115, 145, 118, 235 }
            : info.placeholderColor;
        DrawRectangleRounded(dest, 0.15f, 8, fill);
    }
    const Color borderColor = is_selected
        ? GOLD
        : (placed_building.underConstruction ? ORANGE : Color{ 170, 235, 180, 255 });
    DrawRectangleRoundedLines(dest, 0.15f, 8, borderColor);
    if (placed_building.underConstruction) {
        const float ratio = std::clamp(placed_building.buildProgress, 0.0f, 1.0f);
        DrawRectangle(static_cast<int>(placed_building.position.x - 24.0f),
                      static_cast<int>(placed_building.position.y + 28.0f),
                      48,
                      6,
                      Color{ 35, 45, 38, 225 });
        DrawRectangle(static_cast<int>(placed_building.position.x - 24.0f),
                      static_cast<int>(placed_building.position.y + 28.0f),
                      static_cast<int>(48.0f * ratio),
                      6,
                      LIME);
    } else {
        const float pulse = 1.0f + 0.04f * std::sin(time * 3.0f + static_cast<float>(placed_building.id));
        DrawCircleLines(static_cast<int>(placed_building.position.x),
                        static_cast<int>(placed_building.position.y),
                        26.0f * pulse,
                        Fade(Color{ 140, 230, 160, 255 }, is_selected ? 0.90f : 0.35f));
    }
}
void BuildingRendererElfe::DrawPlacementGhost(ElfBuildingType building,
                                              Vector2 mouse,
                                              bool can_build_more_of_type) const {
    if (building == ElfBuildingType::COUNT) {
        return;
    }
    const auto& info = ElfBuildingDatabase::GetInfo(building);
    const Rectangle dest{ mouse.x - 24.0f, mouse.y - 24.0f, 48.0f, 48.0f };
    const Color ghostTint = can_build_more_of_type ? Fade(LIME, 0.55f) : Fade(RED, 0.55f);
    const Color borderCol = can_build_more_of_type ? GREEN : RED;
    if (info.HasTexture()) {
        const Rectangle src{
            0.0f,
            0.0f,
            static_cast<float>(info.texture.width),
            static_cast<float>(info.texture.height)
        };
        DrawTexturePro(info.texture, src, dest, Vector2{ 0.0f, 0.0f }, 0.0f, ghostTint);
    } else {
        DrawRectangleRounded(dest, 0.15f, 8, ghostTint);
    }
    DrawRectangleRoundedLines(dest, 0.15f, 8, borderCol);
}