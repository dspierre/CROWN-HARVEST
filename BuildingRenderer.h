#ifndef BUILDING_RENDERER_H
#define BUILDING_RENDERER_H

#include "raylib.h"
#include "BuildingData.h"
#include "SpellSystem.h"

struct PlacedBuilding;

class BuildingRenderer {
public:
    static void DrawBuilding(BuildingType type, Vector2 position, float time);
    void DrawPlacedBuilding(const PlacedBuilding& placed_building, float time, bool is_selected) const;
    void DrawPlacementGhost(BuildingType building, Vector2 mouse, bool can_build_more_of_type) const;
};

#endif