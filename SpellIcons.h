//
// Created by pmboulnois on 21/11/2026.
//

#ifndef UNTITLED2_SPELLICONS_H
#define UNTITLED2_SPELLICONS_H

#endif //UNTITLED2_SPELLICONS_H
#pragma once
#include <unordered_map>
#include "raylib.h"
#include "spellData.h"
class SpellIcons {
public:
    SpellIcons() = default;
    ~SpellIcons();
    SpellIcons(const SpellIcons&) = delete;
    SpellIcons& operator=(const SpellIcons&) = delete;
    void LoadAll(const char* baseDir = "assets/spells");
    void UnloadAll();
    const Texture2D* GetTexture(SpellType type) const;
    void DrawSpellIcon(SpellType type, Rectangle dest, float time = 0.0f, float tintAlpha = 1.0f) const;
private:
    std::unordered_map<int, Texture2D> m_textures;
};