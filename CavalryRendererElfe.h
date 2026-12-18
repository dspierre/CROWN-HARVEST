//
// Created by pmboulnois on 10/12/2026.
//

#ifndef CAVALRY_RENDERER_ELFE_H
#define CAVALRY_RENDERER_ELFE_H

#include <array>
#include <string>
#include "raylib.h"
#include "CavalryUnitData.h"

enum class CavalryTypeElfe {
    ECLAIREUR_SYLVESTRE,
    CAVALIER_GRAND_CERF,
    ARCHER_MONTE_AVELORN,
    COUNT
};

struct ElvenCavalryRenderEntry {
    CavalryTypeElfe type = CavalryTypeElfe::ECLAIREUR_SYLVESTRE;
    CavalryUnitInfo info{};
    Texture2D texture{};
    bool hasTexture = false;
    Color fallbackColor = GREEN;
    float radius = 15.0f;
};

class CavalryRendererElfe {
public:
    CavalryRendererElfe();
    ~CavalryRendererElfe();

    CavalryRendererElfe(const CavalryRendererElfe&) = delete;
    CavalryRendererElfe& operator=(const CavalryRendererElfe&) = delete;

    void LoadTextures(const std::string& baseFolder);
    void UnloadTextures();

    void DrawElvenShotEffect(Vector2 origin, Vector2 target, float remainingTime, float duration) const;

    static CavalryUnitInfo BuildUnitInfo(CavalryTypeElfe type);
    static Color GetFallbackColor(CavalryTypeElfe type);
    static float GetUnitRadius(CavalryTypeElfe type);

    void DrawElvenUnit(
        CavalryTypeElfe type,
        Vector2 position,
        float currentHealth,
        bool isHovered,
        bool isSelected
    ) const;

    void DrawElvenHealthBar(
        Vector2 position,
        float currentHealth,
        int maxHealth,
        float radius
    ) const;

    [[nodiscard]] const ElvenCavalryRenderEntry& GetEntry(CavalryTypeElfe type) const;

private:
    std::array<ElvenCavalryRenderEntry, static_cast<size_t>(CavalryTypeElfe::COUNT)> entries_{};
    bool texturesLoaded_ = false;
};

#endif // CAVALRY_RENDERER_ELFE_H