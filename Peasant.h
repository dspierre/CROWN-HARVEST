#ifndef PEASANT_H
#define PEASANT_H

#include "raylib.h"

enum class ResourceType {
    NONE,
    WHEAT,
    WOOD,
    STONE, DIAMENT
};

enum class PeasantState {
    IDLE,
    GOING_TO_RESOURCE,
    GATHERING,
    RETURNING_TO_BUILDING,
    GOING_TO_DROPOFF,
    BUILDING_FARM
};

struct Peasant {
    Vector2 position;
    Vector2 targetPosition;
    float speed;
    bool alive;
    float animTimer;
    int currentFrame;
    bool facingRight;
    bool selected;
    PeasantState state;
    ResourceType carriedResource;

    float workTimer;
    int carriedAmount;
    Vector2 assignedBuildingPos;
    Vector2 assignedNodePos;
    bool manualAssigned = false;  // Permet de gérer la réaffectation
    float gatherTimer;
    int assignedNodeIndex;
};

#endif