//
// Created by pmboulnois on 21/11/2026.
//
//
// Created by pmboulnois on 21/11/2026.
//

#include "SpellVisuals.h"
#include "SpellData.h"

#include <algorithm>
#include <cmath>

namespace {

constexpr float kTwoPi = 6.28318530718f;

Color GetVisualColor(SpellType type) {
    switch (type) {
        case SpellType::METEORES:             return ORANGE;
        case SpellType::BLIZZARD:             return SKYBLUE;
        case SpellType::BOUCLIER_ARCANIQUE:   return BLUE;
        case SpellType::TRANSMUTATION_OR:     return GOLD;
        case SpellType::SPECTRE:              return VIOLET;
        case SpellType::CHAINE_ECLAIRS:       return YELLOW;
        case SpellType::VORTEX:               return PURPLE;
        case SpellType::MUR_FEU:              return RED;
        case SpellType::HATE_ARCANIQUE:       return LIME;
        case SpellType::MALEDICTION:          return MAROON;
        case SpellType::BRUME:                return LIGHTGRAY;
        case SpellType::PUITS_GRAVITE:        return DARKPURPLE;
        case SpellType::INVERSION_TEMPORELLE: return MAGENTA;
        case SpellType::SIPHON_VITAL:         return GREEN;
        case SpellType::NOVA_CRYOGENIQUE:     return Color{ 64, 224, 208, 255 };
        case SpellType::ESSAIM_SPECTRAL:      return DARKGRAY;
        case SpellType::RUNE_RESONANCE:       return PINK;
        case SpellType::COUNT:
        default:                              return GRAY;
    }
}

void DrawJaggedSegment(Vector2 start, Vector2 end, float time, float seed, float jitterAmp, Color mainCol, Color coreCol, float thick) {
    constexpr int segments = 6;
    Vector2 prev = start;

    const float dx = end.x - start.x;
    const float dy = end.y - start.y;
    const float len = std::sqrt(dx * dx + dy * dy);
    const float nx = (len > 0.001f) ? (-dy / len) : 0.0f;
    const float ny = (len > 0.001f) ? (dx / len) : 0.0f;

    for (int i = 1; i <= segments; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(segments);
        Vector2 next = {
            start.x + dx * t,
            start.y + dy * t
        };

        if (i < segments) {
            const float wave = std::sin(time * 28.0f + seed * 13.7f + static_cast<float>(i) * 2.9f);
            const float offset = wave * jitterAmp * std::sin(t * 3.14159265f);
            next.x += nx * offset;
            next.y += ny * offset;
        }

        DrawLineEx(prev, next, thick + 2.0f, Fade(mainCol, 0.45f));
        DrawLineEx(prev, next, thick, coreCol);
        prev = next;
    }
}

} // namespace

namespace SpellVisuals {

void DrawSpellIllustration(SpellType type, Vector2 center, float radius, float time, float intensity) {
    if (radius <= 0.0f) return;

    const float clampedIntensity = std::clamp(intensity, 0.1f, 2.0f);
    const Color col = GetVisualColor(type);
    const float pulse = 0.88f + 0.12f * std::sin(time * 4.5f);
    const float r = radius * pulse;

    DrawCircleV(center, r, Fade(col, 0.18f * std::min(1.0f, clampedIntensity)));
    DrawCircleLinesV(center, r, Fade(col, 0.85f));

    switch (type) {
        case SpellType::METEORES: {
            const float angle = time * 2.4f;
            const Vector2 meteorPos = {
                center.x + std::cos(angle) * (r * 0.45f),
                center.y + std::sin(angle) * (r * 0.45f)
            };
            DrawCircleV(meteorPos, r * 0.24f, ORANGE);
            DrawCircleV(meteorPos, r * 0.12f, YELLOW);
            break;
        }
        case SpellType::BLIZZARD:
        case SpellType::NOVA_CRYOGENIQUE: {
            const float innerR = r * (0.45f + 0.35f * (0.5f + 0.5f * std::sin(time * 5.0f)));
            DrawCircleLinesV(center, innerR, SKYBLUE);
            for (int i = 0; i < 6; ++i) {
                const float a = time * 1.4f + static_cast<float>(i) * (kTwoPi / 6.0f);
                const Vector2 p = { center.x + std::cos(a) * r * 0.7f, center.y + std::sin(a) * r * 0.7f };
                DrawCircleV(p, 3.0f, WHITE);
            }
            break;
        }
        case SpellType::BOUCLIER_ARCANIQUE: {
            DrawRing(center, r * 0.72f, r * 0.90f, 0.0f, 360.0f, 28, Fade(BLUE, 0.35f));
            break;
        }
        case SpellType::VORTEX:
        case SpellType::PUITS_GRAVITE: {
            for (int ring = 1; ring <= 3; ++ring) {
                const float frac = static_cast<float>(ring) / 3.0f;
                const float spin = time * (3.0f * static_cast<float>(ring));
                DrawRing(center, r * frac * 0.65f, r * frac * 0.78f, spin * 57.2958f, spin * 57.2958f + 220.0f, 20, Fade(col, 0.65f));
            }
            break;
        }
        case SpellType::MUR_FEU: {
            DrawFireWallVisual(
                Vector2{ center.x - r, center.y },
                Vector2{ center.x + r, center.y },
                std::max(10.0f, r * 0.28f),
                time
            );
            break;
        }
        case SpellType::CHAINE_ECLAIRS: {
            const Vector2 pts[3] = {
                Vector2{ center.x - r * 0.8f, center.y - r * 0.3f },
                Vector2{ center.x, center.y + r * 0.35f },
                Vector2{ center.x + r * 0.8f, center.y - r * 0.2f }
            };
            DrawChainLightningVisual(pts, 3, time);
            break;
        }
        default: {
            const float orbRadius = std::max(4.0f, r * 0.22f * clampedIntensity);
            DrawCircleV(center, orbRadius, Fade(col, 0.75f));
            break;
        }
    }
}

void DrawChainLightningVisual(const Vector2* points, int count, float time) {
    if (points == nullptr || count < 2) return;

    for (int i = 0; i < count - 1; ++i) {
        DrawJaggedSegment(
            points[i],
            points[i + 1],
            time,
            static_cast<float>(i + 1),
            12.0f,
            SKYBLUE,
            YELLOW,
            2.4f
        );
    }

    for (int i = 0; i < count; ++i) {
        DrawCircleV(points[i], 5.0f, Fade(YELLOW, 0.7f));
        DrawCircleV(points[i], 2.5f, WHITE);
    }
}

void DrawFireWallVisual(Vector2 start, Vector2 end, float thickness, float time) {
    const float safeThickness = std::max(4.0f, thickness);
    const float dx = end.x - start.x;
    const float dy = end.y - start.y;
    const float length = std::sqrt(dx * dx + dy * dy);
    if (length <= 0.001f) return;

    DrawLineEx(start, end, safeThickness, Fade(RED, 0.45f));
    DrawLineEx(start, end, safeThickness * 0.45f, Fade(ORANGE, 0.75f));

    const int flameCount = std::max(3, static_cast<int>(length / 18.0f));
    for (int i = 0; i <= flameCount; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(flameCount);
        const float flicker = 0.75f + 0.35f * std::sin(time * 12.0f + static_cast<float>(i) * 1.9f);
        const Vector2 pos = {
            start.x + dx * t,
            start.y + dy * t - std::abs(std::sin(time * 7.0f + static_cast<float>(i))) * 6.0f
        };
        const float flameR = safeThickness * 0.35f * flicker;
        DrawCircleV(pos, flameR, Fade(ORANGE, 0.75f));
        DrawCircleV(pos, flameR * 0.5f, Fade(YELLOW, 0.85f));
    }
}

} // namespace SpellVisuals