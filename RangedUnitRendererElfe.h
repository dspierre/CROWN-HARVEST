//
// Created by pmboulnois on 06/12/2026.
//

#ifndef UNTITLED2_RANGEDUNITRENDERERELFE_H
#define UNTITLED2_RANGEDUNITRENDERERELFE_H

#endif //UNTITLED2_RANGEDUNITRENDERERELFE_H
//
// Created for Elven Ranged Units Renderer.
//
#ifndef RANGED_UNIT_RENDERER_ELFE_H
#define RANGED_UNIT_RENDERER_ELFE_H

#include <array>
#include <string>
#include "RangedUnitDataElfe.h"
#include "raylib.h"

class RangedUnitSystem;
struct RangedUnitInstance;
struct RangedProjectile;

class RangedUnitRendererElfe {
public:
    RangedUnitRendererElfe() = default;
    ~RangedUnitRendererElfe();
    // Charge les sprites optionnels depuis un dossier (ex: "asset/units/ranged_elf")
    // Si un fichier manque, le rendu utilise automatiquement les formes de secours
    void LoadTextures(const std::string& baseFolder);
    void UnloadTextures();
    // Dessine les archers elfiques, leurs barres de vie et leurs projectiles
    void Draw(const RangedUnitSystem& unitSystem, Vector2 mouse, bool showRangesOnHover = true) const;
    // Affiche le type d'archer elfique selectionne lorsqu'au moins une unite est active
    void DrawSelectedUnitTypeOverlay(const RangedUnitSystem& unitSystem, ElfRangedUnitType selectedType) const;
private:
    void DrawUnit(const RangedUnitInstance& unit, bool isHovered, bool showRange) const;
    void DrawHealthBar(const RangedUnitInstance& unit) const;
    void DrawProjectile(const RangedProjectile& proj) const;
    static ElfRangedUnitType ResolveUnitType(const RangedUnitInstance& unit);
    static Color GetFallbackColor(ElfRangedUnitType type);
    static float GetUnitRadius(ElfRangedUnitType type);

    std::array<Texture2D, static_cast<size_t>(ElfRangedUnitType::COUNT)> textures_{};
    bool texturesLoaded_ = false;
};

#endif // RANGED_UNIT_RENDERER_ELFE_H