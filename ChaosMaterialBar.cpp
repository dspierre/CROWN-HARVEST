//
// Created by pmboulnois on 05/12/2026.
//
#include "ChaosMaterialBar.h"
#include <algorithm>
#include <cstdio>

bool ChaosMaterials::CanAfford(int costGold, int costWood, int costStone, int costSkulls, int costFavor) const {
    return costGold >= 0 && costWood >= 0 && costStone >= 0 && costSkulls >= 0 && costFavor >= 0
        && orRessource >= costGold
        && bois >= costWood
        && pierre >= costStone
        && cranes >= costSkulls
        && faveursDieuxSombres >= costFavor;
}

bool ChaosMaterials::Spend(int costGold, int costWood, int costStone, int costSkulls, int costFavor) {
    if (!CanAfford(costGold, costWood, costStone, costSkulls, costFavor)) {
        return false;
    }
    orRessource -= costGold;
    bois -= costWood;
    pierre -= costStone;
    cranes -= costSkulls;
    faveursDieuxSombres -= costFavor;
    return true;
}

void ChaosMaterials::AddResources(int addGold, int addWood, int addStone, int addSkulls, int addFavor) {
    if (addGold > 0) orRessource += addGold;
    if (addWood > 0) bois += addWood;
    if (addStone > 0) pierre += addStone;
    if (addSkulls > 0) cranes += addSkulls;
    if (addFavor > 0) faveursDieuxSombres += addFavor;
}

bool ChaosMaterials::CanSummonDemon() const {
    return seuilInvocationDemon > 0 && faveursDieuxSombres >= seuilInvocationDemon;
}

bool ChaosMaterials::ConsumeDemonSummon() {
    if (!CanSummonDemon()) {
        return false;
    }
    faveursDieuxSombres -= seuilInvocationDemon;
    if (faveursDieuxSombres < 0) {
        faveursDieuxSombres = 0;
    }
    return true;
}

ChaosMaterialBar::ChaosMaterialBar() {
    SetBounds(Rectangle{ 12.0f, 10.0f, 1240.0f, 44.0f });
}

void ChaosMaterialBar::SetBounds(Rectangle bounds) {
    m_bounds = bounds;
    const float maxAllowedBtnWidth = std::max(60.0f, m_bounds.width - 24.0f);
    const float btnWidth = std::min(175.0f, maxAllowedBtnWidth);
    const float btnHeight = std::max(24.0f, m_bounds.height - 12.0f);
    m_summonButtonBounds = Rectangle{
        m_bounds.x + m_bounds.width - btnWidth - 8.0f,
        m_bounds.y + (m_bounds.height - btnHeight) * 0.5f,
        btnWidth,
        btnHeight
    };
}

Rectangle ChaosMaterialBar::GetBounds() const {
    return m_bounds;
}

void ChaosMaterialBar::Update(const ChaosMaterials& materials, Vector2 mousePos, bool mousePressed) {
    m_summonClickedThisFrame = false;
    m_hoveredSummon = CheckCollisionPointRec(mousePos, m_summonButtonBounds);
    if (m_hoveredSummon && mousePressed && materials.CanSummonDemon()) {
        m_summonClickedThisFrame = true;
    }
}

void ChaosMaterialBar::Draw(const ChaosMaterials& materials, int lives) const {
    DrawRectangleRec(m_bounds, Color{ 16, 20, 32, 240 });
    DrawRectangleLinesEx(m_bounds, 2.0f, Color{ 195, 155, 65, 255 });
    const int fontSize = 18;
    const float textY = m_bounds.y + (m_bounds.height - static_cast<float>(fontSize)) * 0.5f;
    float cursorX = m_bounds.x + 14.0f;
    const float spacing = 18.0f;
    auto drawEntry = [&](const char* label, int value, Color valueColor) {
        char buf[64]{};
        std::snprintf(buf, sizeof(buf), "%s: %d", label, value);
        DrawText(buf, static_cast<int>(cursorX), static_cast<int>(textY), fontSize, valueColor);
        cursorX += static_cast<float>(MeasureText(buf, fontSize)) + spacing;
    };
    auto drawSeparator = [&]() {
        DrawText("|",
                 static_cast<int>(cursorX - spacing * 0.5f),
                 static_cast<int>(textY),
                 fontSize,
                 Color{ 120, 125, 140, 200 });
    };
    drawEntry("Or", materials.orRessource, GOLD);
    drawSeparator();
    drawEntry("Bois", materials.bois, Color{ 185, 130, 75, 255 });
    drawSeparator();
    drawEntry("Pierre", materials.pierre, LIGHTGRAY);
    drawSeparator();
    drawEntry("Crane", materials.cranes, Color{ 225, 220, 210, 255 });
    drawSeparator();
    const bool ready = materials.CanSummonDemon();
    char favorBuf[64]{};
    std::snprintf(favorBuf,
                  sizeof(favorBuf),
                  "Faveur: %d/%d",
                  materials.faveursDieuxSombres,
                  materials.seuilInvocationDemon);
    const Color favorColor = ready ? Color{ 255, 85, 85, 255 } : Color{ 210, 115, 175, 255 };
    DrawText(favorBuf, static_cast<int>(cursorX), static_cast<int>(textY), fontSize, favorColor);
    cursorX += static_cast<float>(MeasureText(favorBuf, fontSize)) + spacing;

    if (lives >= 0) {
        drawSeparator();
        drawEntry("Vies", lives, Color{ 255, 115, 115, 255 });
    }

    const Color btnBg = ready
        ? (m_hoveredSummon ? Color{ 185, 35, 35, 255 } : Color{ 135, 22, 22, 255 })
        : Color{ 45, 48, 58, 220 };
    const Color btnBorder = ready ? Color{ 255, 120, 120, 255 } : Color{ 95, 100, 115, 200 };
    const Color btnTextCol = ready ? WHITE : GRAY;
    DrawRectangleRec(m_summonButtonBounds, btnBg);
    DrawRectangleLinesEx(m_summonButtonBounds, 1.5f, btnBorder);
    const char* btnLabel = ready ? "Invoquer Demon !" : "Demon verrouille";
    const int btnFontSize = 15;
    const int textW = MeasureText(btnLabel, btnFontSize);
    const int btnTextX = static_cast<int>(m_summonButtonBounds.x + (m_summonButtonBounds.width - static_cast<float>(textW)) * 0.5f);
    const int btnTextY = static_cast<int>(m_summonButtonBounds.y + (m_summonButtonBounds.height - static_cast<float>(btnFontSize)) * 0.5f);
    DrawText(btnLabel, btnTextX, btnTextY, btnFontSize, btnTextCol);
}

bool ChaosMaterialBar::WasSummonButtonClicked() const {
    return m_summonClickedThisFrame;
}