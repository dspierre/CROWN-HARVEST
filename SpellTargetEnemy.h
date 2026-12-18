//
// Created by pmboulnois on 21/11/2026.
//
#pragma once
#include <string>
#include "raylib.h"
struct SpellTargetEnemy {
    std::string name = "Ennemi";
    Vector2 position = { 0.0f, 0.0f };
    float hp = 100.0f;
    float maxHp = 100.0f;
    float armor = 0.0f;         // Ex: 0.25f = 25% de réduction de dégâts
    float moveSpeed = 50.0f;
    float slowTimer = 0.0f;     // Durée restante d'un ralentissement / gel
    float curseTimer = 0.0f;    // Durée restante d'une malédiction
    bool cursed = false;
    bool IsAlive() const;
    void ApplyDamage(float amount);
    void UpdateEffects(float dt);
};
