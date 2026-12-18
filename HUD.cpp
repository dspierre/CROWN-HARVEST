#include "HUD.h"
#include "raymath.h"
#include <algorithm>

HUD::HUD(int screenWidth, int screenHeight)
    : m_width(screenWidth), m_height(screenHeight) {}

void HUD::SetChaosMode(bool enabled) {
    m_chaosMode = enabled;
}

void HUD::SetChaosMaterials(int wood, int stone, int skulls, int favor, int summonThreshold) {
    m_chaosWood = std::max(0, wood);
    m_chaosStone = std::max(0, stone);
    m_chaosSkulls = std::max(0, skulls);
    m_chaosFavor = std::max(0, favor);
    m_chaosSummonThreshold = std::max(1, summonThreshold);
}

bool HUD::ConsumeStartWaveRequest() {
    if (!m_startWaveRequested) {
        return false;
    }
    m_startWaveRequested = false;
    return true;
}

bool HUD::ConsumeChaosShopRequest() {
    if (!m_chaosShopRequested) {
        return false;
    }
    m_chaosShopRequested = false;
    return true;
}

bool HUD::Update(Vector2 mouse) {
    if (IsKeyPressed(KEY_ONE))   m_selectedType = TowerType::ARCHER;
    if (IsKeyPressed(KEY_TWO))   m_selectedType = TowerType::CRYO;
    if (IsKeyPressed(KEY_THREE)) m_selectedType = TowerType::MINES;
    if (IsKeyPressed(KEY_FOUR))  m_selectedType = TowerType::ARCANE;
    if (IsKeyPressed(KEY_FIVE))  m_selectedType = TowerType::BALISTA;
    if (IsKeyPressed(KEY_SIX))   m_selectedType = TowerType::MORTAR;
    if (IsKeyPressed(KEY_SEVEN)) m_selectedType = TowerType::TESLA;
    if (IsKeyPressed(KEY_EIGHT)) m_selectedType = TowerType::PLASMA;

    float wheel = GetMouseWheelMove();
    if (wheel != 0.0f) {
        m_scrollOffset -= wheel * 40.0f;
        if (m_scrollOffset < 0.0f) m_scrollOffset = 0.0f;
        if (m_scrollOffset > 380.0f) m_scrollOffset = 380.0f;
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        Rectangle chaosBtnRect = { static_cast<float>(m_width) - 196.0f, 20.0f, 172.0f, 44.0f };
        if (CheckCollisionPointRec(mouse, chaosBtnRect)) {
            m_chaosShopRequested = true;
            return true;
        }

        if (!m_waveActive && CheckCollisionPointRec(mouse, kWaveButtonRect)) {
            m_startWaveRequested = true;
            return true;
        }

        TowerType types[8] = {
            TowerType::ARCHER, TowerType::CRYO, TowerType::MINES, TowerType::ARCANE,
            TowerType::BALISTA, TowerType::MORTAR, TowerType::TESLA, TowerType::PLASMA
        };
        for (int i = 0; i < 8; i++) {
            float bx = 35.0f + static_cast<float>(i) * 150.0f - m_scrollOffset;
            float by = static_cast<float>(m_height) - 96.0f;
            Rectangle cardRect = { bx, by, 140.0f, 80.0f };
            if (CheckCollisionPointRec(mouse, cardRect)) {
                m_selectedType = types[i];
                return true;
            }
        }
    }
    return false;
}

void HUD::Draw(Vector2 mouse, float time, int gold, int lives, int wave, bool gameActive, bool waveActive) const {
    (void)time;
    (void)gameActive;
    const_cast<HUD*>(this)->m_waveActive = waveActive;

    const int safeGold = std::max(0, gold);
    const int safeLives = std::max(0, lives);
    const int safeWave = std::max(1, wave);

    // --- TOP BAR : RESSOURCES & STATS ---
    const float barWidth = m_chaosMode ? 245.0f : 515.0f;
    Rectangle topBar = { 24.0f, 20.0f, barWidth, 48.0f };
    DrawRectangleRounded(topBar, 0.4f, 8, Fade(Color{ 15, 18, 24, 235 }, 0.95f));
    DrawRectangleRoundedLinesEx(
        topBar, 0.4f, 8, 1.0f,
        m_chaosMode ? Fade(GOLD, 0.75f) : Fade(Color{ 255, 255, 255, 35 }, 0.6f)
    );

    // Or
    DrawCircle(52, 44, 11, Color{ 245, 185, 45, 255 });
    DrawCircleLines(52, 44, 11, Color{ 170, 115, 15, 255 });
    DrawText(TextFormat("%d", safeGold), 72, 34, 18, Color{ 255, 245, 210, 255 });

    if (m_chaosMode) {
        // Vague (bien espacée après l'or, sans chevauchement)
        DrawText(TextFormat("VAGUE %d", safeWave), 152, 35, 16, Color{ 130, 210, 255, 255 });
    } else {
        // Vies
        DrawCircle(146, 44, 11, Color{ 225, 60, 70, 255 });
        DrawCircleLines(146, 44, 11, Color{ 140, 25, 35, 255 });
        DrawText(TextFormat("%d", safeLives), 166, 34, 18, Color{ 255, 225, 225, 255 });

        // Vague
        DrawText(TextFormat("VAGUE %d", safeWave), 215, 35, 16, Color{ 130, 210, 255, 255 });

        // Bouton Vague
        bool btnHover = !waveActive && CheckCollisionPointRec(mouse, kWaveButtonRect);
        Color btnCol = waveActive
            ? Color{ 90, 40, 40, 255 }
            : (btnHover ? Color{ 50, 175, 105, 255 } : Color{ 38, 135, 82, 255 });
        DrawRectangleRounded(kWaveButtonRect, 0.35f, 6, btnCol);
        DrawRectangleRoundedLinesEx(kWaveButtonRect, 0.35f, 6, 1.0f, Fade(WHITE, 0.25f));
        const char* waveTxt = waveActive ? "En cours..." : "Commencer";
        int txtW = MeasureText(waveTxt, 13);
        DrawText(waveTxt,
                 static_cast<int>(kWaveButtonRect.x + (kWaveButtonRect.width - static_cast<float>(txtW)) / 2.0f),
                 static_cast<int>(kWaveButtonRect.y + 11.0f),
                 13,
                 WHITE);
    }

    // Bouton Batiments Chaos (haut droite)
    Rectangle chaosBtnRect = { static_cast<float>(m_width) - 196.0f, 20.0f, 172.0f, 44.0f };
    bool chaosHover = CheckCollisionPointRec(mouse, chaosBtnRect);
    DrawRectangleRounded(chaosBtnRect, 0.3f, 6, chaosHover ? Color{ 175, 45, 45, 255 } : Color{ 115, 28, 28, 245 });
    DrawRectangleRoundedLinesEx(chaosBtnRect, 0.3f, 6, 1.5f, GOLD);
    DrawText("Batiments Chaos", static_cast<int>(chaosBtnRect.x) + 16, static_cast<int>(chaosBtnRect.y) + 13, 15, WHITE);

    // --- BOTTOM BAR : DECK DES TOURS ---
    DrawRectangle(16, m_height - 110, m_width - 32, 100, Fade(Color{ 12, 15, 22, 245 }, 0.96f));
    DrawRectangleLines(16, m_height - 110, m_width - 32, 100, Fade(Color{ 255, 255, 255, 20 }, 0.3f));

    const char* titles[8] = { "Archer", "Cryo", "Mines", "Arcane", "Balista", "Mortier", "Tesla", "Plasma" };
    int costs[8]          = { 75, 95, 100, 110, 130, 140, 160, 180 };
    TowerType types[8]    = {
        TowerType::ARCHER, TowerType::CRYO, TowerType::MINES, TowerType::ARCANE,
        TowerType::BALISTA, TowerType::MORTAR, TowerType::TESLA, TowerType::PLASMA
    };

    for (int i = 0; i < 8; i++) {
        float bx = 32.0f + static_cast<float>(i) * 150.0f - m_scrollOffset;
        float by = static_cast<float>(m_height) - 98.0f;
        bool active = (m_selectedType == types[i]);
        bool hover = CheckCollisionPointRec(mouse, { bx, by, 138, 82 });
        Color bg = active ? Color{ 28, 65, 48, 250 } : (hover ? Color{ 28, 36, 48, 240 } : Color{ 18, 23, 32, 230 });
        Color border = active ? Color{ 85, 230, 140, 255 } : (hover ? Color{ 110, 135, 170, 255 } : Color{ 40, 50, 65, 255 });

        DrawRectangleRounded({ bx, by, 138, 82 }, 0.15f, 6, bg);
        DrawRectangleRoundedLinesEx({ bx, by, 138, 82 }, 0.15f, 6, active ? 2.0f : 1.0f, border);

        Vector2 iconPos = { bx + 24.0f, by + 42.0f };
        DrawCircleV(iconPos, 14.0f, Fade(BLACK, 0.3f));
        if (types[i] == TowerType::ARCHER) DrawPoly(iconPos, 3, 10.0f, 0.0f, LIME);
        else if (types[i] == TowerType::CRYO) DrawPoly(iconPos, 5, 10.0f, 0.0f, SKYBLUE);
        else if (types[i] == TowerType::MINES) DrawRectangleRounded(Rectangle{ iconPos.x - 8.0f, iconPos.y - 8.0f, 16.0f, 16.0f }, 0.3f, 4, ORANGE);
        else if (types[i] == TowerType::ARCANE) DrawCircleV(iconPos, 9.0f, PURPLE);
        else if (types[i] == TowerType::BALISTA) DrawRectangle(static_cast<int>(iconPos.x) - 10, static_cast<int>(iconPos.y) - 4, 20, 8, BROWN);
        else if (types[i] == TowerType::MORTAR) DrawCircleV(iconPos, 10.0f, DARKGRAY);
        else if (types[i] == TowerType::TESLA) DrawCircleV(iconPos, 9.0f, YELLOW);
        else if (types[i] == TowerType::PLASMA) DrawCircleV(iconPos, 10.0f, MAGENTA);

        DrawText(titles[i], static_cast<int>(bx) + 48, static_cast<int>(by) + 12, 14, active ? Color{ 230, 255, 230, 255 } : RAYWHITE);
        DrawText(TextFormat("%d Or", costs[i]), static_cast<int>(bx) + 48, static_cast<int>(by) + 34, 12, active ? Color{ 255, 215, 90, 255 } : LIGHTGRAY);
        DrawText(TextFormat("[%d]", i + 1), static_cast<int>(bx) + 110, static_cast<int>(by) + 60, 9, Fade(WHITE, 0.35f));
    }
}

void HUD::Draw(int gold, int lives, int selected_option) const {
    (void)selected_option;
    DrawRectangle(10, 10, 240, 70, Fade(BLACK, 0.7f));
    DrawRectangleLines(10, 10, 240, 70, DARKGRAY);
    DrawText(TextFormat("Or : %d", std::max(0, gold)), 25, 20, 20, GOLD);
    DrawText(TextFormat("Vies : %d", std::max(0, lives)), 25, 45, 20, RED);
}