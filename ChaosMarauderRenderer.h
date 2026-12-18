//
// Created by pmboulnois on 04/12/2026.
//

#ifndef UNTITLED2_CHAOSMARAUDERRENDERER_H
#define UNTITLED2_CHAOSMARAUDERRENDERER_H

#endif //UNTITLED2_CHAOSMARAUDERRENDERER_H
//
// Created for Chaos Marauder variants (raylib)
//
#ifndef CHAOS_MARAUDER_RENDERER_H
#define CHAOS_MARAUDER_RENDERER_H

#include <array>
#include <string>
#include "raylib.h"
#include "ChaosBarracksData.h"

class ChaosMarauderSystem;
struct ChaosMarauderInstance;

class ChaosMarauderRenderer {
public:
    ChaosMarauderRenderer() = default;
    ~ChaosMarauderRenderer();
    void LoadTextures(const std::string& baseFolder);
    void UnloadTextures();
    void Draw(const ChaosMarauderSystem& unitSystem, Vector2 mouse) const;
    void DrawSelectedMarauderOverlay(const ChaosMarauderSystem& unitSystem) const;
    void DrawBarracksVariantsPreview(Vector2 panelOrigin, int selectedIndex) const;

    void Draw(const ChaosMarauderSystem & unit_system);

private:
    void DrawUnit(const ChaosMarauderInstance& unit, bool isHovered) const;
    void DrawHealthBar(const ChaosMarauderInstance& unit) const;

    static Color GetFallbackColor(ChaosMarauderType type);
    static float GetUnitRadius(ChaosMarauderType type);
    std::array<Texture2D, static_cast<size_t>(ChaosMarauderType::COUNT)> textures_{};
    bool texturesLoaded_ = false;
};

#endif // CHAOS_MARAUDER_RENDERER_H