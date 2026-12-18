#include "BuildingRenderer.h"
#include "TowerUnifiedRenderer.h"
#include <cmath>

void BuildingRenderer::DrawBuilding(BuildingType type, Vector2 pos, float time) {
    const int cx = static_cast<int>(pos.x);
    const int cy = static_cast<int>(pos.y);

    switch (type) {
        case BuildingType::MAISON:
            DrawRectangle(cx - 16, cy - 12, 32, 28, (Color){ 160, 82, 45, 255 });
            DrawTriangle({pos.x - 20, pos.y - 12}, {pos.x + 20, pos.y - 12}, {pos.x, pos.y - 28}, (Color){ 139, 69, 19, 255 });
            DrawRectangle(cx - 5, cy + 2, 10, 14, (Color){ 92, 51, 23, 255 });
            break;

        case BuildingType::ARCHERIE:
            DrawRectangle(cx - 14, cy - 14, 28, 28, (Color){ 112, 128, 144, 255 });
            DrawCircle(cx, cy - 4, 8, (Color){ 70, 80, 90, 255 });
            DrawRectangle(cx - 3, cy - 20, 6, 8, (Color){ 80, 90, 100, 255 });
            break;

        case BuildingType::ACADEMIE:
            DrawRectangle(cx - 18, cy - 12, 36, 26, (Color){ 218, 165, 32, 255 });
            DrawTriangle({pos.x - 18, pos.y - 12}, {pos.x, pos.y - 26}, {pos.x + 18, pos.y - 12}, (Color){ 184, 134, 11, 255 });
            DrawCircle(cx, cy - 28, 4, SKYBLUE);
            break;

        case BuildingType::ECURIE:
            DrawRectangle(cx - 20, cy - 10, 40, 24, (Color){ 139, 90, 43, 255 });
            DrawRectangle(cx - 16, cy - 20, 32, 12, (Color){ 160, 110, 60, 255 });
            DrawRectangle(cx - 10, cy - 2, 20, 16, (Color){ 80, 50, 20, 255 });
            break;

        case BuildingType::TOUR_DEFENSE:
            TowerUnifiedRenderer::DrawUnifiedTower(
                pos,
                TowerType::ARCHER,
                1,
                1.0f,
                time,
                false
            );
            break;

        case BuildingType::FERME:
            DrawRectangle(cx - 16, cy - 10, 32, 22, (Color){ 139, 115, 85, 255 });
            DrawTriangle({pos.x - 18, pos.y - 10}, {pos.x + 18, pos.y - 10}, {pos.x, pos.y - 22}, (Color){ 244, 164, 96, 255 });
            DrawRectangle(cx - 3, cy, 6, 12, (Color){ 100, 70, 40, 255 });
            break;

        case BuildingType::SCIERIE:
            DrawRectangle(cx - 16, cy - 12, 32, 24, (Color){ 205, 133, 63, 255 });
            DrawRectangle(cx - 12, cy - 22, 24, 12, (Color){ 222, 184, 135, 255 });
            DrawCircle(cx, cy - 16, 5, GOLD);
            break;

        case BuildingType::CARRIERE:
            DrawRectangle(cx - 17, cy - 10, 34, 22, (Color){ 110, 115, 120, 255 });
            DrawRectangle(cx - 14, cy - 16, 12, 8, (Color){ 155, 160, 165, 255 });
            DrawRectangle(cx + 1,  cy - 14, 13, 8, (Color){ 135, 140, 145, 255 });
            break;

        case BuildingType::MINE:
            DrawRectangle(cx - 17, cy - 14, 34, 28, (Color){ 95, 85, 80, 255 });
            DrawCircle(cx, cy + 4, 8, (Color){ 25, 25, 30, 255 });
            {
                float glint = 0.6f + 0.4f * sinf(time * 6.0f);
                DrawCircle(cx - 9, cy - 8, 3, Fade(GOLD, glint));
                DrawCircle(cx + 9, cy - 6, 3, Fade(SKYBLUE, glint));
            }
            break;

        case BuildingType::FABRIQUE_DE_SOIE:
            DrawRectangle(cx - 17, cy - 12, 34, 26, (Color){ 220, 210, 225, 255 });
            DrawRectangle(cx - 19, cy - 18, 38, 7, (Color){ 235, 145, 180, 255 });
            DrawRectangle(cx - 4,  cy - 2, 8, 16, (Color){ 185, 95, 135, 255 });
            break;

        case BuildingType::VIGNE:
            DrawRectangle(cx - 18, cy - 8, 36, 20, (Color){ 110, 75, 45, 255 });
            DrawCircle(cx - 10, cy - 10, 6, (Color){ 125, 65, 145, 255 });
            DrawCircle(cx,      cy - 12, 7, (Color){ 90, 155, 70, 255 });
            DrawCircle(cx + 10, cy - 10, 6, (Color){ 125, 65, 145, 255 });
            break;

        case BuildingType::PLANTATION_DE_ROSEAUX:
            {
                float sway = sinf(time * 3.5f) * 2.5f;
                DrawRectangle(cx - 18, cy + 4, 36, 8, (Color){ 55, 115, 145, 255 });
                DrawLineEx({pos.x - 10.0f, pos.y + 6.0f}, {pos.x - 10.0f + sway, pos.y - 16.0f}, 2.5f, (Color){ 110, 175, 85, 255 });
                DrawLineEx({pos.x,         pos.y + 6.0f}, {pos.x + sway,         pos.y - 20.0f}, 2.5f, (Color){ 130, 190, 95, 255 });
                DrawLineEx({pos.x + 10.0f, pos.y + 6.0f}, {pos.x + 10.0f + sway, pos.y - 15.0f}, 2.5f, (Color){ 110, 175, 85, 255 });
            }
            break;

        default:
            DrawRectangle(cx - 14, cy - 14, 28, 28, MAGENTA);
            break;
    }
}