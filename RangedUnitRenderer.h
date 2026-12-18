#ifndef RANGED_UNIT_RENDERER_H
#define RANGED_UNIT_RENDERER_H
#include <array>
#include <string>
#include "RangedUnitData.h"
#include "raylib.h"
class RangedUnitSystem;
struct RangedUnitInstance;
struct RangedProjectile;
class RangedUnitRenderer {
public:
    RangedUnitRenderer() = default;
    ~RangedUnitRenderer();

    // Charge les sprites optionnels depuis un dossier (ex: "asset/units/ranged")
    // Si un fichier manque, le rendu utilise automatiquement les formes de secours
    void LoadTextures(const std::string& baseFolder);
    void UnloadTextures();
    // Dessine les unités à distance, leurs barres de vie et leurs projectiles
    void Draw(const RangedUnitSystem& unitSystem, Vector2 mouse, bool showRangesOnHover = true) const;
    // Affiche le type d'archer choisi lorsqu'au moins une unité est active
    void DrawSelectedUnitTypeOverlay(const RangedUnitSystem& unitSystem, RangedUnitType selectedType) const;
private:
    void DrawUnit(const RangedUnitInstance& unit, bool isHovered, bool showRange) const;
    void DrawHealthBar(const RangedUnitInstance& unit) const;
    void DrawProjectile(const RangedProjectile& proj) const;
    static Color GetFallbackColor(RangedUnitType type);
    static float GetUnitRadius(RangedUnitType type);
    std::array<Texture2D, static_cast<size_t>(RangedUnitType::COUNT)> textures_{};
    bool texturesLoaded_ = false;
};

#endif // RANGED_UNIT_RENDERER_H