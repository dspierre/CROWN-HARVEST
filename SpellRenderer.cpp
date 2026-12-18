//
// Created by pmboulnois on 19/11/2026.
//

#include "SpellRenderer.h"

#include <cmath>
#include <cstddef>

namespace {

const char* GetSpellIconFilename(SpellType type) {
    switch (type) {
        case SpellType::METEORES:             return "meteores.png";
        case SpellType::BLIZZARD:             return "blizzard.png";
        case SpellType::BOUCLIER_ARCANIQUE:   return "bouclier_arcanique.png";
        case SpellType::TRANSMUTATION_OR:     return "transmutation_or.png";
        case SpellType::SPECTRE:              return "spectre.png";
        case SpellType::CHAINE_ECLAIRS:       return "chaine_eclairs.png";
        case SpellType::VORTEX:               return "vortex.png";
        case SpellType::MUR_FEU:              return "mur_feu.png";
        case SpellType::HATE_ARCANIQUE:       return "hate_arcanique.png";
        case SpellType::MALEDICTION:          return "malediction.png";
        case SpellType::BRUME:                return "brume.png";
        case SpellType::PUITS_GRAVITE:        return "puits_gravite.png";
        case SpellType::INVERSION_TEMPORELLE: return "inversion_temporelle.png";
        case SpellType::SIPHON_VITAL:         return "siphon_vital.png";
        case SpellType::NOVA_CRYOGENIQUE:     return "nova_cryogenique.png";
        case SpellType::ESSAIM_SPECTRAL:      return "essaim_spectral.png";
        case SpellType::RUNE_RESONANCE:       return "rune_resonance.png";
        case SpellType::COUNT:
        default:                              return nullptr;
    }
}

const char* GetSpellShortTag(SpellType type) {
    switch (type) {
        case SpellType::METEORES:             return "MET";
        case SpellType::BLIZZARD:             return "BLZ";
        case SpellType::BOUCLIER_ARCANIQUE:   return "SHD";
        case SpellType::TRANSMUTATION_OR:     return "GLD";
        case SpellType::SPECTRE:              return "SPC";
        case SpellType::CHAINE_ECLAIRS:       return "LGT";
        case SpellType::VORTEX:               return "VTX";
        case SpellType::MUR_FEU:              return "FIR";
        case SpellType::HATE_ARCANIQUE:       return "HST";
        case SpellType::MALEDICTION:          return "CUR";
        case SpellType::BRUME:                return "MST";
        case SpellType::PUITS_GRAVITE:        return "GRV";
        case SpellType::INVERSION_TEMPORELLE: return "TMP";
        case SpellType::SIPHON_VITAL:         return "LIF";
        case SpellType::NOVA_CRYOGENIQUE:     return "NOV";
        case SpellType::ESSAIM_SPECTRAL:      return "SWM";
        case SpellType::RUNE_RESONANCE:       return "RUN";
        case SpellType::COUNT:
        default:                              return "SPL";
    }
}

} // namespace

SpellRenderer::SpellRenderer() {
    iconLoaded.fill(false);
}

SpellRenderer::~SpellRenderer() {
    UnloadIcons();
}

void SpellRenderer::LoadIconsFromDirectory(const std::string& directory) {
    UnloadIcons();

    std::string baseDir = directory;
    if (!baseDir.empty() && baseDir.back() != '/' && baseDir.back() != '\\') {
        baseDir.push_back('/');
    }

    for (int i = 0; i < SpellCount; ++i) {
        const auto type = static_cast<SpellType>(i);
        const char* filename = GetSpellIconFilename(type);
        if (filename == nullptr) continue;

        const std::string fullPath = baseDir + filename;
        if (FileExists(fullPath.c_str())) {
            Texture2D tex = LoadTexture(fullPath.c_str());
            if (tex.id != 0) {
                icons[static_cast<std::size_t>(i)] = tex;
                iconLoaded[static_cast<std::size_t>(i)] = true;
            }
        }
    }
}

void SpellRenderer::UnloadIcons() {
    for (int i = 0; i < SpellCount; ++i) {
        const std::size_t idx = static_cast<std::size_t>(i);
        if (iconLoaded[idx]) {
            UnloadTexture(icons[idx]);
            icons[idx] = Texture2D{};
            iconLoaded[idx] = false;
        }
    }
}

Color SpellRenderer::GetSpellColor(SpellType type) {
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

void SpellRenderer::DrawIcon(SpellType type, Rectangle bounds) const {
    const int index = static_cast<int>(type);
    const Color themeColor = GetSpellColor(type);

    DrawRectangleRec(bounds, Fade(themeColor, 0.25f));

    if (index >= 0 && index < SpellCount && iconLoaded[static_cast<std::size_t>(index)]) {
        const Texture2D& tex = icons[static_cast<std::size_t>(index)];
        const Rectangle src = { 0.0f, 0.0f, static_cast<float>(tex.width), static_cast<float>(tex.height) };
        const Rectangle dst = { bounds.x + 2.0f, bounds.y + 2.0f, bounds.width - 4.0f, bounds.height - 4.0f };
        DrawTexturePro(tex, src, dst, { 0.0f, 0.0f }, 0.0f, WHITE);
    } else {
        const char* tag = GetSpellShortTag(type);
        const int fontSize = 12;
        const int textWidth = MeasureText(tag, fontSize);
        const int textX = static_cast<int>(bounds.x + (bounds.width - static_cast<float>(textWidth)) * 0.5f);
        const int textY = static_cast<int>(bounds.y + (bounds.height - static_cast<float>(fontSize)) * 0.5f);
        DrawText(tag, textX, textY, fontSize, WHITE);
    }

    DrawRectangleLinesEx(bounds, 1.5f, themeColor);
}

void SpellRenderer::DrawAreaEffect(SpellType type, Vector2 center, float radius, float progress) const {
    if (radius <= 0.0f) return;

    const float clampedProgress = (progress < 0.0f) ? 0.0f : ((progress > 1.0f) ? 1.0f : progress);
    const float pulse = 0.85f + 0.15f * std::sin(clampedProgress * 6.2831853f);
    const float currentRadius = radius * pulse;
    const Color themeColor = GetSpellColor(type);

    DrawCircleV(center, currentRadius, Fade(themeColor, 0.20f));
    DrawCircleLinesV(center, currentRadius, Fade(themeColor, 0.85f));
}