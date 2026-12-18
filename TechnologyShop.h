#pragma once

#include <string>
#include <unordered_set>
#include "raylib.h"
#include "TechnologyData.h"

class TechnologyTree;

class TechnologyShop {
public:
    TechnologyShop(int screenWidth, int screenHeight, const TechnologyTree* tree = nullptr);

    void SetTechnologyTree(const TechnologyTree* tree) { m_tree = tree; }
    void Toggle();
    void SetOpen(bool open) { m_isOpen = open; }
    bool IsOpen() const { return m_isOpen; }

    void Resize(int screenWidth, int screenHeight);
    void MarkUnlocked(TechnologyType type);
    void SyncFromTree();
    bool IsUnlocked(TechnologyType type) const;

    // Gère les clics et retourne la technologie achetée (ou TechnologyType::COUNT si rien)
    TechnologyType HandleInput(Vector2 mouse, int& gold, int& wood, int& stone, int& food);
    void Draw(Vector2 mouse) const;

private:
    bool CanResearch(TechnologyType type, int gold, int wood, int stone, int food, std::string* outReason = nullptr) const;

    bool m_isOpen;
    int m_screenWidth;
    int m_screenHeight;
    const TechnologyTree* m_tree;
    TechnologyClass m_activeClass;
    mutable float m_scrollY;
    std::unordered_set<TechnologyType> m_unlockedTechs;
};