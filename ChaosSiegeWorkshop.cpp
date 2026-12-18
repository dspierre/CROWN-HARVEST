#include "ChaosSiegeWorkshop.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>

namespace {

constexpr ChaosSiegeType kOrder[4] = {
    ChaosSiegeType::BELIER_DU_CHAOS,
    ChaosSiegeType::CATAPULTE_INFERNALE,
    ChaosSiegeType::CANON_SANGLANT,
    ChaosSiegeType::MORTIER_APOCALYPSE
};

// ---- Palette Chaos ----
constexpr Color kOverlay      { 8, 0, 6, 175 };
constexpr Color kBgDark       { 18, 6, 10, 250 };
constexpr Color kBgTop        { 48, 8, 14, 250 };     // lueur en haut de la modale
constexpr Color kBorderHot    { 255, 90, 25, 255 };   // braise
constexpr Color kBorderDim    { 150, 28, 30, 255 };   // sang seche
constexpr Color kTitle        { 255, 85, 45, 255 };
constexpr Color kSubtitle     { 190, 150, 150, 255 };
constexpr Color kPanelBg      { 30, 10, 14, 255 };
constexpr Color kPanelLine    { 140, 30, 34, 255 };
constexpr Color kResText      { 255, 150, 70, 255 };
constexpr Color kCardBg       { 26, 9, 13, 255 };
constexpr Color kCardLine     { 105, 28, 34, 255 };
constexpr Color kBadgeBg      { 42, 12, 20, 255 };
constexpr Color kCatBg        { 70, 14, 28, 255 };
constexpr Color kCatText      { 255, 150, 130, 255 };
constexpr Color kDescText     { 205, 172, 168, 255 };
constexpr Color kStatBg       { 15, 5, 9, 255 };
constexpr Color kStatLine     { 105, 32, 40, 255 };
constexpr Color kStatText     { 255, 170, 95, 255 };
constexpr Color kMeterZone    { 255, 105, 20, 255 };  // feu
constexpr Color kMeterPene    { 205, 25, 95, 255 };   // cramoisi
constexpr Color kMeterBg      { 16, 5, 9, 255 };
constexpr Color kMeterLabel   { 205, 170, 170, 255 };
constexpr Color kOk           { 150, 255, 70, 255 };  // vert acide
constexpr Color kNo           { 255, 65, 65, 255 };
constexpr Color kCostText     { 225, 200, 195, 255 };
constexpr Color kCostGold     { 255, 190, 80, 255 };
constexpr Color kCostFavor    { 235, 70, 110, 255 };
constexpr Color kBtn          { 135, 20, 28, 255 };
constexpr Color kBtnHover     { 225, 55, 30, 255 };
constexpr Color kBtnOff       { 55, 34, 38, 255 };

Color Mix(Color a, Color b, float t) {
    auto l = [t](unsigned char x, unsigned char y) {
        return static_cast<unsigned char>(static_cast<float>(x) + (static_cast<float>(y) - static_cast<float>(x)) * t);
    };
    return Color{ l(a.r, b.r), l(a.g, b.g), l(a.b, b.b), l(a.a, b.a) };
}

void DrawTextClipped(const char* text, Rectangle bounds, int fontSize, Color color) {
    const int x = static_cast<int>(std::lround(bounds.x));
    const int y = static_cast<int>(std::lround(bounds.y));
    const int w = std::max(1, static_cast<int>(std::lround(bounds.width)));
    const int h = std::max(1, static_cast<int>(std::lround(bounds.height)));
    BeginScissorMode(x, y, w, h);
    DrawText(text, x, y, fontSize, color);
    EndScissorMode();
}

void DrawTextWrapped(const char* text, Rectangle b, int fontSize, Color color, int lineH) {
    BeginScissorMode(static_cast<int>(b.x), static_cast<int>(b.y),
                     std::max(1, static_cast<int>(b.width)), std::max(1, static_cast<int>(b.height)));
    std::string line, word;
    float y = b.y;
    auto flushLine = [&]() {
        DrawText(line.c_str(), static_cast<int>(b.x), static_cast<int>(y), fontSize, color);
        y += static_cast<float>(lineH);
        line.clear();
    };
    for (const char* p = text;; ++p) {
        if (*p == ' ' || *p == '\0') {
            const std::string test = line.empty() ? word : line + " " + word;
            if (!line.empty() && MeasureText(test.c_str(), fontSize) > b.width) {
                flushLine();
                line = word;
            } else {
                line = test;
            }
            word.clear();
            if (*p == '\0') break;
        } else {
            word += *p;
        }
    }
    if (!line.empty()) flushLine();
    EndScissorMode();
}

} // namespace

void ChaosSiegeWorkshop::Open() {
    m_isOpen = true;
    m_statusTimer = 0.0f;
    m_statusMessage.clear();
}
void ChaosSiegeWorkshop::Close() {
    m_isOpen = false;
}
ChaosSiegeSpec ChaosSiegeWorkshop::GetSpec(ChaosSiegeType type) {
    switch (type) {
        case ChaosSiegeType::BELIER_DU_CHAOS:
            return ChaosSiegeSpec{
                ChaosSiegeType::BELIER_DU_CHAOS,
                "Belier du Chaos",
                "B",
                "BRECHE",
                "Ouvre les portes et remparts au contact.",
                120, 80, 60, 15,
                420.0f, 48.0f, 140.0f, 75.0f, 32.0f, 0.40f, 2.5f, 26.0f,
                Color{ 195, 42, 36, 255 }
            };
        case ChaosSiegeType::CATAPULTE_INFERNALE:
            return ChaosSiegeSpec{
                ChaosSiegeType::CATAPULTE_INFERNALE,
                "Catapulte Infernale",
                "C",
                "ARTILLERIE",
                "Projette des braises explosives en zone.",
                140, 90, 70, 20,
                240.0f, 42.0f, 160.0f, 210.0f, 85.0f, 0.35f, 2.8f, 24.0f,
                Color{ 235, 95, 32, 255 }
            };
        case ChaosSiegeType::CANON_SANGLANT:
            return ChaosSiegeSpec{
                ChaosSiegeType::CANON_SANGLANT,
                "Canon Sanglant",
                "S",
                "PERCE-BLINDAGE",
                "Tir tendu haute penetration anti-tours.",
                175, 70, 100, 30,
                270.0f, 36.0f, 205.0f, 320.0f, 45.0f, 0.75f, 3.2f, 25.0f,
                Color{ 165, 28, 52, 255 }
            };
        case ChaosSiegeType::MORTIER_APOCALYPSE:
        default:
            return ChaosSiegeSpec{
                ChaosSiegeType::MORTIER_APOCALYPSE,
                "Mortier Apocalypse",
                "A",
                "APOCALYPSE",
                "Onde de choc devastatrice a grand rayon.",
                230, 110, 130, 45,
                320.0f, 30.0f, 250.0f, 260.0f, 150.0f, 0.65f, 4.0f, 28.0f,
                Color{ 240, 60, 30, 255 }
            };
    }
}

bool ChaosSiegeWorkshop::DefaultCanAfford(const ChaosSiegeSpec& spec, const ChaosSiegeResources& res) {
    return res.gold >= spec.goldCost
        && res.wood >= spec.woodCost
        && res.stone >= spec.stoneCost
        && res.favor >= spec.favorCost;
}

Rectangle ChaosSiegeWorkshop::GetModalRect(Rectangle screenBounds) {
    const float marginX = std::max(20.0f, screenBounds.width * 0.03f);
    const float topY = std::max(44.0f, screenBounds.height * 0.06f);
    const float bottomReserve = std::max(84.0f, screenBounds.height * 0.13f);
    return Rectangle{
        screenBounds.x + marginX,
        screenBounds.y + topY,
        std::max(320.0f, screenBounds.width - marginX * 2.0f),
        std::max(320.0f, screenBounds.height - topY - bottomReserve)
    };
}

Rectangle ChaosSiegeWorkshop::GetCloseButtonRect(Rectangle modal) {
    const float size = 44.0f;
    return Rectangle{
        modal.x + modal.width - size - 14.0f,
        modal.y + 12.0f,
        size,
        size
    };
}

void ChaosSiegeWorkshop::GetCardRects(Rectangle modal, Rectangle outCards[4]) {
    const float padX = 16.0f;
    const float gap = 14.0f;
    const float topOffset = 128.0f;
    const float bottomPad = 16.0f;
    const float availW = modal.width - padX * 2.0f - gap * 3.0f;
    const float cardW = std::max(120.0f, availW / 4.0f);
    const float cardH = std::max(200.0f, modal.height - topOffset - bottomPad);
    const float y = modal.y + topOffset;

    for (int i = 0; i < 4; ++i) {
        outCards[i] = Rectangle{
            modal.x + padX + static_cast<float>(i) * (cardW + gap),
            y,
            cardW,
            cardH
        };
    }
}

void ChaosSiegeWorkshop::DrawMeterBar(
    Rectangle rect,
    float ratio,
    Color fillColor,
    const char* label,
    const char* valueText
) {
    const float clamped = std::clamp(ratio, 0.0f, 1.0f);
    DrawRectangleRec(rect, kMeterBg);
    DrawRectangle(
        static_cast<int>(rect.x),
        static_cast<int>(rect.y),
        static_cast<int>(rect.width * clamped),
        static_cast<int>(rect.height),
        fillColor
    );
    DrawRectangleLinesEx(rect, 1.0f, kStatLine);

    const int ty = static_cast<int>(rect.y + rect.height) + 4;
    DrawText(label, static_cast<int>(rect.x), ty, 13, kMeterLabel);
    const int valW = MeasureText(valueText, 13);
    DrawText(valueText, static_cast<int>(rect.x + rect.width) - valW, ty, 13, kStatText);
}

bool ChaosSiegeWorkshop::Update(
    Rectangle screenBounds,
    ChaosSiegeResources& resources,
    const ChaosSiegeWorkshopCallbacks& callbacks
) {
    if (!m_isOpen) {
        return false;
    }

    const float dt = GetFrameTime();
    if (m_statusTimer > 0.0f) {
        m_statusTimer = std::max(0.0f, m_statusTimer - dt);
        if (m_statusTimer == 0.0f) {
            m_statusMessage.clear();
        }
    }

    if (IsKeyPressed(KEY_ESCAPE)) {
        Close();
        if (callbacks.onClose) {
            callbacks.onClose(callbacks.userData);
        }
        return true;
    }

    const Rectangle modal = GetModalRect(screenBounds);
    const Rectangle closeBtn = GetCloseButtonRect(modal);
    Rectangle cards[4];
    GetCardRects(modal, cards);
    const Vector2 mouse = GetMousePosition();
    const bool clicked = IsMouseButtonPressed(MOUSE_LEFT_BUTTON);

    if (clicked && CheckCollisionPointRec(mouse, closeBtn)) {
        Close();
        if (callbacks.onClose) {
            callbacks.onClose(callbacks.userData);
        }
        return true;
    }

    int triggerIndex = -1;
    if (IsKeyPressed(KEY_ONE) || IsKeyPressed(KEY_KP_1)) triggerIndex = 0;
    else if (IsKeyPressed(KEY_TWO) || IsKeyPressed(KEY_KP_2)) triggerIndex = 1;
    else if (IsKeyPressed(KEY_THREE) || IsKeyPressed(KEY_KP_3)) triggerIndex = 2;
    else if (IsKeyPressed(KEY_FOUR) || IsKeyPressed(KEY_KP_4)) triggerIndex = 3;

    if (clicked) {
        for (int i = 0; i < 4; ++i) {
            const Rectangle btnRect{
                cards[i].x + 14.0f,
                cards[i].y + cards[i].height - 54.0f,
                cards[i].width - 28.0f,
                40.0f
            };
            if (CheckCollisionPointRec(mouse, btnRect) || CheckCollisionPointRec(mouse, cards[i])) {
                m_selectedIndex = i;
                if (CheckCollisionPointRec(mouse, btnRect)) {
                    triggerIndex = i;
                }
                break;
            }
        }
    }

    if (triggerIndex >= 0 && triggerIndex < 4) {
        const ChaosSiegeType type = kOrder[triggerIndex];
        const ChaosSiegeSpec spec = GetSpec(type);
        const bool affordable = callbacks.canAfford
            ? callbacks.canAfford(callbacks.userData, type, resources)
            : DefaultCanAfford(spec, resources);

        if (!affordable) {
            m_statusMessage = std::string("Ressources insuffisantes pour ") + spec.name;
            m_statusTimer = 2.4f;
            return true;
        }

        bool recruited = false;
        if (callbacks.recruit) {
            recruited = callbacks.recruit(callbacks.userData, type, resources);
        } else {
            resources.gold -= spec.goldCost;
            resources.wood -= spec.woodCost;
            resources.stone -= spec.stoneCost;
            resources.favor = std::max(0, resources.favor - spec.favorCost);
            recruited = true;
        }

        if (recruited) {
            m_selectedIndex = triggerIndex;
            m_statusMessage = std::string("Recrute : ") + spec.name;
            m_statusTimer = 2.0f;
        }
        return true;
    }

    // Bloque les clics sur la carte derriere la modale
    return clicked && CheckCollisionPointRec(mouse, modal);
}

void ChaosSiegeWorkshop::Draw(
    Rectangle screenBounds,
    const ChaosSiegeResources& resources,
    const ChaosSiegeWorkshopCallbacks& callbacks
) const {
    if (!m_isOpen) {
        return;
    }

    const float t = static_cast<float>(GetTime());
    const float pulse = 0.5f + 0.5f * std::sin(t * 3.0f);
    const Color borderPulse = Mix(kBorderDim, kBorderHot, pulse);

    DrawRectangleRec(screenBounds, kOverlay);

    const Rectangle modal = GetModalRect(screenBounds);
    DrawRectangleRec(modal, kBgDark);
    DrawRectangleGradientV(
        static_cast<int>(modal.x), static_cast<int>(modal.y),
        static_cast<int>(modal.width), 110,
        kBgTop, kBgDark
    );
    DrawRectangleLinesEx(modal, 2.5f, borderPulse);

    DrawText("Atelier de Siege du Chaos", static_cast<int>(modal.x) + 18, static_cast<int>(modal.y) + 12, 30, kTitle);
    DrawText(
        "Batiment : Atelier de Siege du Chaos  |  Variantes : 4  |  [1-4] Recruter  |  [Echap] Fermer",
        static_cast<int>(modal.x) + 18,
        static_cast<int>(modal.y) + 46,
        15,
        kSubtitle
    );

    const Rectangle closeBtn = GetCloseButtonRect(modal);
    const bool hoverClose = CheckCollisionPointRec(GetMousePosition(), closeBtn);
    DrawRectangleRec(closeBtn, hoverClose ? kBtnHover : Color{ 110, 18, 24, 255 });
    DrawRectangleLinesEx(closeBtn, 1.5f, kBorderHot);
    DrawText("X", static_cast<int>(closeBtn.x) + 14, static_cast<int>(closeBtn.y) + 9, 26, RAYWHITE);

    const Rectangle resBar{ modal.x + 16.0f, modal.y + 76.0f, modal.width - 32.0f, 36.0f };
    DrawRectangleRec(resBar, kPanelBg);
    DrawRectangleLinesEx(resBar, 1.0f, kPanelLine);
    char resBuf[160];
    std::snprintf(
        resBuf,
        sizeof(resBuf),
        "Or : %d   |   Bois : %d   |   Pierre : %d   |   Faveur : %d",
        resources.gold,
        resources.wood,
        resources.stone,
        resources.favor
    );
    DrawText(resBuf, static_cast<int>(resBar.x) + 14, static_cast<int>(resBar.y) + 9, 18, kResText);

    if (m_statusTimer > 0.0f && !m_statusMessage.empty()) {
        const int msgW = MeasureText(m_statusMessage.c_str(), 16);
        DrawText(
            m_statusMessage.c_str(),
            static_cast<int>(resBar.x + resBar.width) - msgW - 14,
            static_cast<int>(resBar.y) + 10,
            16,
            Color{ 255, 120, 90, 255 }
        );
    }

    Rectangle cards[4];
    GetCardRects(modal, cards);
    const Vector2 mouse = GetMousePosition();

    for (int i = 0; i < 4; ++i) {
        const ChaosSiegeSpec spec = GetSpec(kOrder[i]);
        const Rectangle card = cards[i];
        const bool affordable = callbacks.canAfford
            ? callbacks.canAfford(callbacks.userData, spec.type, resources)
            : DefaultCanAfford(spec, resources);
        const bool selected = (m_selectedIndex == i);
        const bool hovered = CheckCollisionPointRec(mouse, card);

        DrawRectangleRec(card, kCardBg);
        // Lueur d'accent en haut de la carte
        DrawRectangleGradientV(
            static_cast<int>(card.x), static_cast<int>(card.y),
            static_cast<int>(card.width), 90,
            Color{ spec.accentColor.r, spec.accentColor.g, spec.accentColor.b, 55 },
            kCardBg
        );
        DrawRectangleLinesEx(
            card,
            selected ? 2.5f : 1.5f,
            selected ? borderPulse : (hovered ? spec.accentColor : kCardLine)
        );

        const Rectangle badge{ card.x + 14.0f, card.y + 14.0f, 52.0f, 52.0f };
        DrawRectangleRec(badge, kBadgeBg);
        DrawRectangleLinesEx(badge, 1.5f, spec.accentColor);
        const int tagW = MeasureText(spec.tag, 26);
        DrawText(spec.tag, static_cast<int>(badge.x + badge.width * 0.5f) - tagW / 2, static_cast<int>(badge.y) + 13, 26, RAYWHITE);

        DrawTextClipped(spec.name, Rectangle{ card.x + 76.0f, card.y + 14.0f, card.width - 90.0f, 24.0f }, 20, Color{ 255, 205, 160, 255 });

        const Rectangle catBox{ card.x + 76.0f, card.y + 42.0f, std::min(155.0f, card.width - 92.0f), 24.0f };
        DrawRectangleRec(catBox, kCatBg);
        DrawRectangleLinesEx(catBox, 1.0f, spec.accentColor);
        DrawTextClipped(spec.category, Rectangle{ catBox.x + 7.0f, catBox.y + 5.0f, catBox.width - 14.0f, 16.0f }, 13, kCatText);

        DrawTextWrapped(spec.description, Rectangle{ card.x + 14.0f, card.y + 76.0f, card.width - 28.0f, 40.0f }, 14, kDescText, 18);

        const Rectangle statBox{ card.x + 14.0f, card.y + 120.0f, card.width - 28.0f, 34.0f };
        DrawRectangleRec(statBox, kStatBg);
        DrawRectangleLinesEx(statBox, 1.0f, kStatLine);
        char statBuf[128];
        std::snprintf(
            statBuf,
            sizeof(statBuf),
            "ATQ %.0f | Portee %.0f | Pene %.0f%%",
            spec.attackDamage,
            spec.attackRange,
            spec.armorPenetration * 100.0f
        );
        DrawTextClipped(statBuf, Rectangle{ statBox.x + 8.0f, statBox.y + 9.0f, statBox.width - 16.0f, 18.0f }, 14, kStatText);

        const float meterW = (card.width - 38.0f) * 0.5f;
        char zoneVal[32];
        char peneVal[32];
        std::snprintf(zoneVal, sizeof(zoneVal), "%.0f", spec.splashRadius);
        std::snprintf(peneVal, sizeof(peneVal), "%.0f%%", spec.armorPenetration * 100.0f);
        DrawMeterBar(
            Rectangle{ card.x + 14.0f, card.y + 170.0f, meterW, 12.0f },
            spec.splashRadius / 160.0f,
            kMeterZone,
            "Zone",
            zoneVal
        );
        DrawMeterBar(
            Rectangle{ card.x + 24.0f + meterW, card.y + 170.0f, meterW, 12.0f },
            spec.armorPenetration,
            kMeterPene,
            "Pene",
            peneVal
        );

        const float costY = card.y + 216.0f;
        DrawText(
            affordable ? "Peut recruter" : "Ressources insuffisantes",
            static_cast<int>(card.x) + 14,
            static_cast<int>(costY),
            16,
            affordable ? kOk : kNo
        );

        char costLine[96];
        std::snprintf(costLine, sizeof(costLine), "* Bois : %d", spec.woodCost);
        DrawText(costLine, static_cast<int>(card.x) + 14, static_cast<int>(costY) + 26, 16, kCostText);
        std::snprintf(costLine, sizeof(costLine), "* Pierre : %d", spec.stoneCost);
        DrawText(costLine, static_cast<int>(card.x) + 14, static_cast<int>(costY) + 48, 16, kCostText);
        std::snprintf(costLine, sizeof(costLine), "* Or : %d", spec.goldCost);
        DrawText(costLine, static_cast<int>(card.x) + 14, static_cast<int>(costY) + 70, 16, kCostGold);
        std::snprintf(costLine, sizeof(costLine), "* Faveur : %d", spec.favorCost);
        DrawText(costLine, static_cast<int>(card.x) + 14, static_cast<int>(costY) + 92, 16, kCostFavor);

        const Rectangle btnRect{
            card.x + 14.0f,
            card.y + card.height - 54.0f,
            card.width - 28.0f,
            40.0f
        };
        const bool hoverBtn = CheckCollisionPointRec(mouse, btnRect);
        const Color btnColor = !affordable ? kBtnOff : (hoverBtn ? kBtnHover : kBtn);
        DrawRectangleRec(btnRect, btnColor);
        DrawRectangleLinesEx(btnRect, 1.5f, affordable ? kBorderHot : GRAY);
        char btnLabel[32];
        std::snprintf(btnLabel, sizeof(btnLabel), "Recruter [%d]", i + 1);
        const int btnW = MeasureText(btnLabel, 18);
        DrawText(
            btnLabel,
            static_cast<int>(btnRect.x + btnRect.width * 0.5f) - btnW / 2,
            static_cast<int>(btnRect.y) + 11,
            18,
            affordable ? RAYWHITE : LIGHTGRAY
        );
    }
}
