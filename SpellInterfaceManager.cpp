#include "SpellInterfaceManager.h"
#include "SpellBalance.h"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdio>
#include <vector>

namespace {
// ==========================================
// CONSTANTES & PALETTE GRIMOIRE (PLUS CLAIRE)
// ==========================================
enum class SpellCategoryFilter {
    ALL,
    OFFENSIVE,
    CONTROL_DEFENSE,
    ECONOMY
};

struct FilterTabDef {
    SpellCategoryFilter filter;
    const char* label;
    int hotkey;
    float width;
};

struct CardLayout {
    float startX = 0.0f;
    float startY = 0.0f;
    float cardWidth = 230.0f;
    float cardHeight = 292.0f;
    float spacingX = 16.0f;
    float spacingY = 16.0f;
    int maxColumns = 5;
};

constexpr Color kOverlayBg         = Color{ 16, 22, 34, 128 };
constexpr Color kPanelTop          = Color{ 48, 60, 84, 250 };
constexpr Color kPanelBottom       = Color{ 32, 41, 58, 252 };
constexpr Color kCardTop           = Color{ 66, 81, 110, 246 };
constexpr Color kCardBottom        = Color{ 44, 55, 76, 248 };
constexpr Color kCardHoverTop      = Color{ 82, 100, 134, 252 };
constexpr Color kCardHoverBottom   = Color{ 54, 67, 92, 254 };
constexpr Color kBorderSubtle      = Color{ 126, 145, 178, 220 };
constexpr Color kInnerHighlight    = Color{ 255, 255, 255, 42 };
constexpr Color kGoldBright        = Color{ 246, 210, 96, 255 };
constexpr Color kGoldMuted         = Color{ 196, 162, 68, 235 };
constexpr Color kTextSecondary     = Color{ 206, 216, 232, 255 };
constexpr Color kBtnReadyTop       = Color{ 68, 206, 118, 255 };
constexpr Color kBtnReadyHoverTop  = Color{ 92, 226, 140, 255 };
constexpr Color kBtnCooldownBg     = Color{ 96, 74, 42, 245 };
constexpr Color kBtnCooldownBorder = Color{ 236, 162, 68, 230 };
constexpr Color kBtnDisabledBg     = Color{ 58, 68, 88, 245 };
constexpr Color kBtnDisabledBorder = Color{ 138, 150, 174, 210 };
constexpr Color kCostMissing       = Color{ 248, 98, 98, 255 };
constexpr Color kGoldOk            = Color{ 250, 212, 86, 255 };
constexpr Color kWoodOk            = Color{ 232, 174, 108, 255 };
constexpr Color kStoneOk           = Color{ 216, 224, 238, 255 };
constexpr Color kFoodOk            = Color{ 96, 232, 136, 255 };
constexpr Color kDamageColor       = Color{ 255, 132, 92, 255 };

constexpr std::array<FilterTabDef, 4> kFilterTabs = {{
    { SpellCategoryFilter::ALL,             "Tous",               KEY_ONE,   66.0f },
    { SpellCategoryFilter::OFFENSIVE,       "Attaque",            KEY_TWO,   96.0f },
    { SpellCategoryFilter::CONTROL_DEFENSE, "Défense / Contrôle", KEY_THREE, 174.0f },
    { SpellCategoryFilter::ECONOMY,         "Économie",           KEY_FOUR,  102.0f }
}};

// --- ÉTAT INTERNE DE L'UI ---
SpellCategoryFilter gActiveFilter = SpellCategoryFilter::ALL;
int gAvailableMages = 0;
bool gDraggingScrollbar = false;
Font gUiFont = { 0 };
bool gHasCustomFont = false;

// ==========================================
// HELPERS TYPOGRAPHIE & FILTRAGE
// ==========================================
void DrawModernText(const char* text, float x, float y, float fontSize, Color color, float spacing = 0.7f) {
    if (gHasCustomFont && gUiFont.texture.id != 0) {
        DrawTextEx(gUiFont, text, Vector2{ x, y }, fontSize, spacing, color);
    } else {
        DrawText(text, static_cast<int>(x), static_cast<int>(y), static_cast<int>(fontSize), color);
    }
}

float MeasureModernText(const char* text, float fontSize, float spacing = 0.7f) {
    if (gHasCustomFont && gUiFont.texture.id != 0) {
        return MeasureTextEx(gUiFont, text, fontSize, spacing).x;
    }
    return static_cast<float>(MeasureText(text, static_cast<int>(fontSize)));
}

bool MatchesFilter(SpellType type, SpellCategoryFilter filter) {
    if (filter == SpellCategoryFilter::ALL) return true;
    switch (type) {
        case SpellType::METEORES:
        case SpellType::CHAINE_ECLAIRS:
        case SpellType::MUR_FEU:
        case SpellType::SPECTRE:
        case SpellType::ESSAIM_SPECTRAL:
        case SpellType::RUNE_RESONANCE:
            return filter == SpellCategoryFilter::OFFENSIVE;
        case SpellType::BLIZZARD:
        case SpellType::BOUCLIER_ARCANIQUE:
        case SpellType::VORTEX:
        case SpellType::MALEDICTION:
        case SpellType::BRUME:
        case SpellType::PUITS_GRAVITE:
        case SpellType::NOVA_CRYOGENIQUE:
        case SpellType::SIPHON_VITAL:
            return filter == SpellCategoryFilter::CONTROL_DEFENSE;
        case SpellType::TRANSMUTATION_OR:
        case SpellType::HATE_ARCANIQUE:
        case SpellType::INVERSION_TEMPORELLE:
            return filter == SpellCategoryFilter::ECONOMY;
        case SpellType::COUNT:
        default:
            return false;
    }
}

const char* GetCategoryBadgeLabel(SpellType type) {
    if (MatchesFilter(type, SpellCategoryFilter::OFFENSIVE)) return "Attaque";
    if (MatchesFilter(type, SpellCategoryFilter::CONTROL_DEFENSE)) return "Contrôle";
    if (MatchesFilter(type, SpellCategoryFilter::ECONOMY)) return "Économie";
    return "Sort";
}

Color GetCategoryBadgeColor(SpellType type) {
    if (MatchesFilter(type, SpellCategoryFilter::OFFENSIVE)) return Color{ 252, 128, 102, 255 };
    if (MatchesFilter(type, SpellCategoryFilter::CONTROL_DEFENSE)) return Color{ 128, 214, 255, 255 };
    if (MatchesFilter(type, SpellCategoryFilter::ECONOMY)) return kGoldBright;
    return kTextSecondary;
}

std::vector<SpellInfo> GetFilteredSpells() {
    std::vector<SpellInfo> result;
    const auto& allSpells = SpellDatabase::GetAllSpells();
    result.reserve(allSpells.size());

    for (const auto& spell : allSpells) {
        if (MatchesFilter(spell.type, gActiveFilter)) {
            result.push_back(spell);
        }
    }
    return result;
}

// ==========================================
// HELPERS GÉOMÉTRIE & SCROLL
// ==========================================
Rectangle GetPanelRect() {
    const float sw = static_cast<float>(GetScreenWidth());
    const float sh = static_cast<float>(GetScreenHeight());
    const float marginX = std::max(28.0f, sw * 0.035f);
    const float marginY = std::max(28.0f, sh * 0.045f);
    return {
        marginX,
        marginY,
        std::max(360.0f, sw - marginX * 2.0f),
        std::max(280.0f, sh - marginY * 2.0f)
    };
}

Rectangle GetCloseButtonRect(const Rectangle& panelRect) {
    return { panelRect.x + panelRect.width - 54.0f, panelRect.y + 15.0f, 34.0f, 34.0f };
}

Rectangle GetFilterTabRect(const Rectangle& panelRect, std::size_t tabIndex) {
    const float tabHeight = 30.0f;
    const float spacing = 10.0f;
    float x = panelRect.x + 24.0f;
    for (std::size_t i = 0; i < tabIndex; ++i) {
        x += kFilterTabs[i].width + spacing;
    }
    return { x, panelRect.y + 64.0f, kFilterTabs[tabIndex].width, tabHeight };
}

CardLayout ComputeCardLayout(const Rectangle& panelRect, float scrollY) {
    CardLayout layout;
    layout.startX = panelRect.x + 24.0f;
    layout.startY = panelRect.y + 108.0f - scrollY;
    const float usableWidth = std::max(layout.cardWidth, panelRect.width - 66.0f);
    layout.maxColumns = std::max(
        1,
        static_cast<int>((usableWidth + layout.spacingX) / (layout.cardWidth + layout.spacingX))
    );
    const int colsUsed = std::min(layout.maxColumns, 5);
    const float totalGridW = static_cast<float>(colsUsed) * layout.cardWidth +
                             static_cast<float>(std::max(0, colsUsed - 1)) * layout.spacingX;
    if (totalGridW < usableWidth && layout.maxColumns <= 5) {
        layout.startX = panelRect.x + 24.0f + (usableWidth - totalGridW) * 0.5f;
    }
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

Rectangle GetIconRect(const Rectangle& cardRect) {
    return { cardRect.x + 12.0f, cardRect.y + 12.0f, 46.0f, 46.0f };
}

Rectangle GetActionButtonRect(const Rectangle& cardRect) {
    return { cardRect.x + 12.0f, cardRect.y + cardRect.height - 42.0f, cardRect.width - 24.0f, 30.0f };
}

Rectangle GetScrollbarTrackRect(const Rectangle& panelRect) {
    return {
        panelRect.x + panelRect.width - 16.0f,
        panelRect.y + 102.0f,
        8.0f,
        std::max(40.0f, panelRect.height - 114.0f)
    };
}

float GetMaxScroll(const Rectangle& panelRect, const CardLayout& baseLayout, std::size_t spellCount) {
    if (spellCount == 0) return 0.0f;
    const int totalRows = (static_cast<int>(spellCount) + baseLayout.maxColumns - 1) / baseLayout.maxColumns;
    const float contentHeight = static_cast<float>(totalRows) * (baseLayout.cardHeight + baseLayout.spacingY);
    const float visibleHeight = std::max(0.0f, panelRect.height - 120.0f);
    return std::max(0.0f, contentHeight - visibleHeight);
}

std::vector<std::string> WrapTextToWidth(const std::string& text, float fontSize, float maxWidth) {
    std::vector<std::string> lines;
    std::string currentLine;
    std::string word;
    auto flushWord = [&]() {
        if (word.empty()) return;
        const std::string candidate = currentLine.empty() ? word : (currentLine + " " + word);
        if (MeasureModernText(candidate.c_str(), fontSize) <= maxWidth || currentLine.empty()) {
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

// ==========================================
// HELPERS DE DESSIN (CARTE & BANNIÈRES)
// ==========================================
void DrawElevatedCard(
    Rectangle rect,
    float roundness,
    int segments,
    Color topCol,
    Color bottomCol,
    Color borderCol,
    float borderThick
) {
    const Rectangle shadowRect = { rect.x + 2.0f, rect.y + 4.0f, rect.width, rect.height };
    DrawRectangleRounded(shadowRect, roundness, segments, Color{ 0, 0, 0, 75 });
    DrawRectangleRounded(rect, roundness, segments, topCol);
    const Rectangle lowerHalf = { rect.x, rect.y + rect.height * 0.42f, rect.width, rect.height * 0.58f };
    DrawRectangleGradientV(
        static_cast<int>(lowerHalf.x),
        static_cast<int>(lowerHalf.y),
        static_cast<int>(lowerHalf.width),
        static_cast<int>(lowerHalf.height),
        Fade(topCol, 0.0f),
        bottomCol
    );
    const Rectangle innerShine = { rect.x + 2.0f, rect.y + 2.0f, rect.width - 4.0f, rect.height - 4.0f };
    DrawRectangleRoundedLinesEx(innerShine, roundness, segments, 1.0f, kInnerHighlight);
    DrawRectangleRoundedLinesEx(rect, roundness, segments, borderThick, borderCol);
}

void DrawStatusBanner(const std::string& message) {
    const float fontSize = 18.0f;
    const float textWidth = MeasureModernText(message.c_str(), fontSize);
    const float boxWidth = textWidth + 36.0f;
    const float boxHeight = 38.0f;
    const Rectangle bannerRect = {
        (static_cast<float>(GetScreenWidth()) - boxWidth) * 0.5f,
        18.0f,
        boxWidth,
        boxHeight
    };
    DrawElevatedCard(bannerRect, 0.35f, 8, kPanelTop, kPanelBottom, kGoldBright, 1.5f);
    DrawModernText(message.c_str(), bannerRect.x + 18.0f, bannerRect.y + 9.0f, fontSize, kGoldBright);
}

void DrawTargetingHintBanner() {
    const char* hint = "Mode ciblage actif - Clic gauche : lancer | Clic droit / Echap : annuler";
    const float hw = MeasureModernText(hint, 14.0f);
    const Rectangle hintBox = {
        (static_cast<float>(GetScreenWidth()) - hw - 32.0f) * 0.5f,
        static_cast<float>(GetScreenHeight()) - 46.0f,
        hw + 32.0f,
        30.0f
    };
    DrawElevatedCard(hintBox, 0.35f, 8, kPanelTop, kPanelBottom, kGoldBright, 1.2f);
    DrawModernText(hint, hintBox.x + 16.0f, hintBox.y + 8.0f, 14.0f, kGoldBright);
}
} // namespace

// ==========================================
// IMPLÉMENTATION SPELL INTERFACE MANAGER
// ==========================================
SpellInterfaceManager::SpellInterfaceManager() = default;

void SpellInterfaceManager::LoadAssets(const std::string& iconDirectory) {
    renderer.LoadIconsFromDirectory(iconDirectory);
    const std::array<const char*, 3> candidateFonts = {
        "asset/fonts/Cinzel-SemiBold.ttf",
        "asset/fonts/font.ttf",
        "asset/font.ttf"
    };
    for (const char* path : candidateFonts) {
        if (FileExists(path)) {
            if (gHasCustomFont && gUiFont.texture.id != 0) {
                UnloadFont(gUiFont);
            }
            gUiFont = LoadFontEx(path, 32, nullptr, 0);
            SetTextureFilter(gUiFont.texture, TEXTURE_FILTER_BILINEAR);
            gHasCustomFont = (gUiFont.texture.id != 0);
            break;
        }
    }
}

void SpellInterfaceManager::UnloadAssets() {
    renderer.UnloadIcons();
    if (gHasCustomFont && gUiFont.texture.id != 0) {
        UnloadFont(gUiFont);
        gUiFont = { 0 };
        gHasCustomFont = false;
    }
}

void SpellInterfaceManager::ToggleShop() {
    shopOpen = !shopOpen;
    gDraggingScrollbar = false;
    if (shopOpen) {
        scrollY = 0.0f;
    }
}

void SpellInterfaceManager::OpenShop() {
    shopOpen = true;
    gDraggingScrollbar = false;
    scrollY = 0.0f;
}

void SpellInterfaceManager::CloseShop() {
    shopOpen = false;
    gDraggingScrollbar = false;
}

bool SpellInterfaceManager::IsShopOpen() const {
    return shopOpen;
}

void SpellInterfaceManager::SetAvailableMages(int count) {
    gAvailableMages = std::max(0, count);
}

int SpellInterfaceManager::GetAvailableMages() const {
    return gAvailableMages;
}

void SpellInterfaceManager::SelectSpell(SpellType type) {
    if (type == SpellType::COUNT) {
        ClearSelectedSpell();
        return;
    }
    selectedSpell = type;
}

void SpellInterfaceManager::ClearSelectedSpell() {
    selectedSpell = SpellType::COUNT;
}

SpellType SpellInterfaceManager::GetSelectedSpell() const {
    return selectedSpell;
}

SpellRenderer& SpellInterfaceManager::GetRenderer() {
    return renderer;
}

const SpellRenderer& SpellInterfaceManager::GetRenderer() const {
    return renderer;
}

void SpellInterfaceManager::SetStatusMessage(const std::string& msg, float duration) {
    statusMessage = msg;
    statusTimer = duration;
}

void SpellInterfaceManager::Update(float dt, SpellSystem& spellSystem) {
    spellSystem.Update(dt);
    if (spellSystem.GetMageCount() > 0 && gAvailableMages == 0) {
        gAvailableMages = spellSystem.GetMageCount();
    } else if (spellSystem.GetMageCount() != gAvailableMages && gAvailableMages > 0) {
        spellSystem.SetMageCount(gAvailableMages);
    }

    if (statusTimer > 0.0f) {
        statusTimer = std::max(0.0f, statusTimer - dt);
        if (statusTimer <= 0.0f) {
            statusMessage.clear();
        }
    }
}

void SpellInterfaceManager::TryExecuteSpell(
    SpellType type,
    Vector2 targetPos,
    SpellSystem& spellSystem,
    int& gold,
    int& stone,
    int& wood,
    int& food,
    int& outGoldGain
) {
    if (gAvailableMages > 0 && spellSystem.GetMageCount() <= 0) {
        spellSystem.SetMageCount(gAvailableMages);
    }

    std::string feedback;
    const bool casted = spellSystem.TryCastSpell(
        type,
        targetPos,
        gold,
        stone,
        wood,
        food,
        outGoldGain,
        &feedback
    );

    if (!feedback.empty()) {
        SetStatusMessage(feedback, casted ? 2.5f : 2.0f);
    }

    if (casted) {
        ClearSelectedSpell();
    }
}

void SpellInterfaceManager::HandleInput(
    Vector2 mousePos,
    SpellSystem& spellSystem,
    int& gold,
    int& stone,
    int& wood,
    int& food,
    int& outGoldGain
) {
    outGoldGain = 0;

    if (spellSystem.GetMageCount() > 0 && gAvailableMages == 0) {
        gAvailableMages = spellSystem.GetMageCount();
    }

    // Annulation du ciblage ou fermeture du grimoire
    if (IsKeyPressed(KEY_ESCAPE) || (selectedSpell != SpellType::COUNT && IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))) {
        if (selectedSpell != SpellType::COUNT) {
            ClearSelectedSpell();
            SetStatusMessage("Ciblage annulé.", 1.5f);
            return;
        }
        if (shopOpen) {
            CloseShop();
            return;
        }
    }

    // Lancement du sort ciblé sur la carte
    if (!shopOpen) {
        if (selectedSpell != SpellType::COUNT && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            TryExecuteSpell(selectedSpell, mousePos, spellSystem, gold, stone, wood, food, outGoldGain);
        }
        return;
    }

    const Rectangle panelRect = GetPanelRect();
    const Rectangle closeBtn = GetCloseButtonRect(panelRect);

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mousePos, closeBtn)) {
        CloseShop();
        return;
    }

    // Raccourcis et clics sur les onglets de filtre
    for (std::size_t t = 0; t < kFilterTabs.size(); ++t) {
        const bool clickedTab = IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
                              CheckCollisionPointRec(mousePos, panelRect) &&
                              CheckCollisionPointRec(mousePos, GetFilterTabRect(panelRect, t));
        if (IsKeyPressed(kFilterTabs[t].hotkey) || clickedTab) {
            gActiveFilter = kFilterTabs[t].filter;
            scrollY = 0.0f;
            return;
        }
    }

    const std::vector<SpellInfo> visibleSpells = GetFilteredSpells();
    const CardLayout baseLayout = ComputeCardLayout(panelRect, 0.0f);
    const float maxScroll = GetMaxScroll(panelRect, baseLayout, visibleSpells.size());

    // Défilement par barre ou molette
    const Rectangle trackRect = GetScrollbarTrackRect(panelRect);
    if (maxScroll > 0.0f) {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mousePos, trackRect)) {
            gDraggingScrollbar = true;
        }
        if (gDraggingScrollbar) {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                const float ratio = std::clamp((mousePos.y - trackRect.y) / trackRect.height, 0.0f, 1.0f);
                scrollY = ratio * maxScroll;
            } else {
                gDraggingScrollbar = false;
            }
        }
    } else {
        gDraggingScrollbar = false;
    }

    if (!gDraggingScrollbar && CheckCollisionPointRec(mousePos, panelRect)) {
        scrollY -= GetMouseWheelMove() * 54.0f;
    }
    scrollY = std::clamp(scrollY, 0.0f, maxScroll);

    // Sélection d'un sort depuis la grille
    if (!CheckCollisionPointRec(mousePos, panelRect) || !IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        return;
    }

    const CardLayout scrolledLayout = ComputeCardLayout(panelRect, scrollY);
    for (std::size_t i = 0; i < visibleSpells.size(); ++i) {
        const Rectangle cardRect = GetCardRect(scrolledLayout, i);
        const Rectangle actionBtn = GetActionButtonRect(cardRect);
        if (!CheckCollisionPointRec(mousePos, actionBtn)) continue;

        const SpellInfo& spell = visibleSpells[i];
        const bool ready = spellSystem.IsReady(spell.type);
        const float cdLeft = spellSystem.GetRemainingCooldown(spell.type);
        const bool affordable = spellSystem.CanAfford(spell.type, gold, stone, wood, food);

        if (gAvailableMages <= 0) {
            SetStatusMessage("Aucun magicien disponible pour lancer un sort.", 2.0f);
            return;
        }
        if (!ready) {
            char buf[96];
            std::snprintf(buf, sizeof(buf), "Sort en recharge (%.1fs)", cdLeft);
            SetStatusMessage(buf, 2.0f);
            return;
        }
        if (!affordable) {
            SetStatusMessage("Ressources insuffisantes.", 2.0f);
            return;
        }

        SelectSpell(spell.type);
        CloseShop();
        char infoBuf[128];
        std::snprintf(infoBuf, sizeof(infoBuf), "Ciblez avec %s (Clic gauche / Clic droit pour annuler)", spell.name.c_str());
        SetStatusMessage(infoBuf, 2.5f);
        return;
    }
}

void SpellInterfaceManager::DrawWorldEffects(Vector2 mousePos, const SpellSystem& spellSystem, bool targetingMode) {
    for (const ActiveSpellEffect& effect : spellSystem.GetActiveEffects()) {
        const float progress = (effect.duration > 0.0f) ? (effect.elapsed / effect.duration) : 1.0f;
        renderer.DrawAreaEffect(effect.type, effect.position, effect.radius, progress);
    }

    if (targetingMode && selectedSpell != SpellType::COUNT) {
        const float pulse = static_cast<float>(GetTime()) * 2.0f;
        renderer.DrawAreaEffect(selectedSpell, mousePos, SpellBalance::GetRadius(selectedSpell), pulse - static_cast<float>(static_cast<int>(pulse)));
    }
}

void SpellInterfaceManager::DrawUI(
    Vector2 mousePos,
    const SpellSystem& spellSystem,
    int gold,
    int stone,
    int wood,
    int food
) {
    if (!statusMessage.empty() && statusTimer > 0.0f) {
        DrawStatusBanner(statusMessage);
    }

    if (!shopOpen) {
        if (selectedSpell != SpellType::COUNT) {
            DrawTargetingHintBanner();
        }
        return;
    }

    const int displayedMages = (spellSystem.GetMageCount() > 0) ? spellSystem.GetMageCount() : gAvailableMages;

    const float sw = static_cast<float>(GetScreenWidth());
    const float sh = static_cast<float>(GetScreenHeight());
    DrawRectangle(0, 0, static_cast<int>(sw), static_cast<int>(sh), kOverlayBg);

    const Rectangle panelRect = GetPanelRect();
    const std::vector<SpellInfo> visibleSpells = GetFilteredSpells();
    const CardLayout baseLayout = ComputeCardLayout(panelRect, 0.0f);
    const float maxScroll = GetMaxScroll(panelRect, baseLayout, visibleSpells.size());
    scrollY = std::clamp(scrollY, 0.0f, maxScroll);

    const CardLayout layout = ComputeCardLayout(panelRect, scrollY);

    // --- EN-TÊTE DU GRIMOIRE ---
    DrawElevatedCard(panelRect, 0.04f, 12, kPanelTop, kPanelBottom, kGoldBright, 2.0f);
    DrawModernText("Tour des Sorts & Sortilèges", panelRect.x + 24.0f, panelRect.y + 17.0f, 24.0f, kGoldBright);

    char mageBuf[64];
    std::snprintf(mageBuf, sizeof(mageBuf), "Magiciens : %d", displayedMages);
    const float mageW = MeasureModernText(mageBuf, 17.0f);
    DrawModernText(
        mageBuf,
        panelRect.x + panelRect.width - 74.0f - mageW,
        panelRect.y + 20.0f,
        17.0f,
        displayedMages > 0 ? Color{ 132, 218, 255, 255 } : kTextSecondary
    );

    char resBuf[128];
    std::snprintf(resBuf, sizeof(resBuf), "Or %d | Bois %d | Pierre %d | Nourr. %d", gold, wood, stone, food);
    const float resW = MeasureModernText(resBuf, 13.0f);
    DrawModernText(
        resBuf,
        panelRect.x + panelRect.width - 74.0f - resW,
        panelRect.y + 70.0f,
        13.0f,
        kTextSecondary
    );
    DrawLineEx(
        Vector2{ panelRect.x + 22.0f, panelRect.y + 54.0f },
        Vector2{ panelRect.x + panelRect.width - 22.0f, panelRect.y + 54.0f },
        1.5f,
        kGoldMuted
    );

    const Rectangle closeBtn = GetCloseButtonRect(panelRect);
    const bool hoverClose = CheckCollisionPointRec(mousePos, closeBtn);
    DrawRectangleRounded(
        closeBtn,
        0.25f,
        8,
        hoverClose ? Color{ 235, 68, 68, 255 } : Color{ 168, 52, 52, 250 }
    );
    DrawRectangleRoundedLinesEx(closeBtn, 0.25f, 8, 1.5f, kGoldBright);
    DrawModernText("X", closeBtn.x + 11.0f, closeBtn.y + 8.0f, 18.0f, WHITE);

    // --- ONGLETS DE FILTRE ---
    for (std::size_t t = 0; t < kFilterTabs.size(); ++t) {
        const Rectangle tabRect = GetFilterTabRect(panelRect, t);
        const bool active = (gActiveFilter == kFilterTabs[t].filter);
        const bool hover = CheckCollisionPointRec(mousePos, tabRect) && CheckCollisionPointRec(mousePos, panelRect);
        const Color tabBg = active ? kGoldBright : (hover ? Color{ 78, 95, 128, 255 } : kCardTop);
        const Color tabText = active ? Color{ 22, 28, 40, 255 } : (hover ? kGoldBright : kTextSecondary);
        DrawRectangleRounded(tabRect, 0.35f, 8, tabBg);
        DrawRectangleRoundedLinesEx(tabRect, 0.35f, 8, active ? 1.5f : 1.0f, active ? WHITE : kGoldMuted);
        const float labelW = MeasureModernText(kFilterTabs[t].label, 13.0f);
        DrawModernText(kFilterTabs[t].label, tabRect.x + (tabRect.width - labelW) * 0.5f, tabRect.y + 8.0f, 13.0f, tabText);
    }

    const Rectangle lastTab = GetFilterTabRect(panelRect, kFilterTabs.size() - 1);
    char countBuf[64];
    std::snprintf(countBuf, sizeof(countBuf), "(%zu sorts - Touches 1-4)", visibleSpells.size());
    DrawModernText(countBuf, lastTab.x + lastTab.width + 14.0f, lastTab.y + 8.0f, 12.0f, kTextSecondary);

    // --- GRILLE DES SORTS ---
    const Rectangle gridClipRect = {
        panelRect.x + 14.0f,
        panelRect.y + 102.0f,
        panelRect.width - 36.0f,
        panelRect.height - 114.0f
    };
    BeginScissorMode(
        static_cast<int>(gridClipRect.x),
        static_cast<int>(gridClipRect.y),
        static_cast<int>(gridClipRect.width),
        static_cast<int>(gridClipRect.height)
    );

    for (std::size_t i = 0; i < visibleSpells.size(); ++i) {
        const Rectangle cardRect = GetCardRect(layout, i);
        if (cardRect.y + cardRect.height < gridClipRect.y || cardRect.y > gridClipRect.y + gridClipRect.height) {
            continue;
        }
        const SpellInfo& spell = visibleSpells[i];
        const float spellDamage = SpellBalance::GetDamage(spell.type);
        const bool hasDamage = (spellDamage > 0.0f);
        const bool ready = spellSystem.IsReady(spell.type);
        const float cdLeft = spellSystem.GetRemainingCooldown(spell.type);
        const bool affordable = spellSystem.CanAfford(spell.type, gold, stone, wood, food);
        const bool canCast = (displayedMages > 0) && ready && affordable;
        const bool hoverCard = CheckCollisionPointRec(mousePos, cardRect) && CheckCollisionPointRec(mousePos, gridClipRect);
        const bool isSelected = (selectedSpell == spell.type);

        DrawElevatedCard(
            cardRect,
            0.08f,
            10,
            hoverCard ? kCardHoverTop : kCardTop,
            hoverCard ? kCardHoverBottom : kCardBottom,
            (isSelected || hoverCard) ? kGoldBright : kBorderSubtle,
            isSelected ? 2.4f : (hoverCard ? 2.0f : 1.2f)
        );

        const Rectangle iconRect = GetIconRect(cardRect);
        DrawRectangleRounded(iconRect, 0.22f, 8, Color{ 28, 36, 52, 240 });
        renderer.DrawIcon(spell.type, iconRect);
        DrawRectangleRoundedLinesEx(iconRect, 0.22f, 8, 1.2f, (isSelected || hoverCard) ? kGoldBright : kGoldMuted);

        const float textLeft = iconRect.x + 56.0f;
        DrawModernText(spell.name.c_str(), textLeft, iconRect.y + 1.0f, 13.5f, kGoldBright);

        char cdHeaderBuf[64];
        if (ready) {
            std::snprintf(cdHeaderBuf, sizeof(cdHeaderBuf), "CD : %.0fs", spell.cooldown);
        } else {
            std::snprintf(cdHeaderBuf, sizeof(cdHeaderBuf), "Recharge : %.1fs", cdLeft);
        }
        DrawModernText(cdHeaderBuf, textLeft, iconRect.y + 19.0f, 11.0f, ready ? Color{ 132, 218, 255, 255 } : ORANGE);
        DrawModernText(GetCategoryBadgeLabel(spell.type), textLeft, iconRect.y + 34.0f, 10.5f, GetCategoryBadgeColor(spell.type));

        if (!ready && spell.cooldown > 0.0f) {
            const float ratio = std::clamp(1.0f - (cdLeft / spell.cooldown), 0.0f, 1.0f);
            const Rectangle cdBarBg = { cardRect.x + 12.0f, cardRect.y + 62.0f, cardRect.width - 24.0f, 4.0f };
            const Rectangle cdBarFill = { cdBarBg.x, cdBarBg.y, cdBarBg.width * ratio, cdBarBg.height };
            DrawRectangleRounded(cdBarBg, 0.5f, 4, Color{ 32, 40, 56, 235 });
            DrawRectangleRounded(cdBarFill, 0.5f, 4, ORANGE);
        }

        const float sepY = cardRect.y + cardRect.height - 112.0f;
        const float dmgY = sepY - 17.0f;
        const float descBottomLimit = hasDamage ? (dmgY - 4.0f) : (sepY - 6.0f);
        const float maxDescHeight = std::max(0.0f, descBottomLimit - (cardRect.y + 72.0f));

        const std::vector<std::string> lines = WrapTextToWidth(spell.description, 11.0f, cardRect.width - 24.0f);
        float descY = cardRect.y + 72.0f;
        for (const std::string& line : lines) {
            if ((descY - (cardRect.y + 72.0f)) + 13.5f > maxDescHeight) {
                break;
            }
            DrawModernText(line.c_str(), cardRect.x + 12.0f, descY, 11.0f, kTextSecondary);
            descY += 13.5f;
        }

        if (hasDamage) {
            char dmgBuf[64];
            std::snprintf(dmgBuf, sizeof(dmgBuf), "Dégâts : %.0f", spellDamage);
            DrawModernText(dmgBuf, cardRect.x + 12.0f, dmgY, 11.5f, kDamageColor);
        }

        DrawLineEx(
            Vector2{ cardRect.x + 12.0f, sepY },
            Vector2{ cardRect.x + cardRect.width - 12.0f, sepY },
            1.0f,
            Fade(kBorderSubtle, 0.75f)
        );

        float costY = sepY + 8.0f;
        auto drawCostRow = [&](int amount, int playerAmount, const char* label, Color okColor) {
            if (amount <= 0) return;
            const bool enough = playerAmount >= amount;
            const Rectangle dotRect = { cardRect.x + 14.0f, costY + 3.0f, 7.0f, 7.0f };
            DrawRectangleRounded(dotRect, 0.4f, 4, enough ? okColor : kCostMissing);
            char costBuf[64];
            std::snprintf(costBuf, sizeof(costBuf), "%s : %d", label, amount);
            DrawModernText(costBuf, cardRect.x + 27.0f, costY, 11.5f, enough ? okColor : kCostMissing);
            costY += 14.0f;
        };

        drawCostRow(spell.cost.wood, wood, "Bois", kWoodOk);
        drawCostRow(spell.cost.stone, stone, "Pierre", kStoneOk);
        drawCostRow(spell.cost.gold, gold, "Or", kGoldOk);
        drawCostRow(spell.cost.food, food, "Nourr.", kFoodOk);

        const Rectangle actionBtn = GetActionButtonRect(cardRect);
        const bool hoverBtn = CheckCollisionPointRec(mousePos, actionBtn) && hoverCard;
        if (!canCast) {
            const bool onlyCooldown = (displayedMages > 0) && affordable && !ready;
            DrawRectangleRounded(actionBtn, 0.25f, 8, onlyCooldown ? kBtnCooldownBg : kBtnDisabledBg);
            DrawRectangleRoundedLinesEx(actionBtn, 0.25f, 8, 1.0f, onlyCooldown ? kBtnCooldownBorder : kBtnDisabledBorder);
            char btnBuf[64];
            if (displayedMages <= 0) {
                std::snprintf(btnBuf, sizeof(btnBuf), "Magicien requis");
            } else if (!ready) {
                std::snprintf(btnBuf, sizeof(btnBuf), "Recharge %.1fs", cdLeft);
            } else {
                std::snprintf(btnBuf, sizeof(btnBuf), "Ressources insuffisantes");
            }
            const float lw = MeasureModernText(btnBuf, 12.0f);
            DrawModernText(btnBuf, actionBtn.x + (actionBtn.width - lw) * 0.5f, actionBtn.y + 8.5f, 12.0f, onlyCooldown ? ORANGE : kTextSecondary);
        } else {
            DrawRectangleRounded(actionBtn, 0.25f, 8, hoverBtn ? kBtnReadyHoverTop : kBtnReadyTop);
            DrawRectangleRoundedLinesEx(actionBtn, 0.25f, 8, 1.2f, Fade(WHITE, 0.5f));
            const char* label = "Lancer";
            const float lw = MeasureModernText(label, 12.5f);
            DrawModernText(label, actionBtn.x + (actionBtn.width - lw) * 0.5f, actionBtn.y + 8.0f, 12.5f, WHITE);
        }
    }

    EndScissorMode();

    // --- BARRE DE DÉFILEMENT ---
    if (maxScroll > 0.0f) {
        const Rectangle trackRect = GetScrollbarTrackRect(panelRect);
        const float ratio = trackRect.height / (trackRect.height + maxScroll);
        const float thumbH = std::max(30.0f, trackRect.height * ratio);
        const float thumbY = trackRect.y + (scrollY / maxScroll) * (trackRect.height - thumbH);
        const Rectangle thumbRect = { trackRect.x, thumbY, trackRect.width, thumbH };
        DrawRectangleRounded(trackRect, 0.5f, 6, Color{ 62, 74, 98, 220 });
        DrawRectangleRounded(thumbRect, 0.5f, 6, gDraggingScrollbar ? WHITE : kGoldBright);
    }
}

void SpellInterfaceManager::Draw(
    Vector2 mouse,
    const SpellSystem& spell_system,
    int gold,
    int stone,
    int wood,
    int food
) {
    DrawWorldEffects(mouse, spell_system, selectedSpell != SpellType::COUNT);
    DrawUI(mouse, spell_system, gold, stone, wood, food);
}