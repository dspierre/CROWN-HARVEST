//
// Created by pmboulnois on 22/11/2026.
//

#include "TowerPlacementFeedback.h"

#include <cmath>
#include <cstdio>

#include "TowerConfig.h"

namespace {
constexpr float kDefaultRadius = 20.0f;
constexpr float kDefaultRange = 150.0f;
constexpr float kMinRadius = 6.0f;
constexpr float kMinRange = 20.0f;
constexpr int kRangeSegments = 48;
} // namespace

void TowerPlacementFeedback::Clear() {
}

void TowerPlacementFeedback::DrawGhostPreview(Vector2 pos,
                                              TowerType type,
                                              float radius,
                                              float range,
                                              bool canPlace) const {
    DrawGhostPreview(pos, type, radius, range, canPlace, -1, nullptr);
}

void TowerPlacementFeedback::DrawGhostPreview(Vector2 pos,
                                              TowerType type,
                                              float radius,
                                              float range,
                                              bool canPlace,
                                              int cost,
                                              const char* statusOverride) const {
    if (type == TowerType::NONE) {
        return;
    }

    const float safeRadius = (radius > 0.0f) ? (radius < kMinRadius ? kMinRadius : radius) : kDefaultRadius;
    const float safeRange = (range > 0.0f) ? (range < kMinRange ? kMinRange : range) : kDefaultRange;

    DrawRangeIndicator(pos, safeRange, canPlace);
    DrawFootprintIndicator(pos, safeRadius, canPlace);
    DrawGhostLabel(pos, type, safeRadius, canPlace, cost, statusOverride);
}

void TowerPlacementFeedback::DrawRangeIndicator(Vector2 pos,
                                                float range,
                                                bool canPlace) const {
    const float r = (range > 0.0f) ? range : kDefaultRange;
    const Color fillColor = canPlace ? Fade(SKYBLUE, 0.09f) : Fade(RED, 0.07f);
    const Color ringColor = canPlace ? Fade(SKYBLUE, 0.55f) : Fade(RED, 0.50f);

    DrawCircleV(pos, r, fillColor);
    DrawCircleLines(static_cast<int>(pos.x),
                    static_cast<int>(pos.y),
                    r,
                    ringColor);

    // Anneau pointillé léger pour mieux distinguer la portée sur le terrain
    for (int i = 0; i < kRangeSegments; i += 2) {
        const float a0 = (static_cast<float>(i) / static_cast<float>(kRangeSegments)) * (2.0f * PI);
        const float a1 = (static_cast<float>(i + 1) / static_cast<float>(kRangeSegments)) * (2.0f * PI);
        const Vector2 p0 = { pos.x + std::cos(a0) * r, pos.y + std::sin(a0) * r };
        const Vector2 p1 = { pos.x + std::cos(a1) * r, pos.y + std::sin(a1) * r };
        DrawLineV(p0, p1, canPlace ? Fade(RAYWHITE, 0.45f) : Fade(ORANGE, 0.45f));
    }
}

void TowerPlacementFeedback::DrawFootprintIndicator(Vector2 pos,
                                                  float radius,
                                                  bool canPlace) const {
    const float rad = (radius > 0.0f) ? radius : kDefaultRadius;
    const Color bodyFill = canPlace ? Fade(GREEN, 0.24f) : Fade(RED, 0.28f);
    const Color borderColor = canPlace ? LIME : RED;
    const Color accentColor = canPlace ? RAYWHITE : ORANGE;

    // Ombre légère sous l'emprise
    DrawEllipse(static_cast<int>(pos.x + 3.0f),
                static_cast<int>(pos.y + rad * 0.65f),
                rad * 1.05f,
                rad * 0.45f,
                Fade(BLACK, 0.25f));

    // Disque et contours d'emprise
    DrawCircleV(pos, rad, bodyFill);
    DrawCircleLines(static_cast<int>(pos.x),
                    static_cast<int>(pos.y),
                    rad,
                    borderColor);
    DrawCircleLines(static_cast<int>(pos.x),
                    static_cast<int>(pos.y),
                    rad * 0.85f,
                    Fade(accentColor, 0.45f));

    // Croix centrale de précision
    const float cross = std::max(5.0f, rad * 0.30f);
    DrawLineV({ pos.x - cross, pos.y }, { pos.x + cross, pos.y }, accentColor);
    DrawLineV({ pos.x, pos.y - cross }, { pos.x, pos.y + cross }, accentColor);
}

void TowerPlacementFeedback::DrawGhostLabel(Vector2 pos,
                                          TowerType type,
                                          float radius,
                                          bool canPlace,
                                          int cost,
                                          const char* statusOverride) const {
    const TowerConfig& cfg = TowerCatalog::GetConfig(type);
    const char* towerName = cfg.name.empty() ? "Tour" : cfg.name.c_str();

    char buffer[160];
    if (statusOverride != nullptr && statusOverride[0] != '\0') {
        if (cost >= 0) {
            std::snprintf(buffer, sizeof(buffer), "%s (%d Or) - %s", towerName, cost, statusOverride);
        } else {
            std::snprintf(buffer, sizeof(buffer), "%s - %s", towerName, statusOverride);
        }
    } else if (cost >= 0) {
        std::snprintf(buffer,
                      sizeof(buffer),
                      "%s (%d Or) - %s",
                      towerName,
                      cost,
                      canPlace ? "Valide" : "Bloque");
    } else {
        std::snprintf(buffer,
                      sizeof(buffer),
                      "%s - %s",
                      towerName,
                      canPlace ? "Valide" : "Bloque");
    }

    constexpr int fontSize = 14;
    const int textWidth = MeasureText(buffer, fontSize);
    constexpr int padX = 8;
    constexpr int boxHeight = 22;
    const int boxWidth = textWidth + padX * 2;
    const int boxX = static_cast<int>(pos.x) - (boxWidth / 2);
    const int boxY = static_cast<int>(pos.y - radius - static_cast<float>(boxHeight) - 10.0f);

    const Color textColor = canPlace ? LIME : Color{ 255, 110, 110, 255 };
    const Color borderColor = canPlace ? Fade(LIME, 0.75f) : Fade(RED, 0.80f);

    DrawRectangle(boxX, boxY, boxWidth, boxHeight, Fade(Color{ 15, 18, 26, 255 }, 0.85f));
    DrawRectangleLines(boxX, boxY, boxWidth, boxHeight, borderColor);
    DrawText(buffer, boxX + padX, boxY + 4, fontSize, textColor);
}