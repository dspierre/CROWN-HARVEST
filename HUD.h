#pragma once

#include "raylib.h"
#include "Types.h"

class HUD {
public:
    HUD(int screenWidth, int screenHeight);

    void SetChaosMode(bool enabled);
    void SetChaosMaterials(int wood, int stone, int skulls, int favor, int summonThreshold);

    bool Update(Vector2 mouse);
    bool ConsumeStartWaveRequest();
    bool ConsumeChaosShopRequest();

    void Draw(Vector2 mouse, float time, int gold, int lives, int wave, bool gameActive, bool waveActive) const;
    void Draw(int gold, int lives, int selected_option) const;

    TowerType GetSelectedTowerType() const { return m_selectedType; }

private:
    static constexpr Rectangle kWaveButtonRect = { 320.0f, 26.0f, 170.0f, 36.0f };

    int m_width = 0;
    int m_height = 0;
    float m_scrollOffset = 0.0f;
    TowerType m_selectedType = TowerType::ARCHER;

    bool m_waveActive = false;
    bool m_startWaveRequested = false;
    bool m_chaosShopRequested = false;

    bool m_chaosMode = false;
    int m_chaosWood = 0;
    int m_chaosStone = 0;
    int m_chaosSkulls = 0;
    int m_chaosFavor = 0;
    int m_chaosSummonThreshold = 100;
};