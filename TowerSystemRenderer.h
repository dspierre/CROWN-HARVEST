// TowerSystemRenderer.h
#pragma once

#include "raylib.h"
#include "TowerSystemInitializer.h"

class Environment;
class LevelManager;

class TowerSystemRenderer {
public:
    static void PhaseDRAW(const TowerSystemContext& context,
                          Vector2 mouse,
                          float time,
                          bool clickedHUD,
                          int gold,
                          const Environment& environment,
                          const LevelManager& levelManager);

    static void Draw(const TowerSystemContext& context,
                     Vector2 mouse,
                     float time,
                     bool clickedHUD,
                     int gold,
                     const Environment& environment,
                     const LevelManager& levelManager);
};