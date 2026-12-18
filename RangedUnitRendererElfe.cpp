//
// Created by pmboulnois on 08/12/2026.
//
#include "RangedUnitRendererElfe.h"
#include "RangedUnitSystem.h"
#include <algorithm>
#include <array>
#include <cmath>

namespace {
constexpr Color kElfEmerald   = { 46, 178, 108, 255 };
constexpr Color kElfLongbow   = { 34, 146, 118, 255 };
constexpr Color kElfSentinel  = { 72, 198, 224, 255 };
constexpr Color kElfGold      = { 226, 188, 78, 255 };
} // namespace

RangedUnitRendererElfe::~RangedUnitRendererElfe() {
    UnloadTextures();
}

void RangedUnitRendererElfe::LoadTextures(const std::string& baseFolder) {
    UnloadTextures();
    const std::array<std::string, static_cast<size_t>(ElfRangedUnitType::COUNT)> files = {
        "eclaireur_aethelgard.png",
        "archer_long_arc_sylvestre.png",
        "sentinelle_etoile_d_argent.png"
    };
    const std::string root = (!baseFolder.empty() && baseFolder.back() != '/' && baseFolder.back() != '\\')
        ? baseFolder + "/"
        : baseFolder;

    for (size_t i = 0; i < files.size(); ++i) {
        const std::string fullPath = root + files[i];
        textures_[i] = FileExists(fullPath.c_str()) ? LoadTexture(fullPath.c_str()) : Texture2D{};
    }
    texturesLoaded_ = true;
}

void RangedUnitRendererElfe::UnloadTextures() {
    for (auto& tex : textures_) {
        if (tex.id != 0) {
            UnloadTexture(tex);
            tex = Texture2D{};
        }
    }
    texturesLoaded_ = false;
}

ElfRangedUnitType RangedUnitRendererElfe::ResolveUnitType(const RangedUnitInstance& unit) {
    switch (unit.type) {
        case RangedUnitType::ARCHER:
            return ElfRangedUnitType::ECLAIREUR_AETHELGARD;
        case RangedUnitType::LONGBOWMAN:
            return ElfRangedUnitType::ARCHER_LONG_ARC_SYLVESTRE;
        case RangedUnitType::ARBALETRIER:
            return ElfRangedUnitType::SENTINELLE_ETOILE_D_ARGENT;
        default:
            return ElfRangedUnitType::ECLAIREUR_AETHELGARD;
    }
}

Color RangedUnitRendererElfe::GetFallbackColor(ElfRangedUnitType type) {
    switch (type) {
        case ElfRangedUnitType::ECLAIREUR_AETHELGARD:
            return kElfEmerald;
        case ElfRangedUnitType::ARCHER_LONG_ARC_SYLVESTRE:
            return kElfLongbow;
        case ElfRangedUnitType::SENTINELLE_ETOILE_D_ARGENT:
            return kElfSentinel;
        default:
            return kElfEmerald;
    }
}

float RangedUnitRendererElfe::GetUnitRadius(ElfRangedUnitType type) {
    switch (type) {
        case ElfRangedUnitType::ECLAIREUR_AETHELGARD:
            return 14.0f;
        case ElfRangedUnitType::ARCHER_LONG_ARC_SYLVESTRE:
            return 16.0f;
        case ElfRangedUnitType::SENTINELLE_ETOILE_D_ARGENT:
            return 18.0f;
        default:
            return 15.0f;
    }
}

void RangedUnitRendererElfe::DrawHealthBar(const RangedUnitInstance& unit) const {
    if (unit.maxHealth <= 0 || unit.health >= unit.maxHealth) {
        return;
    }
    const float ratio = std::clamp(
        static_cast<float>(unit.health) / static_cast<float>(unit.maxHealth),
        0.0f,
        1.0f
    );
    const float radius = GetUnitRadius(ResolveUnitType(unit));
    const float barW = radius * 2.2f;
    constexpr float barH = 5.0f;
    const float x = unit.position.x - barW * 0.5f;
    const float y = unit.position.y - radius - 11.0f;

    DrawRectangle(
        static_cast<int>(x),
        static_cast<int>(y),
        static_cast<int>(barW),
        static_cast<int>(barH),
        Color{ 20, 24, 22, 220 }
    );
    DrawRectangle(
        static_cast<int>(x),
        static_cast<int>(y),
        static_cast<int>(barW * ratio),
        static_cast<int>(barH),
        ratio > 0.35f ? kElfEmerald : Color{ 225, 85, 75, 255 }
    );
}

void RangedUnitRendererElfe::DrawUnit(const RangedUnitInstance& unit, bool isHovered, bool showRange) const {
    const ElfRangedUnitType elfType = ResolveUnitType(unit);
    const size_t idx = static_cast<size_t>(elfType);
    const float radius = GetUnitRadius(elfType);
    const Color col = GetFallbackColor(elfType);

    const auto& allUnits = ElfRangedUnitDatabase::GetAllUnits();
    if (showRange && isHovered && idx < allUnits.size()) {
        DrawCircleLines(
            static_cast<int>(unit.position.x),
            static_cast<int>(unit.position.y),
            allUnits[idx].stats.range,
            Color{ 112, 224, 176, 110 }
        );
    }

    if (unit.selected) {
        DrawCircleLines(
            static_cast<int>(unit.position.x),
            static_cast<int>(unit.position.y),
            radius + 5.0f,
            kElfGold
        );
    }

    if (texturesLoaded_ && idx < textures_.size() && textures_[idx].id != 0) {
        const Texture2D& tex = textures_[idx];
        const Rectangle src{ 0.0f, 0.0f, static_cast<float>(tex.width), static_cast<float>(tex.height) };
        const Rectangle dst{
            unit.position.x - radius * 1.35f,
            unit.position.y - radius * 1.35f,
            radius * 2.7f,
            radius * 2.7f
        };
        DrawTexturePro(tex, src, dst, Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);
    } else {
        DrawCircleV(unit.position, radius, col);
        DrawCircleLines(
            static_cast<int>(unit.position.x),
            static_cast<int>(unit.position.y),
            radius,
            isHovered ? kElfGold : RAYWHITE
        );
    }

    DrawHealthBar(unit);
}

void RangedUnitRendererElfe::DrawProjectile(const RangedProjectile& proj) const {
    if (!proj.active) {
        return;
    }
    DrawCircleV(proj.position, 3.5f, kElfGold);
    const Vector2 tail{
        proj.position.x - proj.velocity.x * 0.025f,
        proj.position.y - proj.velocity.y * 0.025f
    };
    DrawLineEx(tail, proj.position, 2.0f, Color{ 112, 224, 176, 220 });
}

void RangedUnitRendererElfe::Draw(const RangedUnitSystem& unitSystem, Vector2 mouse, bool showRangesOnHover) const {
    const auto& units = unitSystem.GetUnits();
    for (const auto& unit : units) {
        if (!unit.active) {
            continue;
        }
        const float r = GetUnitRadius(ResolveUnitType(unit)) + 6.0f;
        const bool hovered = CheckCollisionPointCircle(mouse, unit.position, r);
        DrawUnit(unit, hovered, showRangesOnHover);
    }

    for (const auto& proj : unitSystem.GetProjectiles()) {
        DrawProjectile(proj);
    }
}

void RangedUnitRendererElfe::DrawSelectedUnitTypeOverlay(const RangedUnitSystem& unitSystem, ElfRangedUnitType selectedType) const {
    if (unitSystem.GetActiveUnitCount() <= 0) {
        return;
    }
    const auto& units = ElfRangedUnitDatabase::GetAllUnits();
    const size_t idx = static_cast<size_t>(selectedType);
    if (idx >= units.size()) {
        return;
    }
    DrawText(
        TextFormat("Archetype elfique actif : %s", units[idx].name.c_str()),
        20,
        112,
        16,
        kElfGold
    );
}