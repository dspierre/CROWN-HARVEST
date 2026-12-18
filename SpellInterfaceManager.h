#pragma once

#include <string>
#include "raylib.h"
#include "SpellData.h"
#include "SpellRenderer.h"
#include "SpellSystem.h"

class SpellInterfaceManager {
public:
    SpellInterfaceManager();
    void SetAvailableMages(int count);
    int GetAvailableMages() const;
    void LoadAssets(const std::string& iconDirectory);
    void UnloadAssets();

    void ToggleShop();
    void OpenShop();
    void CloseShop();
    bool IsShopOpen() const;
    void Update(float dt, SpellSystem& spellSystem);
    void SelectSpell(SpellType type);
    void ClearSelectedSpell();
    SpellType GetSelectedSpell() const;
    SpellRenderer& GetRenderer();
    const SpellRenderer& GetRenderer() const;
    void SetStatusMessage(const std::string& msg, float duration = 2.0f);
    void TryExecuteSpell(
        SpellType type,
        Vector2 targetPos,
        SpellSystem& spellSystem,
        int& gold,
        int& stone,
        int& wood,
        int& food,
        int& outGoldGain
    );

    void HandleInput(
        Vector2 mousePos,
        SpellSystem& spellSystem,
        int& gold,
        int& stone,
        int& wood,
        int& food,
        int& outGoldGain
    );
    void DrawWorldEffects(Vector2 mousePos, const SpellSystem& spellSystem, bool targetingMode);
    void DrawUI(
        Vector2 mousePos,
        const SpellSystem& spellSystem,
        int gold,
        int stone,
        int wood,
        int food
    );

    void Draw(Vector2 mouse, const SpellSystem & spell_system, int gold, int stone, int wood, int food);

    void SetShopOpen(bool cond);

private:
    SpellRenderer renderer;
    bool shopOpen = false;
    SpellType selectedSpell = SpellType::COUNT;
    float scrollY = 0.0f;
    std::string statusMessage;
    float statusTimer = 0.0f;
};