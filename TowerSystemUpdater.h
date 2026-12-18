// TowerSystemUpdater.h
#pragma once

#include <vector>

#include "raylib.h"
#include "TowerSystemInitializer.h"
#include "Types.h"

struct Enemy;
class Environment;
class EconomyManager;
class LevelManager;

class TowerSystemUpdater {
public:
    static void Update(TowerSystemContext& context,
                       float dt,
                       Vector2 mouse,
                       bool clickedHUD,
                       TowerType hudSelectedType,
                       int& gold,
                       const Environment& environment,
                       EconomyManager& economy,
                       const LevelManager& levelManager,
                       std::vector<Enemy>& enemies,
                       bool allowRightClickCancel = true);
};