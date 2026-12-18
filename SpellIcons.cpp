//
// Created by pmboulnois on 21/11/2026.
//
#include "SpellIcons.h"
#include "SpellVisuals.h"
// ... reste de ton SpellIcons.cpp ...
#include <algorithm>
#include <string>
namespace {
const char* GetSpellAssetFileName(SpellType type) {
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
        default:                              return nullptr;
    }
}
constexpr SpellType ALL_SPELL_TYPES[] = {
    SpellType::METEORES,
    SpellType::BLIZZARD,
    SpellType::BOUCLIER_ARCANIQUE,
    SpellType::TRANSMUTATION_OR,
    SpellType::SPECTRE,
    SpellType::CHAINE_ECLAIRS,
    SpellType::VORTEX,
    SpellType::MUR_FEU,
    SpellType::HATE_ARCANIQUE,
    SpellType::MALEDICTION,
    SpellType::BRUME,
    SpellType::PUITS_GRAVITE,
    SpellType::INVERSION_TEMPORELLE,
    SpellType::SIPHON_VITAL,
    SpellType::NOVA_CRYOGENIQUE,
    SpellType::ESSAIM_SPECTRAL,
    SpellType::RUNE_RESONANCE
};
} // namespace
SpellIcons::~SpellIcons() {
    UnloadAll();
}
void SpellIcons::LoadAll(const char* baseDir) {
    UnloadAll();
    if (!IsWindowReady()) {
        return;
    }
    std::string dir(baseDir ? baseDir : "assets/spells");
    if (!dir.empty() && dir.back() != '/' && dir.back() != '\\') {
        dir += '/';
    }
    for (SpellType type : ALL_SPELL_TYPES) {
        const char* fileName = GetSpellAssetFileName(type);
        if (!fileName) {
            continue;
        }
        std::string fullPath = dir + fileName;
        if (FileExists(fullPath.c_str())) {
            Texture2D tex = LoadTexture(fullPath.c_str());
            if (tex.id != 0) {
                SetTextureFilter(tex, TEXTURE_FILTER_BILINEAR);
                m_textures[static_cast<int>(type)] = tex;
            }
        }
    }
}
void SpellIcons::UnloadAll() {
    for (auto& pair : m_textures) {
        if (pair.second.id != 0) {
            UnloadTexture(pair.second);
        }
    }
    m_textures.clear();
}
const Texture2D* SpellIcons::GetTexture(SpellType type) const {
    auto it = m_textures.find(static_cast<int>(type));
    if (it == m_textures.end() || it->second.id == 0) {
        return nullptr;
    }
    return &it->second;
}
void SpellIcons::DrawSpellIcon(SpellType type, Rectangle dest, float time, float tintAlpha) const {
    const float alpha = std::clamp(tintAlpha, 0.0f, 1.0f);
    const Texture2D* tex = GetTexture(type);
    if (tex != nullptr) {
        Rectangle src = {
            0.0f,
            0.0f,
            static_cast<float>(tex->width),
            static_cast<float>(tex->height)
        };
        DrawTexturePro(*tex, src, dest, { 0.0f, 0.0f }, 0.0f, Fade(WHITE, alpha));
        return;
    }
    Vector2 center = {
        dest.x + dest.width * 0.5f,
        dest.y + dest.height * 0.5f
    };
    float radius = std::min(dest.width, dest.height) * 0.42f;
    SpellVisuals::DrawSpellIllustration(type, center, radius, time, alpha);
}