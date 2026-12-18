//
// Created by pmboulnois on 22/11/2026.
//

#ifndef UNTITLED2_TOWERUNIFIEDRENDERER_H
#define UNTITLED2_TOWERUNIFIEDRENDERER_H

#endif //UNTITLED2_TOWERUNIFIEDRENDERER_H
//
// Created by pmboulnois on 22/11/2026.
//

#pragma once

#include "raylib.h"
#include "Types.h"

class TowerUnifiedRenderer {
public:
    static void DrawBattlements(Vector2 pos, float x, float s, Color color, Color color1);

    static void DrawUnifiedTower(Vector2 pos,
                                 TowerType type,
                                 int level,
                                 float scale,
                                 float time,
                                 bool isSelected);

private:
    static void DrawShadowEllipse(float centerX, float centerY, float radiusX, float radiusY);
    static void DrawStoneBase(Vector2 pos, float scale);
    static void DrawIdenticalTowerBody(Vector2 pos, float scale, float time);
    static void DrawLevelBadge(Vector2 pos, int level, float scale);
    static void DrawSelectionOutline(Vector2 pos, float radius, Color color);
};
