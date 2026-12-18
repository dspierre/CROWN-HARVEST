//
// Created by pmboulnois on 20/11/2026.
//

#include "RangedUnitRenderer.h"

#include <algorithm>
#include <cmath>
#include "RangedUnitSystem.h"
#include "raymath.h"

namespace {

const char* GetTextureFileName(RangedUnitType type) {
    switch (type) {
        case RangedUnitType::ARCHER:      return "archer.png";
        case RangedUnitType::LONGBOWMAN:  return "longbowman.png";
        case RangedUnitType::ARBALETRIER: return "arbaletrier.png";
        case RangedUnitType::ECLAIREUR:   return "eclaireur.png";
        case RangedUnitType::ARQUEBUSIER: return "arquebusier.png";
        default:                          return nullptr;
    }
}

void DrawRallyFlag(Vector2 rallyPos) {
    DrawLineEx({ rallyPos.x, rallyPos.y }, { rallyPos.x, rallyPos.y - 28.0f }, 2.5f, GOLD);
    DrawTriangle(
        { rallyPos.x, rallyPos.y - 28.0f },
        { rallyPos.x + 16.0f, rallyPos.y - 21.0f },
        { rallyPos.x, rallyPos.y - 14.0f },
        RED
    );
    DrawCircleLines(static_cast<int>(rallyPos.x), static_cast<int>(rallyPos.y), 10.0f, Fade(GOLD, 0.75f));
}

Color GetFallbackColor(RangedUnitType type) {
    switch (type) {
        case RangedUnitType::ARCHER:      return Color{ 76, 175, 80, 255 };
        case RangedUnitType::LONGBOWMAN:  return Color{ 46, 125, 50, 255 };
        case RangedUnitType::ARBALETRIER: return Color{ 66, 135, 245, 255 };
        case RangedUnitType::ECLAIREUR:   return Color{ 245, 194, 66, 255 };
        case RangedUnitType::ARQUEBUSIER: return Color{ 158, 92, 64, 255 };
        default:                          return RAYWHITE;
    }
}

void DrawUnitVisual(
    const RangedUnitInstance& unit,
    const Texture2D& tex,
    float radius,
    bool isHovered,
    bool showRange
) {
    if (unit.selected) {
        DrawCircleLines(static_cast<int>(unit.position.x), static_cast<int>(unit.position.y), radius + 6.0f, GOLD);
        DrawCircleLines(static_cast<int>(unit.position.x), static_cast<int>(unit.position.y), unit.range, Fade(GOLD, 0.45f));
        DrawCircleV(unit.position, unit.range, Fade(GOLD, 0.05f));
    } else if (showRange && isHovered) {
        DrawCircleLines(static_cast<int>(unit.position.x), static_cast<int>(unit.position.y), unit.range, Fade(GOLD, 0.55f));
        DrawCircleV(unit.position, unit.range, Fade(GOLD, 0.06f));
    }

    if (unit.hasMoveOrder) {
        DrawLineEx(unit.position, unit.targetPosition, 1.5f, Fade(GOLD, 0.65f));
        DrawCircleLines(static_cast<int>(unit.targetPosition.x), static_cast<int>(unit.targetPosition.y), 4.0f, GOLD);
    }

    if (tex.id != 0) {
        const float size = radius * 2.4f;
        const float widthSigned = unit.facingRight
            ? static_cast<float>(tex.width)
            : -static_cast<float>(tex.width);
        const Rectangle src = { 0.0f, 0.0f, widthSigned, static_cast<float>(tex.height) };
        const Rectangle dst = { unit.position.x - size * 0.5f, unit.position.y - size * 0.5f, size, size };
        DrawTexturePro(tex, src, dst, { 0.0f, 0.0f }, 0.0f, WHITE);
    } else {
        const Color baseColor = GetFallbackColor(unit.type);
        DrawCircleV(unit.position, radius, baseColor);
        DrawCircleLines(
            static_cast<int>(unit.position.x),
            static_cast<int>(unit.position.y),
            radius,
            (unit.selected || isHovered) ? GOLD : RAYWHITE
        );
    }

    if (unit.selected || isHovered) {
        const std::string unitName = RangedUnitDatabase::GetInfo(unit.type).name;
        const char* label = unitName.c_str();
        constexpr int fontSize = 13;
        const int textW = MeasureText(label, fontSize);
        const int boxX = static_cast<int>(unit.position.x) - textW / 2 - 6;
        const int boxY = static_cast<int>(unit.position.y) - static_cast<int>(radius) - 26;

        DrawRectangle(boxX, boxY, textW + 12, 18, Color{ 15, 22, 26, 230 });
        DrawRectangleLines(boxX, boxY, textW + 12, 18, GOLD);
        DrawText(label, boxX + 6, boxY + 2, fontSize, RAYWHITE);
    }
}

void DrawArrowProjectile(const RangedProjectile& proj) {
    if (!proj.active) {
        return;
    }

    const float len = Vector2Length(proj.velocity);
    const Vector2 unitDir = (len > 0.001f) ? Vector2Scale(proj.velocity, 1.0f / len) : Vector2{ 1.0f, 0.0f };
    const Vector2 tail = Vector2Subtract(proj.position, Vector2Scale(unitDir, 13.0f));
    DrawLineEx(tail, proj.position, 2.5f, Color{ 210, 175, 110, 255 });
    DrawCircleV(proj.position, 2.5f, LIGHTGRAY);
}

} // namespace

RangedUnitRenderer::~RangedUnitRenderer() {
    UnloadTextures();
}

float RangedUnitRenderer::GetUnitRadius(RangedUnitType type) {
    switch (type) {
        case RangedUnitType::LONGBOWMAN:  return 15.0f;
        case RangedUnitType::ARBALETRIER: return 16.0f;
        case RangedUnitType::ARQUEBUSIER: return 16.5f;
        case RangedUnitType::ECLAIREUR:   return 13.0f;
        case RangedUnitType::ARCHER:
        default:                          return 14.0f;
    }
}

void RangedUnitRenderer::LoadTextures(const std::string& baseFolder) {
    UnloadTextures();

    std::string folder = baseFolder;
    if (!folder.empty() && folder.back() != '/' && folder.back() != '\\') {
        folder += '/';
    }

    for (size_t i = 0; i < static_cast<size_t>(RangedUnitType::COUNT); ++i) {
        const auto type = static_cast<RangedUnitType>(i);
        const char* fileName = GetTextureFileName(type);
        if (!fileName) {
            continue;
        }

        const std::string fullPath = folder + fileName;
        if (FileExists(fullPath.c_str())) {
            textures_[i] = LoadTexture(fullPath.c_str());
            if (textures_[i].id != 0) {
                SetTextureFilter(textures_[i], TEXTURE_FILTER_BILINEAR);
            }
        } else {
            textures_[i] = Texture2D{};
        }
    }

    texturesLoaded_ = true;
}

void RangedUnitRenderer::UnloadTextures() {
    if (!texturesLoaded_) {
        return;
    }

    if (IsWindowReady()) {
        for (Texture2D& tex : textures_) {
            if (tex.id != 0) {
                UnloadTexture(tex);
                tex = Texture2D{};
            }
        }
    } else {
        for (Texture2D& tex : textures_) {
            tex = Texture2D{};
        }
    }

    texturesLoaded_ = false;
}

void RangedUnitRenderer::Draw(const RangedUnitSystem& unitSystem, Vector2 mouse, bool showRangesOnHover) const {
    if (unitSystem.HasRallyPoint()) {
        DrawRallyFlag(unitSystem.GetRallyPoint());
    }

    for (const auto& unit : unitSystem.GetUnits()) {
        const float radius = GetUnitRadius(unit.type);
        const bool isHovered = CheckCollisionPointCircle(mouse, unit.position, radius + 6.0f);
        const size_t idx = static_cast<size_t>(unit.type);
        const Texture2D& tex = (idx < textures_.size()) ? textures_[idx] : Texture2D{};
        DrawUnitVisual(unit, tex, radius, isHovered, showRangesOnHover);
    }

    for (const auto& proj : unitSystem.GetProjectiles()) {
        DrawArrowProjectile(proj);
    }
}

void RangedUnitRenderer::DrawSelectedUnitTypeOverlay(
    const RangedUnitSystem& unitSystem,
    RangedUnitType selectedType
) const {
    const auto& info = RangedUnitDatabase::GetInfo(selectedType);

    int sameTypeCount = 0;
    for (const auto& u : unitSystem.GetUnits()) {
        if (u.type == selectedType) {
            ++sameTypeCount;
        }
    }

    constexpr Rectangle box = { 18.0f, 92.0f, 360.0f, 36.0f };
    DrawRectangleRounded(box, 0.25f, 6, Color{ 14, 22, 26, 235 });
    DrawRectangleRoundedLinesEx(box, 0.25f, 6, 1.5f, GOLD);

    DrawText(
        TextFormat("Type archer : %s (x%d)", info.name.c_str(), sameTypeCount),
        static_cast<int>(box.x) + 12,
        static_cast<int>(box.y) + 10,
        14,
        RAYWHITE
    );
}