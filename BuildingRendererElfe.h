//
// Created by pmboulnois on 06/12/2026.
//

#ifndef UNTITLED2_BUILDINGRENDERERELFE_H
#define UNTITLED2_BUILDINGRENDERERELFE_H

#endif //UNTITLED2_BUILDINGRENDERERELFE_H
#ifndef BUILDING_RENDERER_ELFE_H
#define BUILDING_RENDERER_ELFE_H

#include "raylib.h"
#include "BuildingDataElfes.h"
#include "SpellSystem.h"

struct PlacedElfBuilding;

class BuildingRendererElfe {
public:
    static void DrawBuilding(ElfBuildingType type, Vector2 position, float time);
    void DrawPlacedBuilding(const PlacedElfBuilding& placed_building, float time, bool is_selected) const;
    void DrawPlacementGhost(ElfBuildingType building, Vector2 mouse, bool can_build_more_of_type) const;
};

#endif