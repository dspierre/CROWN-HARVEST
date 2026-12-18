//
// Created by pmboulnois on 11/12/2026.
//
//
// Created by pmboulnois on 10/12/2026.
//

#include "CavalryRendererElfe.h"
#include <algorithm>
#include <cmath>
#include <filesystem>

namespace fs = std::filesystem;

CavalryRendererElfe::CavalryRendererElfe() {
    for (size_t i = 0; i < entries_.size(); ++i) {
        auto unitType = static_cast<CavalryTypeElfe>(i);
        entries_[i].type = unitType;
        entries_[i].info = BuildUnitInfo(unitType);
        entries_[i].fallbackColor = GetFallbackColor(unitType);
        entries_[i].radius = GetUnitRadius(unitType);
        entries_[i].hasTexture = false;
    }
}

CavalryRendererElfe::~CavalryRendererElfe() {
    UnloadTextures();
}

CavalryUnitInfo CavalryRendererElfe::BuildUnitInfo(CavalryTypeElfe type) {
    CavalryUnitInfo info{};
    info.faction = CavalryFaction::HOMMES_ELFES;
    info.type = CavalryUnitType::CAVALIER_LEGER;

    switch (type) {
        case CavalryTypeElfe::ECLAIREUR_SYLVESTRE:
            info.name = "Eclaireur sylvestre sur coursier";
            info.badge = "Elfe - Eclaireur";
            info.description = "Cavalerie legere elfique rapide pour la reconnaissance.";
            info.stats.maxHealth = 95;
            info.stats.damage = 16;
            info.stats.chargeBonus = 1.3f;
            info.stats.armorPenetration = 0.20f;
            info.stats.moveSpeed = 135.0f;
            info.stats.attackRange = 46.0f;
            info.stats.attackCooldown = 1.2f;
            break;

        case CavalryTypeElfe::CAVALIER_GRAND_CERF:
            info.name = "Chevalier de l'aube sur grand cerf";
            info.badge = "Elfe - Grand Cerf";
            info.description = "Cavalier elfique sur grand cerf, debloque par l'enclos des grands cerfs.";
            info.stats.maxHealth = 170;
            info.stats.damage = 32;
            info.stats.chargeBonus = 1.85f;
            info.stats.armorPenetration = 0.45f;
            info.stats.moveSpeed = 122.0f;
            info.stats.attackRange = 54.0f;
            info.stats.attackCooldown = 1.35f;
            break;

        case CavalryTypeElfe::ARCHER_MONTE_AVELORN:
            info.name = "Archer monte d'Avelorn";
            info.badge = "Elfe - Archer";
            info.description = "Archer elfique mobile a cheval.";
            info.stats.maxHealth = 105;
            info.stats.damage = 21;
            info.stats.chargeBonus = 1.15f;
            info.stats.armorPenetration = 0.35f;
            info.stats.moveSpeed = 126.0f;
            info.stats.attackRange = 220.0f;
            info.stats.attackCooldown = 1.05f;
            break;

        case CavalryTypeElfe::COUNT:
        default:
            break;
    }

    info.maxHealth = info.stats.maxHealth;
    info.damage = info.stats.damage;
    info.chargeBonus = info.stats.chargeBonus;
    info.armorPenetration = info.stats.armorPenetration;
    info.moveSpeed = info.stats.moveSpeed;
    info.attackRange = info.stats.attackRange;
    info.attackCooldown = info.stats.attackCooldown;

    return info;
}

Color CavalryRendererElfe::GetFallbackColor(CavalryTypeElfe type) {
    switch (type) {
        case CavalryTypeElfe::ECLAIREUR_SYLVESTRE:
            return Color{ 72, 199, 116, 255 };
        case CavalryTypeElfe::CAVALIER_GRAND_CERF:
            return Color{ 218, 165, 32, 255 };
        case CavalryTypeElfe::ARCHER_MONTE_AVELORN:
            return Color{ 64, 168, 184, 255 };
        case CavalryTypeElfe::COUNT:
        default:
            return GREEN;
    }
}

float CavalryRendererElfe::GetUnitRadius(CavalryTypeElfe type) {
    switch (type) {
        case CavalryTypeElfe::CAVALIER_GRAND_CERF:
            return 22.0f;
        case CavalryTypeElfe::ARCHER_MONTE_AVELORN:
            return 16.0f;
        case CavalryTypeElfe::ECLAIREUR_SYLVESTRE:
        case CavalryTypeElfe::COUNT:
        default:
            return 15.0f;
    }
}

void CavalryRendererElfe::LoadTextures(const std::string& baseFolder) {
    UnloadTextures();

    const std::array<std::string, static_cast<size_t>(CavalryTypeElfe::COUNT)> fileNames = {
        "elf_eclaireur_sylvestre.png",
        "elf_cavalier_grand_cerf.png",
        "elf_archer_monte_avelorn.png"
    };

    for (size_t i = 0; i < entries_.size(); ++i) {
        fs::path fullPath = fs::path(baseFolder) / fileNames[i];
        if (fs::exists(fullPath)) {
            Texture2D tex = ::LoadTexture(fullPath.string().c_str());
            if (tex.id != 0) {
                entries_[i].texture = tex;
                entries_[i].hasTexture = true;
            }
        }
    }

    texturesLoaded_ = true;
}

void CavalryRendererElfe::UnloadTextures() {
    for (auto& entry : entries_) {
        if (entry.hasTexture && entry.texture.id != 0) {
            ::UnloadTexture(entry.texture);
            entry.texture = Texture2D{};
            entry.hasTexture = false;
        }
    }
    texturesLoaded_ = false;
}

void CavalryRendererElfe::DrawElvenShotEffect(
    Vector2 origin,
    Vector2 target,
    float remainingTime,
    float duration
) const {
    if (remainingTime <= 0.0f || duration <= 0.0f) {
        return;
    }

    float alphaRatio = std::clamp(remainingTime / duration, 0.0f, 1.0f);
    auto alpha = static_cast<unsigned char>(alphaRatio * 235.0f);

    DrawLineEx(origin, target, 2.2f, Color{ 120, 235, 255, alpha });
    DrawCircleV(target, 4.0f * alphaRatio + 1.5f, Color{ 255, 225, 120, alpha });
}

void CavalryRendererElfe::DrawElvenUnit(
    CavalryTypeElfe type,
    Vector2 position,
    float currentHealth,
    bool isHovered,
    bool isSelected
) const {
    const ElvenCavalryRenderEntry& entry = GetEntry(type);

    DrawEllipse(
        static_cast<int>(position.x),
        static_cast<int>(position.y + entry.radius * 0.65f),
        entry.radius * 0.95f,
        entry.radius * 0.45f,
        Color{ 0, 0, 0, 100 }
    );

    if (isSelected) {
        DrawCircleLinesV(position, entry.radius + 5.5f, GOLD);
        if (type == CavalryTypeElfe::ARCHER_MONTE_AVELORN) {
            float range = entry.info.attackRange > 0.0f ? entry.info.attackRange : 220.0f;
            DrawCircleLinesV(position, range, Color{ 96, 215, 235, 95 });
        }
    }
    if (isHovered) {
        DrawCircleLinesV(position, entry.radius + 3.0f, RAYWHITE);
    }

    if (entry.hasTexture && entry.texture.id != 0) {
        auto texWidth = static_cast<float>(std::max(entry.texture.width, 1));
        auto texHeight = static_cast<float>(std::max(entry.texture.height, 1));
        float scale = (entry.radius * 2.0f) / texWidth;
        float dstW = texWidth * scale;
        float dstH = texHeight * scale;
        Vector2 origin = { dstW * 0.5f, dstH * 0.5f };
        Rectangle src = { 0.0f, 0.0f, texWidth, texHeight };
        Rectangle dst = { position.x, position.y, dstW, dstH };
        DrawTexturePro(entry.texture, src, dst, origin, 0.0f, WHITE);
    } else {
        DrawCircleV(position, entry.radius, entry.fallbackColor);
        DrawCircleLinesV(position, entry.radius, BLACK);

        if (type == CavalryTypeElfe::CAVALIER_GRAND_CERF) {
            DrawCircleLinesV(position, entry.radius * 0.62f, Color{ 255, 240, 160, 255 });
            DrawLineEx(
                { position.x - 6.0f, position.y - entry.radius * 0.4f },
                { position.x - 13.0f, position.y - entry.radius - 7.0f },
                2.5f,
                Color{ 245, 225, 140, 255 }
            );
            DrawLineEx(
                { position.x + 6.0f, position.y - entry.radius * 0.4f },
                { position.x + 13.0f, position.y - entry.radius - 7.0f },
                2.5f,
                Color{ 245, 225, 140, 255 }
            );
        } else if (type == CavalryTypeElfe::ARCHER_MONTE_AVELORN) {
            DrawTriangle(
                { position.x, position.y - entry.radius * 0.65f },
                { position.x - entry.radius * 0.55f, position.y + entry.radius * 0.45f },
                { position.x + entry.radius * 0.55f, position.y + entry.radius * 0.45f },
                Color{ 220, 250, 255, 255 }
            );
        } else {
            DrawPoly(position, 4, entry.radius * 0.45f, 45.0f, Color{ 225, 255, 230, 255 });
        }
    }

    DrawElvenHealthBar(position, currentHealth, entry.info.maxHealth, entry.radius);

    if (isSelected || isHovered) {
        const char* shortTag = (type == CavalryTypeElfe::CAVALIER_GRAND_CERF)
            ? "Grand Cerf"
            : (type == CavalryTypeElfe::ARCHER_MONTE_AVELORN ? "Archer Monte" : "Eclaireur");
        int w = MeasureText(shortTag, 12);
        DrawText(
            shortTag,
            static_cast<int>(position.x - w * 0.5f),
            static_cast<int>(position.y + entry.radius + 4.0f),
            12,
            RAYWHITE
        );
    }
}

void CavalryRendererElfe::DrawElvenHealthBar(
    Vector2 position,
    float currentHealth,
    int maxHealth,
    float radius
) const {
    if (maxHealth <= 0) {
        return;
    }

    float ratio = std::clamp(currentHealth / static_cast<float>(maxHealth), 0.0f, 1.0f);
    float barWidth = radius * 2.0f;
    float barHeight = 5.0f;
    float x = position.x - barWidth * 0.5f;
    float y = position.y - radius - 11.0f;

    DrawRectangleV({ x, y }, { barWidth, barHeight }, Color{ 30, 30, 30, 220 });
    DrawRectangleV({ x, y }, { barWidth * ratio, barHeight }, Color{ 80, 220, 120, 255 });
    DrawRectangleLines(
        static_cast<int>(x),
        static_cast<int>(y),
        static_cast<int>(barWidth),
        static_cast<int>(barHeight),
        BLACK
    );
}

const ElvenCavalryRenderEntry& CavalryRendererElfe::GetEntry(CavalryTypeElfe type) const {
    size_t idx = static_cast<size_t>(type);
    if (idx >= entries_.size()) {
        idx = 0;
    }
    return entries_[idx];
}