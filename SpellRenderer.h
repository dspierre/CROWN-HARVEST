//
// Created by pmboulnois on 19/11/2026.
//

#ifndef UNTITLED2_SPELLRENDERER_H
#define UNTITLED2_SPELLRENDERER_H
#endif //UNTITLED2_SPELLRENDERER_H
#ifndef SPELL_RENDERER_H
#define SPELL_RENDERER_H
#include "raylib.h"
#include "SpellData.h"
#include <array>
#include <string>

class SpellRenderer {
public:
    SpellRenderer();
    ~SpellRenderer();
    SpellRenderer(const SpellRenderer&) = delete;
    SpellRenderer& operator=(const SpellRenderer&) = delete;
    // Charge optionnellement les icônes depuis un dossier (ex: "assets/spells")
    void LoadIconsFromDirectory(const std::string& directory);
    void UnloadIcons();
    // Dessine l'icône d'un sort dans le rectangle donné (carte du grimoire, barre de sorts...)
    void DrawIcon(SpellType type, Rectangle bounds) const;
    // Dessine un effet visuel simple en jeu (zone ciblée, onde, barrière...)
    void DrawAreaEffect(SpellType type, Vector2 center, float radius, float progress = 0.0f) const;
    // Couleur thématique associée à chaque type de sort
    static Color GetSpellColor(SpellType type);
private:
    static constexpr int SpellCount = static_cast<int>(SpellType::COUNT);
    std::array<Texture2D, SpellCount> icons{};
    std::array<bool, SpellCount> iconLoaded{};
};
#endif // SPELL_RENDERER_H
