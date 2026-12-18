#include "SpellShop.h"
#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>
namespace {
Rectangle GetPanelRect() {
    const float screenWidth = static_cast<float>(GetScreenWidth());
    const float screenHeight = static_cast<float>(GetScreenHeight());
    return {
        100.0f,
        60.0f,
        std::max(320.0f, screenWidth - 200.0f),
        std::max(240.0f, screenHeight - 120.0f)
    };
}
Rectangle GetCloseButtonRect(const Rectangle& panelRect) {
    return {
        panelRect.x + panelRect.width - 45.0f,
        panelRect.y + 15.0f,
        30.0f,
        30.0f
    };
}
struct CardLayout {
    float startX = 0.0f;
    float startY = 0.0f;
    float cardWidth = 210.0f;
    float cardHeight = 280.0f;
    float spacingX = 20.0f;
    float spacingY = 20.0f;
    int maxColumns = 4;
};
CardLayout ComputeCardLayout(const Rectangle& panelRect, float scrollY) {
    CardLayout layout;
    layout.startX = panelRect.x + 30.0f;
    layout.startY = panelRect.y + 70.0f - scrollY;
    const float usableWidth = std::max(layout.cardWidth, panelRect.width - 60.0f);
    layout.maxColumns = std::max(1, static_cast<int>((usableWidth + layout.spacingX) / (layout.cardWidth + layout.spacingX)));
    return layout;
}

Rectangle GetCardRect(const CardLayout& layout, std::size_t index) {
    const int col = static_cast<int>(index) % layout.maxColumns;
    const int row = static_cast<int>(index) / layout.maxColumns;
    return {
        layout.startX + static_cast<float>(col) * (layout.cardWidth + layout.spacingX),
        layout.startY + static_cast<float>(row) * (layout.cardHeight + layout.spacingY),
        layout.cardWidth,
        layout.cardHeight
    };
}

Rectangle GetActionButtonRect(const Rectangle& cardRect) {
    return {
        cardRect.x + 12.0f,
        cardRect.y + cardRect.height - 40.0f,
        cardRect.width - 24.0f,
        28.0f
    };
}

std::vector<std::string> WrapTextToWidth(const std::string& text, int fontSize, float maxWidth) {
    std::vector<std::string> lines;
    std::string currentLine;
    std::string word;

    auto flushWord = [&]() {
        if (word.empty()) return;
        const std::string candidate = currentLine.empty() ? word : (currentLine + " " + word);
        if (static_cast<float>(MeasureText(candidate.c_str(), fontSize)) <= maxWidth || currentLine.empty()) {
            currentLine = candidate;
        } else {
            lines.push_back(currentLine);
            currentLine = word;
        }
        word.clear();
    };

    for (char ch : text) {
        if (ch == ' ') {
            flushWord();
        } else {
            word.push_back(ch);
        }
    }
    flushWord();

    if (!currentLine.empty()) {
        lines.push_back(currentLine);
    }
    return lines;
}

} // namespace

SpellShop::SpellShop() : isOpen(false) {}

void SpellShop::Toggle() {
    isOpen = !isOpen;
}

void SpellShop::Open() {
    isOpen = true;
}

void SpellShop::Close() {
    isOpen = false;
}

bool SpellShop::IsOpen() const {
    return isOpen;
}

void SpellShop::HandleInput(Vector2 mousePos) {
    if (!isOpen) return;

    const Rectangle panelRect = GetPanelRect();
    const Rectangle closeBtn = GetCloseButtonRect(panelRect);

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mousePos, closeBtn)) {
        Close();
        return;
    }

    static float scrollY = 0.0f;
    const auto& allSpells = SpellDatabase::GetAllSpells();
    const CardLayout layout = ComputeCardLayout(panelRect, 0.0f);
    const int totalRows = (static_cast<int>(allSpells.size()) + layout.maxColumns - 1) / layout.maxColumns;
    const float contentHeight = static_cast<float>(totalRows) * (layout.cardHeight + layout.spacingY);
    const float visibleHeight = std::max(0.0f, panelRect.height - 80.0f);
    const float maxScroll = std::max(0.0f, contentHeight - visibleHeight);

    if (CheckCollisionPointRec(mousePos, panelRect)) {
        scrollY -= GetMouseWheelMove() * 45.0f;
        scrollY = std::clamp(scrollY, 0.0f, maxScroll);
    }

    const CardLayout scrolledLayout = ComputeCardLayout(panelRect, scrollY);
    for (std::size_t i = 0; i < allSpells.size(); ++i) {
        const Rectangle cardRect = GetCardRect(scrolledLayout, i);
        const Rectangle actionBtn = GetActionButtonRect(cardRect);

        if (CheckCollisionPointRec(mousePos, panelRect) &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointRec(mousePos, actionBtn)) {
            // TODO: Vérifier les ressources / cooldown puis lancer allSpells[i].type
        }
    }
}

void SpellShop::Draw(Vector2 mousePos) {
    if (!isOpen) return;

    static float scrollY = 0.0f;
    const Rectangle panelRect = GetPanelRect();
    const auto& allSpells = SpellDatabase::GetAllSpells();
    const CardLayout baseLayout = ComputeCardLayout(panelRect, 0.0f);
    const int totalRows = (static_cast<int>(allSpells.size()) + baseLayout.maxColumns - 1) / baseLayout.maxColumns;
    const float contentHeight = static_cast<float>(totalRows) * (baseLayout.cardHeight + baseLayout.spacingY);
    const float visibleHeight = std::max(0.0f, panelRect.height - 80.0f);
    scrollY = std::clamp(scrollY, 0.0f, std::max(0.0f, contentHeight - visibleHeight));

    const CardLayout layout = ComputeCardLayout(panelRect, scrollY);

    DrawRectangleRec(panelRect, Fade(DARKGRAY, 0.92f));
    DrawRectangleLinesEx(panelRect, 2.0f, GOLD);

    DrawText("Grimoire & Sortilèges", static_cast<int>(panelRect.x) + 25, static_cast<int>(panelRect.y) + 20, 24, GOLD);

    const Rectangle closeBtn = GetCloseButtonRect(panelRect);
    const bool hoverClose = CheckCollisionPointRec(mousePos, closeBtn);
    DrawRectangleRec(closeBtn, hoverClose ? RED : MAROON);
    DrawRectangleLinesEx(closeBtn, 1.0f, GOLD);
    DrawText("X", static_cast<int>(closeBtn.x) + 10, static_cast<int>(closeBtn.y) + 6, 18, WHITE);

    const Rectangle gridClipRect = {
        panelRect.x + 10.0f,
        panelRect.y + 62.0f,
        panelRect.width - 20.0f,
        panelRect.height - 72.0f
    };
    BeginScissorMode(
        static_cast<int>(gridClipRect.x),
        static_cast<int>(gridClipRect.y),
        static_cast<int>(gridClipRect.width),
        static_cast<int>(gridClipRect.height)
    );
    for (std::size_t i = 0; i < allSpells.size(); ++i) {
        const Rectangle cardRect = GetCardRect(layout, i);
        if (cardRect.y + cardRect.height < gridClipRect.y || cardRect.y > gridClipRect.y + gridClipRect.height) {
            continue;
        }
        const SpellInfo& spell = allSpells[i];
        DrawRectangleRec(cardRect, Fade(BLACK, 0.45f));
        DrawRectangleLinesEx(cardRect, 1.0f, GRAY);
        const Rectangle iconRect = { cardRect.x + 12.0f, cardRect.y + 12.0f, 44.0f, 44.0f };
        DrawRectangleRec(iconRect, DARKBLUE);
        DrawRectangleLinesEx(iconRect, 1.0f, GOLD);
        DrawText(spell.name.c_str(), static_cast<int>(iconRect.x) + 54, static_cast<int>(iconRect.y) + 2, 13, GOLD);
        DrawText(TextFormat("CD: %.0fs", spell.cooldown), static_cast<int>(iconRect.x) + 54, static_cast<int>(iconRect.y) + 22, 11, SKYBLUE);
        const std::vector<std::string> lines = WrapTextToWidth(spell.description, 10, cardRect.width - 24.0f);
        int textY = static_cast<int>(iconRect.y) + 54;
        for (const std::string& line : lines) {
            DrawText(line.c_str(), static_cast<int>(cardRect.x) + 12, textY, 10, LIGHTGRAY);
            textY += 13;
        }
        std::string costText;
        auto appendCost = [&costText](int amount, const char* label) {
            if (amount <= 0) return;
            if (!costText.empty()) costText += " | ";
            costText += std::to_string(amount) + " " + label;
        };
        appendCost(spell.cost.gold, "Or");
        appendCost(spell.cost.stone, "Pierre");
        appendCost(spell.cost.wood, "Bois");
        appendCost(spell.cost.food, "Nourriture");
        const int costY = static_cast<int>(cardRect.y + cardRect.height - 64.0f);
        DrawText(costText.c_str(), static_cast<int>(cardRect.x) + 12, costY, 10, YELLOW);

        const Rectangle actionBtn = GetActionButtonRect(cardRect);
        const bool hoverBtn = CheckCollisionPointRec(mousePos, actionBtn);
        DrawRectangleRec(actionBtn, hoverBtn ? DARKGREEN : GREEN);
        DrawRectangleLinesEx(actionBtn, 1.0f, LIGHTGRAY);
        DrawText("Lancer / Utiliser", static_cast<int>(actionBtn.x) + 25, static_cast<int>(actionBtn.y) + 7, 11, WHITE);
    }

    EndScissorMode();
}