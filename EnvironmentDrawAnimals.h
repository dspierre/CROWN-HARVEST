//
// Created by pmboulnois on 20/11/2026.
//
#pragma once

#include <vector>
#include "raylib.h"

enum class AnimalKind {
    BIRD,
    COW,
    SHEEP,
    PIG,
    CHICKEN,
    BEAR,
    WOLF,
    IBEX
};

struct AmbientAnimal {
    AnimalKind kind = AnimalKind::CHICKEN;
    Vector2 position = { 0.0f, 0.0f };
    Vector2 homePosition = { 0.0f, 0.0f };
    float speed = 12.0f;
    float direction = 1.0f; // 1.0f = droite, -1.0f = gauche
    float phase = 0.0f;     // Décalage d'animation
    float roamRadius = 24.0f;
    float stateTimer = 1.5f;
    bool moving = true;
};

class EnvironmentDrawAnimals {
public:
    EnvironmentDrawAnimals();
    void InitDefaultAnimals(float screenWidth, float screenHeight);
    void Clear();
    void AddAnimal(AnimalKind kind, Vector2 position, float roamRadius = 24.0f, float speed = 12.0f);
    void Update(float dt, float screenWidth, float screenHeight);
    void DrawGroundAnimals(float time) const;
    void DrawGroundAnimalsScaled(float time, float baseScale = 1.0f) const;
    void DrawAnimalAtScale(const AmbientAnimal& animal, float time, float scale = 1.0f) const;
    void DrawFlyingBirds(float time) const;

private:
    std::vector<AmbientAnimal> animals;

    void UpdateGroundAnimal(AmbientAnimal& animal, float dt, float screenWidth, float screenHeight);
    void UpdateBird(AmbientAnimal& animal, float dt, float screenWidth, float screenHeight);

    void DrawQuadLegs(
        const AmbientAnimal& animal,
        float time,
        float y,
        float back_x,
        float front_x,
        int leg_height,
        Color color,
        Color leg_far,
        const Color* hoof_col = nullptr
    ) const;

    void DrawWalkLegs(
        const AmbientAnimal& animal,
        float time,
        float y,
        float back_offset_x,
        float front_offset_x,
        int leg_height,
        Color color,
        const Color* hoof_col = nullptr
    ) const;

    void DrawCow(const AmbientAnimal& animal, float time) const;
    void DrawSheep(const AmbientAnimal& animal, float time) const;
    void DrawPig(const AmbientAnimal& animal, float time) const;
    void DrawChicken(const AmbientAnimal& animal, float time) const;
    void DrawBird(const AmbientAnimal& animal, float time) const;
    void DrawBear(const AmbientAnimal& animal, float time) const;
    void DrawWolf(const AmbientAnimal& animal, float time) const;
    void DrawIbex(const AmbientAnimal& animal, float time) const;
};