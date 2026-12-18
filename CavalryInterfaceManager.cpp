//
// Created by pmboulnois on 04/12/2026.
//
#include "CavalryInterfaceManager.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include "raylib.h"
namespace {
static const Color kOverlayBg         = { 9, 11, 15, 232 };
static const Color kHeaderGlowCol     = { 212, 134, 42, 42 };
static const Color kHeaderTitleCol    = { 246, 184, 82, 255 };
static const Color kHeaderSubCol      = { 170, 158, 178, 255 };
static const Color kHeaderLineCol     = { 192, 126, 46, 235 };
static const Color kHudBadgeBg        = { 28, 22, 30, 245 };
static const Color kHudBadgeBorder    = { 156, 108, 46, 225 };
static const Color kFeedbackBg        = { 54, 36, 22, 248 };
static const Color kFeedbackBorder    = { 246, 184, 82, 255 };
static const Color kCloseBtnBg        = { 154, 36, 36, 255 };
static const Color kCloseBtnHover     = { 214, 56, 56, 255 };
static const Color kCloseBtnBorder    = { 246, 184, 82, 255 };
static const Color kRallyBtnBg        = { 54, 40, 32, 245 };
static const Color kRallyBtnActiveBg  = { 168, 96, 32, 255 };
static const Color kRallyBtnBorder    = { 226, 156, 68, 240 };
static const Color kCardTopGrad       = { 44, 35, 46, 252 };
static const Color kCardBotGrad       = { 25, 21, 28, 252 };
static const Color kCardHoverTopGrad  = { 58, 46, 60, 255 };
static const Color kCardHoverBotGrad  = { 34, 28, 38, 255 };
static const Color kOuterBorder       = { 106, 84, 92, 235 };
static const Color kOuterBorderHover  = { 248, 188, 88, 255 };
static const Color kCardBorderHover   = { 248, 188, 88, 255 };
static const Color kInnerBorder       = { 168, 118, 52, 115 };
static const Color kFlashGoldCol      = { 255, 214, 120, 210 };
static const Color kCardTitleCol      = { 248, 192, 96, 255 };
static const Color kDescTextCol       = { 208, 204, 216, 255 };
static const Color kSubTextCol        = { 168, 160, 178, 255 };
static const Color kRoleBadgeBg       = { 72, 46, 28, 245 };
static const Color kRoleBadgeBorder   = { 218, 146, 58, 230 };
static const Color kRoleBadgeText     = { 252, 208, 130, 255 };
static const Color kCanRecruitCol     = { 245, 196, 96, 255 };
static const Color kCannotRecruitCol  = { 235, 84, 92, 255 };
static const Color kStatStripBg       = { 20, 17, 23, 248 };
static const Color kStatStripBorder   = { 126, 90, 52, 215 };
static const Color kStatTextCol       = { 238, 206, 156, 255 };
static const Color kMeterTrackBg      = { 46, 40, 52, 255 };
static const Color kChargeBarCol      = { 236, 134, 46, 255 };
static const Color kPierceBarCol      = { 138, 178, 226, 255 };
static const Color kCostWoodCol       = { 222, 164, 96, 255 };
static const Color kCostStoneCol      = { 214, 218, 228, 255 };
static const Color kCostGoldCol       = { 250, 202, 84, 255 };
static const Color kCostFoodCol       = { 242, 138, 96, 255 };
static const Color kCostMissingCol    = { 238, 76, 86, 255 };
static const Color kBtnReadyTop       = { 206, 124, 40, 255 };
static const Color kBtnReadyBot       = { 146, 78, 24, 255 };
static const Color kBtnReadyHoverTop  = { 240, 152, 54, 255 };
static const Color kBtnReadyHoverBot  = { 176, 98, 30, 255 };
static const Color kBtnReadyBorder    = { 255, 206, 118, 255 };
static const Color kBtnDisabledTop    = { 62, 57, 70, 240 };
static const Color kBtnDisabledBot    = { 42, 39, 48, 240 };
static const Color kBtnDisabledBorder = { 108, 102, 118, 220 };
float EaseOutCubic(float t) {
    const float clamped = std::clamp(t, 0.0f, 1.0f);
    const float inv = 1.0f - clamped;
    return 1.0f - (inv * inv * inv);
}
const char* GetIconFileName(CavalryUnitType type) {
    switch (type) {
        case CavalryUnitType::ECLAIREUR_MONTE:         return "eclaireur_monte.png";
        case CavalryUnitType::CAVALIER_LEGER:          return "cavalier_leger.png";
        case CavalryUnitType::CHEVALIER_CHARGE:        return "chevalier_charge.png";
        case CavalryUnitType::CUIRASSIER:              return "cuirassier.png";
        case CavalryUnitType::CHEVAUCHEUR_SANG_CHAOS:  return "chevaucheur_sang_chaos.png";
        case CavalryUnitType::PILLARDEUR_MONTE_CHAOS: return "pillard_monte_chaos.png";
        case CavalryUnitType::CHEVALIER_CARNAGE_CHAOS: return "chevalier_carnage_chaos.png";
        case CavalryUnitType::JUGGERNAUT_CHAOS:        return "juggernaut_chaos.png";
        default:                                       return nullptr;
    }
}
const char* GetRoleTag(CavalryUnitType type) {
    const auto& info = CavalryUnitDatabase::GetInfo(type);
    if (!info.badge.empty()) {
        return info.badge.c_str();
    }
    switch (type) {
        case CavalryUnitType::ECLAIREUR_MONTE:
        case CavalryUnitType::CHEVAUCHEUR_SANG_CHAOS:   return "RAPIDE";
        case CavalryUnitType::CAVALIER_LEGER:
        case CavalryUnitType::PILLARDEUR_MONTE_CHAOS:  return "HARCELEUR";
        case CavalryUnitType::CHEVALIER_CHARGE:
        case CavalryUnitType::CHEVALIER_CARNAGE_CHAOS: return "CHOC LOURD";
        case CavalryUnitType::CUIRASSIER:
        case CavalryUnitType::JUGGERNAUT_CHAOS:        return "PERCE-ARMURE";
        default:                                       return "CAVALERIE";
    }
}
void GetClassBannerColors(CavalryUnitType type, Color& topCol, Color& botCol) {
    switch (type) {
        case CavalryUnitType::ECLAIREUR_MONTE:
            topCol = Color{ 196, 142, 52, 255 };
            botCol = Color{ 112, 74, 26, 255 };
            break;
        case CavalryUnitType::CAVALIER_LEGER:
            topCol = Color{ 186, 92, 52, 255 };
            botCol = Color{ 104, 46, 28, 255 };
            break;
        case CavalryUnitType::CHEVALIER_CHARGE:
            topCol = Color{ 158, 48, 52, 255 };
            botCol = Color{ 82, 24, 30, 255 };
            break;
        case CavalryUnitType::CUIRASSIER:
            topCol = Color{ 98, 114, 142, 255 };
            botCol = Color{ 52, 62, 82, 255 };
            break;
        case CavalryUnitType::CHEVAUCHEUR_SANG_CHAOS:
            topCol = Color{ 176, 46, 145, 255 };
            botCol = Color{ 88, 20, 76, 255 };
            break;
        case CavalryUnitType::PILLARDEUR_MONTE_CHAOS:
            topCol = Color{ 198, 42, 78, 255 };
            botCol = Color{ 102, 20, 44, 255 };
            break;
        case CavalryUnitType::CHEVALIER_CARNAGE_CHAOS:
            topCol = Color{ 214, 34, 48, 255 };
            botCol = Color{ 108, 14, 24, 255 };
            break;
        case CavalryUnitType::JUGGERNAUT_CHAOS:
            topCol = Color{ 124, 48, 178, 255 };
            botCol = Color{ 58, 20, 92, 255 };
            break;
        default:
            topCol = Color{ 118, 96, 112, 255 };
            botCol = Color{ 64, 52, 64, 255 };
            break;
    }
}
std::string BuildMissingCostSummary(const CavalryUnitCost& cost, int gold, int wood, int stone, int totalFood) {
    std::string parts;
    auto appendMissing = [&](const char* label, int need, int have) {
        if (need > have) {
            const int diff = need - have;
            if (!parts.empty()) parts += ", ";
            parts += TextFormat("%s -%d", label, diff);
        }
    };
    appendMissing("Or", cost.gold, gold);
    appendMissing("Bois", cost.wood, wood);
    appendMissing("Pierre", cost.stone, stone);
    appendMissing("Nourr.", cost.food, totalFood);
    return parts.empty() ? "Pret a recruter" : ("Manque " + parts);
}
} // namespace
CavalryInterfaceManager::CavalryInterfaceManager(int screenWidth, int screenHeight)
    : screenWidth_(screenWidth), screenHeight_(screenHeight) {}
CavalryInterfaceManager::~CavalryInterfaceManager() {
    UnloadIcons();
    UnloadCustomFont();
}
void CavalryInterfaceManager::SetScreenSize(int width, int height) {
    screenWidth_ = std::max(640, width);
    screenHeight_ = std::max(480, height);
}
bool CavalryInterfaceManager::LoadCustomFont(const std::string& fontPath, int baseFontSize) {
    UnloadCustomFont();
    if (!FileExists(fontPath.c_str())) {
        return false;
    }
    int codepoints[224];
    int count = 0;
    for (int cp = 32; cp <= 126; ++cp) {
        codepoints[count++] = cp;
    }
    for (int cp = 160; cp <= 255; ++cp) {
        codepoints[count++] = cp;
    }
    customFont_ = LoadFontEx(fontPath.c_str(), baseFontSize, codepoints, count);
    if (customFont_.texture.id != 0) {
        SetTextureFilter(customFont_.texture, TEXTURE_FILTER_BILINEAR);
        hasCustomFont_ = true;
        return true;
    }
    return false;
}
void CavalryInterfaceManager::UnloadCustomFont() {
    if (hasCustomFont_ && customFont_.texture.id != 0) {
        UnloadFont(customFont_);
        customFont_ = Font{};
    }
    hasCustomFont_ = false;
}
void CavalryInterfaceManager::LoadIcons(const std::string& folderPath) {
    UnloadIcons();
    std::string folder = folderPath;
    if (!folder.empty() && folder.back() != '/' && folder.back() != '\\') {
        folder += '/';
    }
    for (size_t i = 0; i < static_cast<size_t>(CavalryUnitType::COUNT); ++i) {
        const auto type = static_cast<CavalryUnitType>(i);
        const char* file = GetIconFileName(type);
        if (!file) continue;
        const std::string fullPath = folder + file;
        if (FileExists(fullPath.c_str())) {
            icons_[i] = LoadTexture(fullPath.c_str());
            SetTextureFilter(icons_[i], TEXTURE_FILTER_BILINEAR);
        } else {
            icons_[i] = Texture2D{};
        }
    }
    iconsLoaded_ = true;
}
void CavalryInterfaceManager::UnloadIcons() {
    if (!iconsLoaded_) return;
    for (Texture2D& tex : icons_) {
        if (tex.id != 0) {
            UnloadTexture(tex);
            tex = Texture2D{};
        }
    }
    iconsLoaded_ = false;
}
void CavalryInterfaceManager::OpenAt(Vector2 buildingPos) {
    buildingPos_ = buildingPos;
    spawnPos_ = { buildingPos.x + 56.0f, buildingPos.y + 22.0f };
    isOpen_ = true;
    pickingRallyPoint_ = false;
    feedbackTimer_ = 0.0f;
    flashTimer_ = 0.0f;
    lastRecruitedIndex_ = -1;
}
void CavalryInterfaceManager::Close() {
    isOpen_ = false;
    pickingRallyPoint_ = false;
    feedbackTimer_ = 0.0f;
}
bool CavalryInterfaceManager::CanAfford(const CavalryUnitCost& cost, int gold, int wood, int stone, int totalFood) {
    return gold >= cost.gold &&
           wood >= cost.wood &&
           stone >= cost.stone &&
           totalFood >= cost.food;
}
void CavalryInterfaceManager::SpawnRecruitEffects(const Rectangle& card, const Rectangle& btn) {
    const float centerX = btn.x + btn.width * 0.5f;
    const float centerY = btn.y + btn.height * 0.5f;
    for (int s = 0; s < 14; ++s) {
        const float angle = (static_cast<float>(s) / 14.0f) * 6.2831853f;
        const float speed = 45.0f + static_cast<float>((s * 19) % 55);
        SparkParticle p;
        p.pos = { centerX, centerY };
        p.vel = { std::cos(angle) * speed, std::sin(angle) * speed - 18.0f };
        p.maxLife = 0.45f + static_cast<float>(s % 4) * 0.08f;
        p.life = p.maxLife;
        p.size = (s % 2 == 0) ? 4.0f : 2.5f;
        sparks_.push_back(p);
    }
    for (int b = 0; b < 6; ++b) {
        SparkParticle p;
        p.pos = { card.x + 30.0f + static_cast<float>(b) * ((card.width - 60.0f) / 5.0f), card.y + 42.0f };
        p.vel = { (static_cast<float>(b) - 2.5f) * 14.0f, -35.0f };
        p.maxLife = 0.4f;
        p.life = p.maxLife;
        p.size = 3.0f;
        sparks_.push_back(p);
    }
}
void CavalryInterfaceManager::TriggerRecruit(int index, int gold, int wood, int stone, int totalFood) {
    const auto units = CavalryUnitDatabase::GetUnitsForFaction(activeFaction_);
    if (index < 0 || index >= static_cast<int>(units.size())) return;
    const auto& info = units[index];
    const float eased = EaseOutCubic(openAnim_);
    const float animOffsetY = (1.0f - eased) * 28.0f;
    const Rectangle card = GetCardRect(index, animOffsetY);
    const Rectangle btn = GetActionButtonRect(card);
    if (CanAfford(info.cost, gold, wood, stone, totalFood)) {
        if (onRecruit_) {
            onRecruit_(info.type, GetRallyPosition());
        }
        ++deployedCount_;
        lastRecruitedIndex_ = index;
        flashTimer_ = 0.26f;
        SpawnRecruitEffects(card, btn);
        feedbackMessage_ = TextFormat("%s recrute ! (Cavalerie active : %d)", info.name.c_str(), deployedCount_);
        feedbackTimer_ = 1.8f;
    } else {
        feedbackMessage_ = TextFormat("%s - %s", info.name.c_str(),
                                      BuildMissingCostSummary(info.cost, gold, wood, stone, totalFood).c_str());
        feedbackTimer_ = 1.6f;
    }
}
Rectangle CavalryInterfaceManager::GetCloseButtonRect() const {
    constexpr float size = 44.0f;
    return {
        static_cast<float>(screenWidth_) - 24.0f - size,
        18.0f,
        size,
        size
    };
}
Rectangle CavalryInterfaceManager::GetRallyButtonRect() const {
    constexpr float w = 178.0f;
    constexpr float h = 34.0f;
    return {
        static_cast<float>(screenWidth_) - 24.0f - 44.0f - 12.0f - w,
        23.0f,
        w,
        h
    };
}
Rectangle CavalryInterfaceManager::GetCardRect(int index, float animOffsetY) const {
    constexpr int cols = 4;
    constexpr float marginX = 24.0f;
    const float startY = 88.0f + animOffsetY;
    constexpr float gapX = 18.0f;
    constexpr float gapY = 18.0f;
    constexpr float cardH = 412.0f;
    const float usableW = static_cast<float>(screenWidth_) - marginX * 2.0f - gapX * (cols - 1);
    const float cardW = usableW / static_cast<float>(cols);
    const int col = index % cols;
    const int row = index / cols;
    return {
        marginX + static_cast<float>(col) * (cardW + gapX),
        startY + static_cast<float>(row) * (cardH + gapY),
        cardW,
        cardH
    };
}
Rectangle CavalryInterfaceManager::GetActionButtonRect(const Rectangle& card) {
    constexpr float padX = 14.0f;
    constexpr float btnH = 42.0f;
    return {
        card.x + padX,
        card.y + card.height - btnH - 14.0f,
        card.width - padX * 2.0f,
        btnH
    };
}
void CavalryInterfaceManager::DrawTextExSafe(const char* text, Vector2 pos, float fontSize, float spacing, Color color) const {
    if (!text) return;
    if (hasCustomFont_) {
        DrawTextEx(customFont_, text, pos, fontSize, spacing, color);
    } else {
        DrawText(text, static_cast<int>(pos.x), static_cast<int>(pos.y), static_cast<int>(fontSize), color);
    }
}
void CavalryInterfaceManager::DrawCenteredTextSafe(const char* text, Rectangle box, float fontSize, Color color) const {
    if (!text) return;
    constexpr float spacing = 1.0f;
    Vector2 sizeVec;
    if (hasCustomFont_) {
        sizeVec = MeasureTextEx(customFont_, text, fontSize, spacing);
    } else {
        sizeVec = { static_cast<float>(MeasureText(text, static_cast<int>(fontSize))), fontSize };
    }
    const Vector2 pos = {
        box.x + (box.width - sizeVec.x) * 0.5f,
        box.y + (box.height - sizeVec.y) * 0.5f
    };
    DrawTextExSafe(text, pos, fontSize, spacing, color);
}
void CavalryInterfaceManager::DrawWrappedDescriptionSafe(const std::string& text, float x, float y, float maxWidth, float fontSize, Color color) const {
    std::string remaining = text;
    int lineIndex = 0;
    const float lineHeight = fontSize + 4.0f;
    constexpr float spacing = 1.0f;
    while (!remaining.empty() && lineIndex < 3) {
        size_t bestEnd = remaining.size();
        for (size_t i = 1; i <= remaining.size(); ++i) {
            if (i < remaining.size() && remaining[i] != ' ') continue;
            const std::string candidate = remaining.substr(0, i);
            const float w = hasCustomFont_
                ? MeasureTextEx(customFont_, candidate.c_str(), fontSize, spacing).x
                : static_cast<float>(MeasureText(candidate.c_str(), static_cast<int>(fontSize)));
            if (w <= maxWidth) {
                bestEnd = i;
            } else {
                break;
            }
        }
        const std::string line = remaining.substr(0, bestEnd);
        DrawTextExSafe(line.c_str(), { x, y + static_cast<float>(lineIndex) * lineHeight }, fontSize, spacing, color);
        remaining.erase(0, bestEnd);
        while (!remaining.empty() && remaining.front() == ' ') {
            remaining.erase(0, 1);
        }
        ++lineIndex;
    }
}
void CavalryInterfaceManager::Update(float dt) {
    constexpr float targetOpen = 1.0f;
    constexpr float targetClosed = 0.0f;
    const float target = isOpen_ ? targetOpen : targetClosed;
    constexpr float animSpeed = 7.5f;
    if (openAnim_ < target) {
        openAnim_ = std::min(target, openAnim_ + dt * animSpeed);
    } else if (openAnim_ > target) {
        openAnim_ = std::max(target, openAnim_ - dt * animSpeed);
    }
    if (feedbackTimer_ > 0.0f) {
        feedbackTimer_ = std::max(0.0f, feedbackTimer_ - dt);
    }
    if (flashTimer_ > 0.0f) {
        flashTimer_ = std::max(0.0f, flashTimer_ - dt);
        if (flashTimer_ == 0.0f) {
            lastRecruitedIndex_ = -1;
        }
    }
    for (auto& p : sparks_) {
        if (p.life > 0.0f) {
            p.life = std::max(0.0f, p.life - dt);
            p.pos.x += p.vel.x * dt;
            p.pos.y += p.vel.y * dt;
            p.vel.y += 120.0f * dt;
        }
    }
    sparks_.erase(
        std::remove_if(sparks_.begin(), sparks_.end(), [](const SparkParticle& p) { return p.life <= 0.0f; }),
        sparks_.end()
    );
}
bool CavalryInterfaceManager::HandleInput(Vector2 mouse, const int& gold, const int& wood, const int& stone, const int& totalFood) {
    if (pickingRallyPoint_) {
        if (IsKeyPressed(KEY_ESCAPE)) {
            pickingRallyPoint_ = false;
            isOpen_ = true;
            return true;
        }
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            rallyPos_ = mouse;
            hasCustomRally_ = true;
            pickingRallyPoint_ = false;
            isOpen_ = true;
            if (onRallyPoint_) {
                onRallyPoint_(rallyPos_);
            }
            feedbackMessage_ = TextFormat("Point de ralliement defini (%.0f, %.0f)", rallyPos_.x, rallyPos_.y);
            feedbackTimer_ = 1.8f;
            return true;
        }
        return true;
    }
    if (!isOpen_) return false;
    if (IsKeyPressed(KEY_ESCAPE)) {
        Close();
        return true;
    }
    const auto units = CavalryUnitDatabase::GetUnitsForFaction(activeFaction_);
    const int unitCount = static_cast<int>(units.size());
    constexpr int numKeys[4] = { KEY_ONE, KEY_TWO, KEY_THREE, KEY_FOUR };
    for (int k = 0; k < std::min(4, unitCount); ++k) {
        if (IsKeyPressed(numKeys[k])) {
            TriggerRecruit(k, gold, wood, stone, totalFood);
            return true;
        }
    }
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        return true;
    }
    if (CheckCollisionPointRec(mouse, GetCloseButtonRect())) {
        Close();
        return true;
    }
    if (CheckCollisionPointRec(mouse, GetRallyButtonRect())) {
        pickingRallyPoint_ = true;
        isOpen_ = false;
        return true;
    }
    const float eased = EaseOutCubic(openAnim_);
    const float animOffsetY = (1.0f - eased) * 28.0f;
    for (int i = 0; i < unitCount; ++i) {
        const Rectangle card = GetCardRect(i, animOffsetY);
        const Rectangle btn = GetActionButtonRect(card);
        if (CheckCollisionPointRec(mouse, btn)) {
            TriggerRecruit(i, gold, wood, stone, totalFood);
            return true;
        }
    }
    return true;
}
void CavalryInterfaceManager::DrawHoverTooltip(Vector2 mouse, const CavalryUnitInfo& info, bool affordable) const {
    constexpr float boxW = 246.0f;
    constexpr float boxH = 108.0f;
    float x = mouse.x + 18.0f;
    float y = mouse.y + 18.0f;
    if (x + boxW > static_cast<float>(screenWidth_) - 16.0f) {
        x = mouse.x - boxW - 18.0f;
    }
    if (y + boxH > static_cast<float>(screenHeight_) - 16.0f) {
        y = mouse.y - boxH - 18.0f;
    }
    const Rectangle tip = { x, y, boxW, boxH };
    DrawRectangleRounded({ tip.x + 3.0f, tip.y + 4.0f, tip.width, tip.height }, 0.1f, 6, Color{ 0, 0, 0, 145 });
    DrawRectangleGradientV(
        static_cast<int>(tip.x), static_cast<int>(tip.y),
        static_cast<int>(tip.width), static_cast<int>(tip.height),
        Color{ 36, 28, 38, 250 }, Color{ 20, 16, 22, 250 }
    );
    DrawRectangleRoundedLinesEx(tip, 0.1f, 6, 1.5f, kHeaderTitleCol);
    const float chargeImpact = static_cast<float>(info.stats.damage) * info.stats.chargeBonus;
    DrawTextExSafe(info.name.c_str(), { tip.x + 12.0f, tip.y + 10.0f }, 15.0f, 1.0f, kCardTitleCol);
    DrawTextExSafe(TextFormat("Degats de charge : %.0f", chargeImpact), { tip.x + 12.0f, tip.y + 32.0f }, 12.0f, 1.0f, kChargeBarCol);
    DrawTextExSafe(TextFormat("Portee : %.0f px  |  Cadence : %.2fs", info.stats.attackRange, info.stats.attackCooldown),
                   { tip.x + 12.0f, tip.y + 52.0f }, 12.0f, 1.0f, kDescTextCol);
    DrawTextExSafe(TextFormat("Penetration armure : %.0f%%", info.stats.armorPenetration * 100.0f),
                   { tip.x + 12.0f, tip.y + 70.0f }, 12.0f, 1.0f, kPierceBarCol);
    DrawTextExSafe(affordable ? "Statut : Pret au recrutement" : "Statut : Ressources manquantes",
                   { tip.x + 12.0f, tip.y + 88.0f }, 11.0f, 1.0f, affordable ? kCanRecruitCol : kCannotRecruitCol);
}
void CavalryInterfaceManager::Draw(Vector2 mouse, const int& gold, const int& wood, const int& stone, const int& totalFood) const {
    if (!IsOpen()) return;
    const float eased = EaseOutCubic(openAnim_);
    const float alphaScale = eased;
    const float animOffsetY = (1.0f - eased) * 28.0f;
    auto applyAlpha = [&](Color c) -> Color {
        Color out = c;
        out.a = static_cast<unsigned char>(std::clamp(static_cast<float>(c.a) * alphaScale, 0.0f, 255.0f));
        return out;
    };
    DrawRectangle(0, 0, screenWidth_, screenHeight_, applyAlpha(kOverlayBg));
    DrawRectangleGradientV(0, 0, screenWidth_, 78, applyAlpha(kHeaderGlowCol), Color{ 0, 0, 0, 0 });
    const char* titleText = (activeFaction_ == CavalryFaction::CHAOS)
        ? "Ecurie du Chaos - Cavalerie"
        : "Ecurie & Cavalerie";
    DrawTextExSafe(titleText, { 24.0f, 16.0f }, 28.0f, 1.0f, applyAlpha(kHeaderTitleCol));
    DrawTextExSafe(
        TextFormat("Cavalerie deployee : %d  |  [1-4] Recruter  |  [Echap] Fermer", deployedCount_),
        { 26.0f, 48.0f }, 12.0f, 1.0f, applyAlpha(kHeaderSubCol)
    );
    const Rectangle rallyBtn = GetRallyButtonRect();
    const bool rallyHover = CheckCollisionPointRec(mouse, rallyBtn);
    DrawRectangleRounded(rallyBtn, 0.22f, 6, applyAlpha(rallyHover ? kRallyBtnActiveBg : kRallyBtnBg));
    DrawRectangleRoundedLinesEx(rallyBtn, 0.22f, 6, 1.4f, applyAlpha(kRallyBtnBorder));
    DrawCenteredTextSafe("Point de ralliement", rallyBtn, 13.0f, applyAlpha(kCardTitleCol));
    const Rectangle closeBtn = GetCloseButtonRect();
    const bool closeHover = CheckCollisionPointRec(mouse, closeBtn);
    DrawRectangleRounded(closeBtn, 0.2f, 6, applyAlpha(closeHover ? kCloseBtnHover : kCloseBtnBg));
    DrawRectangleRoundedLinesEx(closeBtn, 0.2f, 6, 1.5f, applyAlpha(kCloseBtnBorder));
    DrawCenteredTextSafe("X", closeBtn, 24.0f, applyAlpha(RAYWHITE));
    DrawLineEx({ 24.0f, 69.0f }, { static_cast<float>(screenWidth_) - 24.0f, 69.0f }, 1.8f, applyAlpha(kHeaderLineCol));
    const char* resText = TextFormat("Or : %d   |   Bois : %d   |   Pierre : %d   |   Nourr. : %d", gold, wood, stone, totalFood);
    constexpr Rectangle resBar = { 24.0f, 76.0f, 540.0f, 26.0f };
    DrawRectangleRounded(resBar, 0.25f, 6, applyAlpha(kHudBadgeBg));
    DrawRectangleRoundedLinesEx(resBar, 0.25f, 6, 1.0f, applyAlpha(kHudBadgeBorder));
    DrawTextExSafe(resText, { resBar.x + 12.0f, resBar.y + 6.0f }, 13.0f, 1.0f, applyAlpha(kStatTextCol));

    const auto units = CavalryUnitDatabase::GetUnitsForFaction(activeFaction_);
    const int hoveredCardIndex = [&]() -> int {
        for (int i = 0; i < static_cast<int>(units.size()); ++i) {
            if (CheckCollisionPointRec(mouse, GetCardRect(i, animOffsetY))) {
                return i;
            }
        }
        return -1;
    }();
    for (int i = 0; i < static_cast<int>(units.size()); ++i) {
        const auto& info = units[i];
        Rectangle card = GetCardRect(i, animOffsetY + 26.0f);
        const bool affordable = CanAfford(info.cost, gold, wood, stone, totalFood);
        const bool cardHover = (i == hoveredCardIndex);
        if (cardHover) {
            card.y -= 4.0f;
        }
        const Rectangle btn = GetActionButtonRect(card);
        const bool btnHover = CheckCollisionPointRec(mouse, btn);
        const bool isFlashing = (i == lastRecruitedIndex_ && flashTimer_ > 0.0f);
        DrawRectangleRounded(
            { card.x + 3.0f, card.y + (cardHover ? 7.0f : 4.0f), card.width, card.height },
            0.06f, 8, applyAlpha(Color{ 0, 0, 0, static_cast<unsigned char>(cardHover ? 140 : 95) })
        );
        DrawRectangleGradientV(
            static_cast<int>(card.x), static_cast<int>(card.y),
            static_cast<int>(card.width), static_cast<int>(card.height),
            applyAlpha(cardHover ? kCardHoverTopGrad : kCardTopGrad),
            applyAlpha(cardHover ? kCardHoverBotGrad : kCardBotGrad)
        );
        DrawRectangleRoundedLinesEx(
            card, 0.06f, 8,
            cardHover ? 2.2f : 1.4f,
            applyAlpha(cardHover ? kOuterBorderHover : kOuterBorder)
        );
        DrawRectangleRoundedLinesEx(
            { card.x + 4.0f, card.y + 4.0f, card.width - 8.0f, card.height - 8.0f },
            0.05f, 8, 1.0f, applyAlpha(kInnerBorder)
        );
        Color bannerTop{}, bannerBot{};
        GetClassBannerColors(info.type, bannerTop, bannerBot);
        const Rectangle banner = { card.x + 12.0f, card.y + 12.0f, card.width - 24.0f, 76.0f };
        DrawRectangleGradientV(
            static_cast<int>(banner.x), static_cast<int>(banner.y),
            static_cast<int>(banner.width), static_cast<int>(banner.height),
            applyAlpha(bannerTop), applyAlpha(bannerBot)
        );
        DrawRectangleRoundedLinesEx(banner, 0.1f, 6, 1.4f, applyAlpha(kCardBorderHover));
        const Rectangle iconBox = { banner.x + 10.0f, banner.y + 10.0f, 56.0f, 56.0f };
        const auto texIdx = static_cast<size_t>(info.type);
        if (texIdx < icons_.size() && icons_[texIdx].id != 0) {
            const auto& tex = icons_[texIdx];
            const Rectangle src = { 0.0f, 0.0f, static_cast<float>(tex.width), static_cast<float>(tex.height) };
            DrawTexturePro(tex, src, iconBox, { 0.0f, 0.0f }, 0.0f, applyAlpha(WHITE));
        } else {
            DrawRectangleRounded(iconBox, 0.16f, 6, applyAlpha(Color{ 24, 18, 24, 190 }));
            const char initial[2] = { info.name.empty() ? '?' : info.name[0], '\0' };
            DrawCenteredTextSafe(initial, iconBox, 26.0f, applyAlpha(RAYWHITE));
        }
        DrawRectangleRoundedLinesEx(iconBox, 0.16f, 6, 1.2f, applyAlpha(kBtnReadyBorder));
        const float textLeft = iconBox.x + iconBox.width + 12.0f;
        DrawTextExSafe(info.name.c_str(), { textLeft, banner.y + 9.0f }, 16.0f, 1.0f, applyAlpha(RAYWHITE));
        DrawTextExSafe(TextFormat("PV %d", info.stats.maxHealth), { textLeft, banner.y + 31.0f }, 12.0f, 1.0f, applyAlpha(kStatTextCol));
        const char* roleTag = GetRoleTag(info.type);
        const float roleW = static_cast<float>(MeasureText(roleTag, 10) + 14);
        const Rectangle roleBadge = { textLeft, banner.y + 50.0f, roleW, 17.0f };
        DrawRectangleRounded(roleBadge, 0.3f, 4, applyAlpha(kRoleBadgeBg));
        DrawRectangleRoundedLinesEx(roleBadge, 0.3f, 4, 1.0f, applyAlpha(kRoleBadgeBorder));
        DrawCenteredTextSafe(roleTag, roleBadge, 10.0f, applyAlpha(kRoleBadgeText));
        DrawWrappedDescriptionSafe(
            info.description,
            card.x + 14.0f,
            banner.y + banner.height + 10.0f,
            card.width - 28.0f,
            12.0f,
            applyAlpha(kDescTextCol)
        );
        const Rectangle statStrip = { card.x + 14.0f, card.y + 162.0f, card.width - 28.0f, 25.0f };
        DrawRectangleRounded(statStrip, 0.2f, 6, applyAlpha(kStatStripBg));
        DrawRectangleRoundedLinesEx(statStrip, 0.2f, 6, 1.0f, applyAlpha(kStatStripBorder));
        DrawTextExSafe(
            TextFormat("ATQ %d  |  Charge x%.2f  |  Vit %.0f",
                       info.stats.damage, info.stats.chargeBonus, info.stats.moveSpeed),
            { statStrip.x + 8.0f, statStrip.y + 6.0f }, 11.0f, 1.0f, applyAlpha(kStatTextCol)
        );
        const float barW = (card.width - 36.0f) * 0.5f;
        const float chargeRatio = std::clamp((info.stats.chargeBonus - 1.0f) / 1.0f, 0.1f, 1.0f);
        const float pierceRatio = std::clamp(info.stats.armorPenetration, 0.05f, 1.0f);
        const Rectangle chargeTrack = { card.x + 14.0f, card.y + 194.0f, barW, 5.0f };
        const Rectangle pierceTrack = { card.x + 22.0f + barW, card.y + 194.0f, barW, 5.0f };
        DrawRectangleRounded(chargeTrack, 0.5f, 4, applyAlpha(kMeterTrackBg));
        DrawRectangleRounded({ chargeTrack.x, chargeTrack.y, chargeTrack.width * chargeRatio, chargeTrack.height }, 0.5f, 4, applyAlpha(kChargeBarCol));
        DrawRectangleRounded(pierceTrack, 0.5f, 4, applyAlpha(kMeterTrackBg));
        DrawRectangleRounded({ pierceTrack.x, pierceTrack.y, pierceTrack.width * pierceRatio, pierceTrack.height }, 0.5f, 4, applyAlpha(kPierceBarCol));
        DrawTextExSafe(TextFormat("Charge x%.2f", info.stats.chargeBonus), { chargeTrack.x, chargeTrack.y + 8.0f }, 10.0f, 1.0f, applyAlpha(kSubTextCol));
        DrawTextExSafe(TextFormat("Pene %.0f%%", info.stats.armorPenetration * 100.0f), { pierceTrack.x, pierceTrack.y + 8.0f }, 10.0f, 1.0f, applyAlpha(kSubTextCol));
        const std::string statusStr = affordable ? "Peut recruter" : BuildMissingCostSummary(info.cost, gold, wood, stone, totalFood);
        DrawTextExSafe(
            statusStr.c_str(),
            { card.x + 14.0f, card.y + 216.0f },
            11.0f, 1.0f,
            applyAlpha(affordable ? kCanRecruitCol : kCannotRecruitCol)
        );
        int costY = static_cast<int>(card.y + 236.0f);
        const float costX = card.x + 14.0f;
        constexpr int lineStep = 18;
        auto drawCostRow = [&](const char* label, int need, int have, Color okCol) {
            if (need <= 0) return;
            const bool ok = have >= need;
            DrawCircle(static_cast<int>(costX) + 5, costY + 6, 4.0f, applyAlpha(ok ? okCol : kCostMissingCol));
            const char* line = (cardHover && ok)
                ? TextFormat("%s : %d  (reste %d)", label, need, have - need)
                : TextFormat("%s : %d", label, need);
            DrawTextExSafe(line, { costX + 14.0f, static_cast<float>(costY) }, 13.0f, 1.0f, applyAlpha(ok ? okCol : kCostMissingCol));
            costY += lineStep;
        };
        drawCostRow("Bois", info.cost.wood, wood, kCostWoodCol);
        drawCostRow("Pierre", info.cost.stone, stone, kCostStoneCol);
        drawCostRow("Or", info.cost.gold, gold, kCostGoldCol);
        drawCostRow("Nourr.", info.cost.food, totalFood, kCostFoodCol);
        const Color btnTop = affordable
            ? (btnHover ? kBtnReadyHoverTop : kBtnReadyTop)
            : kBtnDisabledTop;
        const Color btnBot = affordable
            ? (btnHover ? kBtnReadyHoverBot : kBtnReadyBot)
            : kBtnDisabledBot;
        DrawRectangleGradientV(
            static_cast<int>(btn.x), static_cast<int>(btn.y),
            static_cast<int>(btn.width), static_cast<int>(btn.height),
            applyAlpha(btnTop), applyAlpha(btnBot)
        );
        DrawRectangleRoundedLinesEx(
            btn, 0.2f, 6, 1.6f,
            applyAlpha(affordable ? kBtnReadyBorder : kBtnDisabledBorder)
        );
        const char* label = affordable
            ? TextFormat("Recruter [%d]", i + 1)
            : "Ressources insuffisantes";
        DrawCenteredTextSafe(label, btn, affordable ? 14.0f : 12.0f, applyAlpha(affordable ? RAYWHITE : LIGHTGRAY));
        if (isFlashing) {
            const float flashRatio = flashTimer_ / 0.26f;
            Color flashCol = kFlashGoldCol;
            flashCol.a = static_cast<unsigned char>(160.0f * flashRatio);
            DrawRectangleRounded(card, 0.06f, 8, flashCol);
        }
    }
    for (const auto& p : sparks_) {
        const float ratio = p.life / std::max(0.01f, p.maxLife);
        Color spCol = kBtnReadyBorder;
        spCol.a = static_cast<unsigned char>(255.0f * ratio);
        DrawCircleV(p.pos, p.size * ratio, spCol);
    }
    if (hoveredCardIndex >= 0 && hoveredCardIndex < static_cast<int>(units.size()) && alphaScale > 0.7f) {
        const auto& hInfo = units[hoveredCardIndex];
        DrawHoverTooltip(mouse, hInfo, CanAfford(hInfo.cost, gold, wood, stone, totalFood));
    }
    if (feedbackTimer_ > 0.0f && !feedbackMessage_.empty()) {
        const float msgW = static_cast<float>(MeasureText(feedbackMessage_.c_str(), 14) + 36);
        const Rectangle toast = {
            (static_cast<float>(screenWidth_) - msgW) * 0.5f,
            static_cast<float>(screenHeight_) - 54.0f,
            msgW,
            34.0f
        };
        DrawRectangleRounded(toast, 0.3f, 6, applyAlpha(kFeedbackBg));
        DrawRectangleRoundedLinesEx(toast, 0.3f, 6, 1.5f, applyAlpha(kFeedbackBorder));
        DrawCenteredTextSafe(feedbackMessage_.c_str(), toast, 14.0f, applyAlpha(kHeaderTitleCol));
    }
}
void CavalryInterfaceManager::DrawWorldOverlay(Vector2 mouse) const {
    const Vector2 rally = GetRallyPosition();
    if (hasCustomRally_) {
        DrawCircleLines(static_cast<int>(rally.x), static_cast<int>(rally.y), 14.0f, kHeaderTitleCol);
        DrawCircleV(rally, 4.0f, kHeaderTitleCol);
        DrawLineEx(buildingPos_, rally, 1.5f, Fade(kHeaderTitleCol, 0.65f));
        DrawTextExSafe("Ralliement", { rally.x - 28.0f, rally.y + 16.0f }, 11.0f, 1.0f, kHeaderTitleCol);
    } else if (isOpen_) {
        DrawCircleLines(static_cast<int>(spawnPos_.x), static_cast<int>(spawnPos_.y), 10.0f, Fade(kHeaderTitleCol, 0.75f));
    }
    if (pickingRallyPoint_) {
        DrawCircleV(mouse, 14.0f, Fade(kHeaderTitleCol, 0.35f));
        DrawCircleLines(static_cast<int>(mouse.x), static_cast<int>(mouse.y), 14.0f, kHeaderTitleCol);
        DrawTextExSafe("Clic : placer le point de ralliement  |  [Echap] Annuler",
                       { mouse.x + 18.0f, mouse.y - 10.0f }, 13.0f, 1.0f, kCardTitleCol);
    }
}