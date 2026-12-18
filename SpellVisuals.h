//
// Created by pmboulnois on 21/11/2026.
//
#ifndef UNTITLED2_SPELLVISUALS_H
#define UNTITLED2_SPELLVISUALS_H
#endif //UNTITLED2_SPELLVISUALS_H
#pragma once
#include "raylib.h"
// Suppose que SpellType est déjà défini dans ton header de sorts ;
// garde l'include correspondant au-dessus de SpellVisuals.h.
enum class SpellType;
namespace SpellVisuals {
    void DrawSpellIllustration(SpellType type, Vector2 center, float radius, float time, float intensity = 1.0f);
    void DrawChainLightningVisual(const Vector2* points, int count, float time);
    void DrawFireWallVisual(Vector2 start, Vector2 end, float thickness, float time);
} // namespace SpellVisuals