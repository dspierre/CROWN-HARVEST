//
// Created by pmboulnois on 22/11/2026.
//

#include "TowerUnifiedRenderer.h"

#include <algorithm>
#include <cmath>

namespace {
int ToInt(float v) {
    return static_cast<int>(std::lround(v));
}

void DrawFacetedRoof(Vector2 pos, TowerType type, int level, float scale, float time) {
    const Vector2 apex = { pos.x, pos.y - 16.5f * scale };
    const float baseRadius = 14.5f * scale;
    const float rimRadius = 16.2f * scale;

    Color mainColor = Color{ 224, 38, 46, 255 };     // Rouge carmin éclatant
    Color darkFacet = Color{ 138, 18, 24, 255 };    // Facette ombrée
    Color lightFacet = Color{ 248, 86, 86, 255 };   // Facette éclairée
    Color goldTrim = Color{ 255, 206, 42, 255 };    // Bordure / cimier or
    Color inkColor = Color{ 24, 28, 36, 255 };      // Contour net

    if (type == TowerType::ARCHER) {
        mainColor = Color{ 34, 188, 76, 255 };      // Vert émeraude vif
        darkFacet = Color{ 16, 108, 44, 255 };
        lightFacet = Color{ 92, 224, 122, 255 };
        goldTrim = Color{ 255, 214, 58, 255 };
    } else if (level >= 3) {
        mainColor = Color{ 38, 112, 238, 255 };     // Bleu saphir royal
        darkFacet = Color{ 18, 56, 146, 255 };
        lightFacet = Color{ 102, 168, 255, 255 };
        goldTrim = Color{ 135, 232, 255, 255 };
    }

    // Rebord / collerette de base du toit
    DrawCircleV({ apex.x, apex.y + 3.5f * scale }, rimRadius, inkColor);
    DrawRing({ apex.x, apex.y + 3.5f * scale },
             rimRadius - 2.2f * scale,
             rimRadius - 0.4f * scale,
             0.0f,
             360.0f,
             28,
             goldTrim);

    // Cône / toit à facettes (8 côtés)
    constexpr int kSides = 8;
    const Vector2 roofBaseCenter = { apex.x, apex.y + 3.0f * scale };
    for (int i = 0; i < kSides; ++i) {
        const float a1 = -PI * 0.5f + (static_cast<float>(i) / static_cast<float>(kSides)) * (2.0f * PI);
        const float a2 = -PI * 0.5f + (static_cast<float>(i + 1) / static_cast<float>(kSides)) * (2.0f * PI);

        const Vector2 p1 = {
            roofBaseCenter.x + std::cos(a1) * baseRadius,
            roofBaseCenter.y + std::sin(a1) * baseRadius * 0.85f
        };
        const Vector2 p2 = {
            roofBaseCenter.x + std::cos(a2) * baseRadius,
            roofBaseCenter.y + std::sin(a2) * baseRadius * 0.85f
        };

        Color facetCol = mainColor;
        if (i == 0 || i == 7) {
            facetCol = lightFacet;
        } else if (i >= 2 && i <= 5) {
            facetCol = darkFacet;
        }

        DrawTriangle(apex, p2, p1, facetCol);
        DrawLineEx(apex, p1, std::max(1.4f, 1.6f * scale), inkColor);
        DrawLineEx(p1, p2, std::max(1.5f, 1.8f * scale), inkColor);
    }

    // Bandeau décoratif à mi-hauteur du toit
    const float midRatio = 0.52f;
    for (int i = 0; i < kSides; ++i) {
        const float a1 = -PI * 0.5f + (static_cast<float>(i) / static_cast<float>(kSides)) * (2.0f * PI);
        const float a2 = -PI * 0.5f + (static_cast<float>(i + 1) / static_cast<float>(kSides)) * (2.0f * PI);
        const Vector2 m1 = {
            apex.x + (roofBaseCenter.x + std::cos(a1) * baseRadius - apex.x) * midRatio,
            apex.y + (roofBaseCenter.y + std::sin(a1) * baseRadius * 0.85f - apex.y) * midRatio
        };
        const Vector2 m2 = {
            apex.x + (roofBaseCenter.x + std::cos(a2) * baseRadius - apex.x) * midRatio,
            apex.y + (roofBaseCenter.y + std::sin(a2) * baseRadius * 0.85f - apex.y) * midRatio
        };
        DrawLineEx(m1, m2, std::max(1.2f, 1.4f * scale), Fade(goldTrim, 0.85f));
    }

    // Pointe / épi de faîtage doré au sommet
    const float pulse = 0.90f + 0.10f * std::sin(time * 4.2f);
    const float finialR = ((level >= 2) ? 4.6f : 3.5f) * scale * pulse;
    DrawCircleV(apex, finialR + 1.5f * scale, inkColor);
    DrawCircleV(apex, finialR, goldTrim);
    DrawCircleLines(ToInt(apex.x), ToInt(apex.y), finialR, RAYWHITE);
}
} // namespace

void TowerUnifiedRenderer::DrawUnifiedTower(Vector2 pos,
                                            TowerType type,
                                            int level,
                                            float scale,
                                            float time,
                                            bool isSelected) {
    const float s = (scale > 0.0f) ? scale : 1.0f;
    const int safeLevel = std::max(1, level);

    // 1. Ombre portée sous la tour
    DrawShadowEllipse(pos.x + 5.0f * s, pos.y + 20.0f * s, 30.0f * s, 13.0f * s);

    // 2. Socle en pierre avec bordure nette
    DrawStoneBase(pos, s);

    // 3. Corps de la tour, créneaux et toit à facettes
    DrawIdenticalTowerBody(pos, s, time);
    DrawBattlements(pos, 19.0f * s, s, Color{ 202, 208, 220, 255 }, Color{ 24, 28, 36, 255 });
    DrawFacetedRoof(pos, type, safeLevel, s, time);

    // 4. Badges de niveau à partir du niveau 2
    if (safeLevel >= 2) {
        DrawLevelBadge(pos, safeLevel, s);
    }

    // 5. Contour de sélection si la tour est sélectionnée
    if (isSelected) {
        DrawSelectionOutline(pos, 34.0f * s, Color{ 255, 215, 0, 255 });
    }
}

void TowerUnifiedRenderer::DrawBattlements(Vector2 pos,
                                           float radius,
                                           float scale,
                                           Color stoneColor,
                                           Color outlineColor) {
    constexpr int kMerlons = 8;
    const float merlonRadius = 4.2f * scale;
    const float orbit = radius - 1.0f * scale;

    for (int i = 0; i < kMerlons; ++i) {
        const float angle = (static_cast<float>(i) / static_cast<float>(kMerlons)) * (2.0f * PI);
        const float mx = pos.x + std::cos(angle) * orbit;
        const float my = pos.y + std::sin(angle) * orbit;
        DrawCircleV({ mx, my }, merlonRadius, stoneColor);
        DrawCircleLines(ToInt(mx), ToInt(my), merlonRadius, outlineColor);
    }
}

void TowerUnifiedRenderer::DrawShadowEllipse(float centerX,
                                            float centerY,
                                            float radiusX,
                                            float radiusY) {
    DrawEllipse(ToInt(centerX), ToInt(centerY), radiusX, radiusY, Fade(BLACK, 0.38f));
}

void TowerUnifiedRenderer::DrawStoneBase(Vector2 pos, float scale) {
    const float outerR = 24.5f * scale;
    const float innerR = 20.0f * scale;
    const Color inkColor = Color{ 24, 28, 36, 255 };

    // Base extérieure et couronne intérieure
    DrawCircleV(pos, outerR, Color{ 76, 84, 98, 255 });
    DrawRing(pos, outerR - 1.8f * scale, outerR, 0.0f, 360.0f, 32, inkColor);

    DrawCircleV(pos, innerR, Color{ 144, 152, 168, 255 });
    DrawRing(pos, innerR - 1.4f * scale, innerR, 0.0f, 360.0f, 28, inkColor);

    // 4 petits contreforts d'angle autour du socle
    for (int i = 0; i < 4; ++i) {
        const float angle = PI * 0.25f + static_cast<float>(i) * (PI * 0.5f);
        const Vector2 buttress = {
            pos.x + std::cos(angle) * (21.5f * scale),
            pos.y + std::sin(angle) * (21.5f * scale)
        };
        DrawCircleV(buttress, 3.6f * scale, Color{ 110, 118, 134, 255 });
        DrawCircleLines(ToInt(buttress.x), ToInt(buttress.y), 3.6f * scale, inkColor);
    }
}

void TowerUnifiedRenderer::DrawIdenticalTowerBody(Vector2 pos, float scale, float time) {
    (void)time;
    const float bodyR = 17.0f * scale;
    const Color inkColor = Color{ 24, 28, 36, 255 };

    // Fût principal en pierre claire avec contour net
    DrawCircleV(pos, bodyR, Color{ 212, 218, 228, 255 });
    DrawRing(pos, bodyR - 1.6f * scale, bodyR, 0.0f, 360.0f, 32, inkColor);

    // Liseré de pierre intermédiaire
    DrawRing(pos, bodyR - 4.2f * scale, bodyR - 3.0f * scale, 0.0f, 360.0f, 28, Fade(DARKGRAY, 0.45f));

    // Deux meurtrières / fenêtres encadrées d'or sur les côtés
    const float winOffsetX = 8.2f * scale;
    const float winOffsetY = 6.5f * scale;
    const int winW = std::max(3, ToInt(3.6f * scale));
    const int winH = std::max(6, ToInt(7.0f * scale));

    const int leftX = ToInt(pos.x - winOffsetX) - winW / 2;
    const int rightX = ToInt(pos.x + winOffsetX) - winW / 2;
    const int winY = ToInt(pos.y + winOffsetY) - winH / 2;

    DrawRectangle(leftX - 1, winY - 1, winW + 2, winH + 2, Color{ 255, 206, 42, 255 });
    DrawRectangle(leftX, winY, winW, winH, Color{ 22, 26, 34, 255 });

    DrawRectangle(rightX - 1, winY - 1, winW + 2, winH + 2, Color{ 255, 206, 42, 255 });
    DrawRectangle(rightX, winY, winW, winH, Color{ 22, 26, 34, 255 });
}

void TowerUnifiedRenderer::DrawLevelBadge(Vector2 pos, int level, float scale) {
    const int stars = std::min(level - 1, 5);
    const float radius = 27.5f * scale;

    DrawRing(pos,
             radius - 1.4f * scale,
             radius,
             0.0f,
             360.0f,
             36,
             Color{ 255, 210, 48, 255 });

    for (int i = 0; i < stars; ++i) {
        const float angle = -PI * 0.5f + (static_cast<float>(i) - (stars - 1) * 0.5f) * 0.36f;
        const float bx = pos.x + std::cos(angle) * radius;
        const float by = pos.y + std::sin(angle) * radius;
        DrawCircleV({ bx, by }, 4.2f * scale, Color{ 24, 28, 36, 255 });
        DrawCircleV({ bx, by }, 3.0f * scale, Color{ 255, 218, 56, 255 });
    }
}

void TowerUnifiedRenderer::DrawSelectionOutline(Vector2 pos, float radius, Color color) {
    DrawRing(pos, radius - 2.2f, radius + 1.2f, 0.0f, 360.0f, 40, color);
    DrawCircleLines(ToInt(pos.x), ToInt(pos.y), radius + 4.5f, Fade(color, 0.7f));
}