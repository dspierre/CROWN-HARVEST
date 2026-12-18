//
// Created by pmboulnois on 04/12/2026.
//
#include "BuildingShop.h"
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <string>
#include <vector>

namespace {
const Color kOverlayBg = Color{ 8, 11, 18, 185 };
const Color kPanelTop = Color{ 23, 29, 42, 250 };
const Color kPanelBottom = Color{ 15, 19, 28, 252 };
const Color kCardTop = Color{ 32, 40, 56, 245 };
const Color kCardBottom = Color{ 22, 28, 40, 248 };
const Color kCardHoverTop = Color{ 42, 53, 74, 250 };
const Color kCardHoverBottom = Color{ 28, 36, 51, 252 };
const Color kBorderSubtle = Color{ 72, 86, 112, 200 };
const Color kGoldBright = Color{ 232, 194, 82, 255 };
const Color kGoldMuted = Color{ 168, 138, 56, 220 };
const Color kTextSecondary = Color{ 165, 175, 192, 255 };
const Color kUniqueBadgeColor = Color{ 120, 210, 255, 255 };
const Color kRoleTextColor = Color{ 245, 215, 120, 255 };
const Color kBtnReadyTop = Color{ 56, 186, 102, 255 };
const Color kBtnReadyHoverTop = Color{ 72, 208, 120, 255 };
const Color kBtnDisabledBg = Color{ 38, 44, 56, 235 };
const Color kBtnDisabledBorder = Color{ 95, 105, 124, 190 };
const Color kCostMissing = Color{ 235, 86, 86, 255 };
const Color kGoldOk = Color{ 240, 198, 75, 255 };
const Color kWoodOk = Color{ 216, 158, 96, 255 };
const Color kStoneOk = Color{ 196, 206, 222, 255 };
const Color kFoodOk = Color{ 82, 218, 122, 255 };
const Color kFavorOk = Color{ 235, 110, 130, 255 };
const Color kAlertBg = Color{ 34, 22, 24, 245 };
const Color kAlertBorder = Color{ 235, 95, 95, 255 };

constexpr int kGridCols = 4;
constexpr int kGridRows = 4;
constexpr float kCardSpacingX = 12.0f;
constexpr float kCardSpacingY = 10.0f;

bool IsChaosOnlyBuilding(BuildingType type) {
    return type == BuildingType::CASERNE_CHAOS || type == BuildingType::ATELIER_SIEGE_CHAOS;
}

int GetChaosFavorCost(BuildingType type) {
    switch (type) {
        case BuildingType::CASERNE_CHAOS:
            return 10;
        case BuildingType::ATELIER_SIEGE_CHAOS:
            return 15;
        case BuildingType::ARCHERIE:
            return 10;
        case BuildingType::ACADEMIE:
            return 20;
        case BuildingType::ECURIE:
            return 15;
        case BuildingType::TOURS_ARCANE:
            return 20;
        case BuildingType::CASERNE:
            return 10;
        default:
            return 0;
    }
}

bool IsRemovedForChaos(BuildingType type) {
    switch (type) {
        case BuildingType::VIGNE:
        case BuildingType::MOULIN:
        case BuildingType::BOULANGERIE:
        case BuildingType::FERME:
        case BuildingType::FABRIQUE_DE_SOIE:
            return true;
        default:
            return false;
    }
}

bool IsUniqueBuilding(BuildingType type, bool nainCampaign) {
    if (nainCampaign && (type == BuildingType::ECURIE || type == BuildingType::PLANTATION_DE_ROSEAUX)) {
        return true;
    }
    return BuildingDatabase::IsUniqueBuilding(type);
}

std::string GetDisplayBuildingName(const BuildingInfo& info, bool nainCampaign, bool chaosFaction) {
    if (nainCampaign) {
        if (info.type == BuildingType::ECURIE) {
            return "Forge des Brise-fer";
        }
        if (info.type == BuildingType::PLANTATION_DE_ROSEAUX) {
            return "Atelier de Siege Nain";
        }
    }
    if (chaosFaction) {
        if (info.type == BuildingType::MARCHE) {
            return "Marché noir";
        }
        if (info.type == BuildingType::ARCHERIE) {
            return "Archerie du Chaos";
        }
        if (info.type == BuildingType::ECURIE) {
            return "Écurie du Chaos";
        }
        if (info.type == BuildingType::CASERNE || info.type == BuildingType::CASERNE_CHAOS) {
            return "Caserne du Chaos";
        }
        if (info.type == BuildingType::ATELIER_SIEGE_CHAOS) {
            return "Atelier de Siège du Chaos";
        }
    }
    return info.name;
}
std::string MakeFallbackTag(const std::string& name) {
    std::string tag;
    for (size_t i = 0; i < name.size() && tag.size() < 2; ++i) {
        unsigned char c = static_cast<unsigned char>(name[i]);
        if (std::isalpha(c)) {
            tag.push_back(static_cast<char>(std::toupper(c)));
        }
    }
    if (tag.empty()) {
        tag = "B";
    }
    return tag;
}

void DrawCardBuildingVisual(
    Rectangle iconRect,
    const BuildingInfo& info,
    const std::string& displayName,
    const Texture2D& localTex
) {
    if (localTex.id != 0 && !info.HasTexture()) {
        BuildingDatabase::SetTexture(info.type, localTex);
    }
    BuildingDatabase::DrawBuildingVisual(info.type, iconRect, 0.22f);
    if (!BuildingDatabase::GetInfo(info.type).HasTexture()) {
        const std::string tag = MakeFallbackTag(displayName);
        constexpr int tagFontSize = 13;
        const int tagW = MeasureText(tag.c_str(), tagFontSize);
        const int tagX = static_cast<int>(iconRect.x + (iconRect.width - static_cast<float>(tagW)) * 0.5f);
        const int tagY = static_cast<int>(iconRect.y + (iconRect.height - static_cast<float>(tagFontSize)) * 0.5f);
        DrawText(tag.c_str(), tagX, tagY, tagFontSize, WHITE);
    }
}

const char* GetStrategicRoleText(BuildingType type, const std::string& fallbackDesc, bool nainCampaign, bool chaosFaction) {
    if (nainCampaign) {
        if (type == BuildingType::ECURIE) {
            return "Role : Debloque les Brise-fer";
        }
        if (type == BuildingType::PLANTATION_DE_ROSEAUX) {
            return "Role : Debloque catapultes et canons";
        }
    }
    if (chaosFaction) {
        if (type == BuildingType::MARCHE) {
            return "Role : Echanges sombres, pactes / Cranes / pillage";
        }
        if (type == BuildingType::ARCHERIE) {
            return "Role : Unites a distance (Traqueur du Neant / Corrompu)";
        }
        if (type == BuildingType::ECURIE) {
            return "Role : Cavalerie / charges (Cavalier du Chaos / Apocalypse)";
        }
        if (type == BuildingType::CASERNE || type == BuildingType::CASERNE_CHAOS) {
            return "Role : Infanterie du Chaos (base & assaut)";
        }
        if (type == BuildingType::ATELIER_SIEGE_CHAOS) {
            return "Role : Debloque les engins de siege du Chaos";
        }
    }
    switch (type) {
        case BuildingType::ECURIE:
            return "Role : Debloque la cavalerie";
        case BuildingType::ARCHERIE:
            return "Role : Debloque les unites a distance";
        case BuildingType::ACADEMIE:
            return "Role : Debloque les recherches techno";
        case BuildingType::FABRIQUE_DE_SOIE:
            return "Role : Production de soie";
        case BuildingType::VIGNE:
            return "Role : Production de vigne / raisin";
        case BuildingType::PLANTATION_DE_ROSEAUX:
            return "Role : Production de roseaux";
        case BuildingType::MOULIN:
            return "Role : Moud le ble (>250) en sacs de farine";
        case BuildingType::BOULANGERIE:
            return "Role : Cuit les sacs de farine en pain";
        default:
            return fallbackDesc.c_str();
    }
}
void DrawShadowedRoundedBox(
    Rectangle rect,
    float roundness,
    int segments,
    Color topCol,
    Color bottomCol,
    Color borderCol,
    float borderThick
) {
    Rectangle shadowRect = { rect.x + 3.0f, rect.y + 5.0f, rect.width, rect.height };
    DrawRectangleRounded(shadowRect, roundness, segments, Color{ 0, 0, 0, 110 });
    DrawRectangleRounded(rect, roundness, segments, topCol);
    Rectangle lowerHalf = { rect.x, rect.y + rect.height * 0.45f, rect.width, rect.height * 0.55f };
    DrawRectangleGradientV(
        static_cast<int>(lowerHalf.x),
        static_cast<int>(lowerHalf.y),
        static_cast<int>(lowerHalf.width),
        static_cast<int>(lowerHalf.height),
        Fade(topCol, 0.0f),
        bottomCol
    );
    DrawRectangleRoundedLinesEx(rect, roundness, segments, borderThick, borderCol);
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
void DrawAlertBanner(const std::string& message, int screenWidth, int screenHeight) {
    if (message.empty()) return;
    constexpr int fontSize = 16;
    const int textWidth = MeasureText(message.c_str(), fontSize);
    const float bannerWidth = std::clamp(static_cast<float>(textWidth) + 44.0f, 320.0f, static_cast<float>(screenWidth) - 40.0f);
    constexpr float bannerHeight = 40.0f;
    const Rectangle banner = {
        (static_cast<float>(screenWidth) - bannerWidth) * 0.5f,
        static_cast<float>(screenHeight) - bannerHeight - 22.0f,
        bannerWidth,
        bannerHeight
    };
    DrawRectangleRounded({ banner.x + 2.0f, banner.y + 4.0f, banner.width, banner.height }, 0.25f, 8, Color{ 0, 0, 0, 140 });
    DrawRectangleRounded(banner, 0.25f, 8, kAlertBg);
    DrawRectangleRoundedLinesEx(banner, 0.25f, 8, 1.8f, kAlertBorder);
    const int centeredX = static_cast<int>(banner.x + (banner.width - static_cast<float>(textWidth)) * 0.5f);
    const int centeredY = static_cast<int>(banner.y + (banner.height - static_cast<float>(fontSize)) * 0.5f);
    DrawText(message.c_str(), centeredX, centeredY, fontSize, WHITE);
}
void ComputeGridMetrics(Rectangle shopPanel, float topOffset, float bottomMargin,
                        float& startX, float& startY, float& cardWidth, float& cardHeight) {
    startX = shopPanel.x + 20.0f;
    startY = shopPanel.y + topOffset;
    const float usableWidth = shopPanel.width - 40.0f - static_cast<float>(kGridCols - 1) * kCardSpacingX;
    const float usableHeight = shopPanel.height - topOffset - bottomMargin - static_cast<float>(kGridRows - 1) * kCardSpacingY;
    cardWidth = usableWidth / static_cast<float>(kGridCols);
    cardHeight = usableHeight / static_cast<float>(kGridRows);
}
    std::vector<BuildingInfo> CollectVisibleBuildings(
        bool millUnlocked,
        bool bakeryUnlocked,
        bool chaosFaction
    ) {
    const auto& allBuildings = BuildingDatabase::GetAllBuildings();
    std::vector<BuildingInfo> visible;
    visible.reserve(allBuildings.size());
    for (const auto& info : allBuildings) {
        if (info.type == BuildingType::COUNT) continue;
        if (info.name.empty()) continue;
        if (info.type == BuildingType::MOULIN && !millUnlocked) continue;
        if (info.type == BuildingType::BOULANGERIE && !bakeryUnlocked) continue;
        if (!chaosFaction && IsChaosOnlyBuilding(info.type)) continue;
        if (chaosFaction && IsRemovedForChaos(info.type)) continue;
        visible.push_back(info);
    }
    return visible;
}
} // namespace
BuildingShop::BuildingShop(int screenWidth, int screenHeight) {
    isOpen = false;
    Resize(screenWidth, screenHeight);
    m_textures.fill(Texture2D{ 0 });
    m_limitReached.fill(false);
    m_millUnlocked = false;
    m_bakeryUnlocked = false;
    m_nainCampaign = false;
    m_chaosFaction = false;
    m_chaosFavor = 0;
    m_alertMessage.clear();
    m_alertTimer = 0.0f;
    m_alertDuration = 2.5f;
}
void BuildingShop::Resize(int screenWidth, int screenHeight) {
    const float panelW = std::min(1040.0f, static_cast<float>(screenWidth) - 40.0f);
    const float panelH = std::min(660.0f, static_cast<float>(screenHeight) - 104.0f);
    panelBounds = {
        (static_cast<float>(screenWidth) - panelW) * 0.5f,
        std::max(88.0f, (static_cast<float>(screenHeight) - panelH) * 0.5f + 8.0f),
        panelW,
        panelH
    };
}
void BuildingShop::SetTexture(BuildingType type, Texture2D texture) {
    const size_t index = static_cast<size_t>(type);
    if (type != BuildingType::COUNT && index < m_textures.size()) {
        m_textures[index] = texture;
        BuildingDatabase::SetTexture(type, texture);
    }
}
void BuildingShop::SetTextures(const std::array<Texture2D, static_cast<size_t>(BuildingType::COUNT)>& textures) {
    m_textures = textures;
    for (size_t i = 0; i < textures.size(); ++i) {
        const auto type = static_cast<BuildingType>(i);
        if (type != BuildingType::COUNT) {
            BuildingDatabase::SetTexture(type, textures[i]);
        }
    }
}
void BuildingShop::SetTextures(
    Texture2D maison,
    Texture2D archerie,
    Texture2D academie,
    Texture2D ecurie,
    Texture2D forge,
    Texture2D marche,
    Texture2D tourDef,
    Texture2D toursArcane,
    Texture2D ferme,
    Texture2D scierie,
    Texture2D carriere,
    Texture2D mine,
    Texture2D fabriqueDeSoie,
    Texture2D vigne,
    Texture2D plantationDeRoseaux
) {
    SetTexture(BuildingType::MAISON, maison);
    SetTexture(BuildingType::ARCHERIE, archerie);
    SetTexture(BuildingType::ACADEMIE, academie);
    SetTexture(BuildingType::ECURIE, ecurie);
    (void)forge;
    SetTexture(BuildingType::MARCHE, marche);
    SetTexture(BuildingType::TOUR_DEFENSE, tourDef);
    SetTexture(BuildingType::TOURS_ARCANE, toursArcane);
    SetTexture(BuildingType::FERME, ferme);
    SetTexture(BuildingType::SCIERIE, scierie);
    SetTexture(BuildingType::CARRIERE, carriere);
    SetTexture(BuildingType::MINE, mine);
    SetTexture(BuildingType::FABRIQUE_DE_SOIE, fabriqueDeSoie);
    SetTexture(BuildingType::VIGNE, vigne);
    SetTexture(BuildingType::PLANTATION_DE_ROSEAUX, plantationDeRoseaux);
}

void BuildingShop::SetUnlockedBuildings(bool millUnlocked, bool bakeryUnlocked) {
    m_millUnlocked = millUnlocked;
    m_bakeryUnlocked = bakeryUnlocked;
}
bool BuildingShop::IsMillUnlocked() const {
    return m_millUnlocked;
}
bool BuildingShop::IsBakeryUnlocked() const {
    return m_bakeryUnlocked;
}
void BuildingShop::SetNainCampaign(bool isNainCampaign) {
    m_nainCampaign = isNainCampaign;
}
bool BuildingShop::IsNainCampaign() const {
    return m_nainCampaign;
}
void BuildingShop::SetChaosFaction(bool isChaosFaction) {
    m_chaosFaction = isChaosFaction;
}
bool BuildingShop::IsChaosFaction() const {
    return m_chaosFaction;
}
void BuildingShop::SetChaosFavor(int favor) {
    m_chaosFavor = std::max(0, favor);
}
int BuildingShop::GetChaosFavor() const {
    return m_chaosFavor;
}
void BuildingShop::SetBuildingLimitReached(const std::array<bool, static_cast<size_t>(BuildingType::COUNT)>& reached) {
    m_limitReached = reached;
}
void BuildingShop::SetBuildingLimitReached(BuildingType type, bool reached) {
    const size_t index = static_cast<size_t>(type);
    if (type != BuildingType::COUNT && index < m_limitReached.size()) {
        m_limitReached[index] = reached;
    }
}
bool BuildingShop::IsBuildingLimitReached(BuildingType type) const {
    const size_t index = static_cast<size_t>(type);
    if (type == BuildingType::COUNT || index >= m_limitReached.size()) return false;
    return m_limitReached[index];
}
void BuildingShop::ShowAlert(const std::string& message, float duration) {
    m_alertMessage = message;
    m_alertDuration = (duration > 0.0f) ? duration : 2.5f;
    m_alertTimer = m_alertDuration;
}
void BuildingShop::ClearAlert() {
    m_alertMessage.clear();
    m_alertTimer = 0.0f;
}
void BuildingShop::UpdateAlert(float dt) {
    if (m_alertTimer > 0.0f) {
        m_alertTimer = std::max(0.0f, m_alertTimer - std::max(0.0f, dt));
        if (m_alertTimer == 0.0f) {
            m_alertMessage.clear();
        }
    }
}
bool BuildingShop::HasActiveAlert() const {
    return m_alertTimer > 0.0f && !m_alertMessage.empty();
}
const std::string& BuildingShop::GetAlertMessage() const {
    return m_alertMessage;
}
void BuildingShop::Toggle() {
    isOpen = !isOpen;
}
void BuildingShop::SetOpen(bool open) {
    isOpen = open;
}
bool BuildingShop::IsOpen() const {
    return isOpen;
}
void BuildingShop::Close() {
    isOpen = false;
}
BuildingType BuildingShop::HandleInput(Vector2 mousePos, int& gold, int& wood, int& stone, int& food) {
    if (!isOpen) return BuildingType::COUNT;
    if (IsKeyPressed(KEY_ESCAPE)) {
        isOpen = false;
        return BuildingType::COUNT;
    }
    Rectangle shopPanel = panelBounds;
    Rectangle closeButton = { shopPanel.x + shopPanel.width - 44.0f, shopPanel.y + 12.0f, 30.0f, 30.0f };
    if (CheckCollisionPointRec(mousePos, closeButton) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        isOpen = false;
        return BuildingType::COUNT;
    }
    const bool isChaos = m_chaosFaction;
    const std::vector<BuildingInfo> visibleBuildings = CollectVisibleBuildings(
        m_millUnlocked, m_bakeryUnlocked, isChaos
    );
    float startX = 0.0f, startY = 0.0f, cardWidth = 0.0f, cardHeight = 0.0f;
    ComputeGridMetrics(shopPanel, 58.0f, 16.0f, startX, startY, cardWidth, cardHeight);
    for (size_t i = 0; i < visibleBuildings.size(); ++i) {
        int col = static_cast<int>(i) % kGridCols;
        int row = static_cast<int>(i) / kGridCols;
        float posX = startX + static_cast<float>(col) * (cardWidth + kCardSpacingX);
        float posY = startY + static_cast<float>(row) * (cardHeight + kCardSpacingY);
        Rectangle btnBuild = { posX + 10.0f, posY + cardHeight - 30.0f, cardWidth - 20.0f, 22.0f };
        const std::string displayName = GetDisplayBuildingName(visibleBuildings[i], m_nainCampaign, isChaos);
        const bool isUnique = IsUniqueBuilding(visibleBuildings[i].type, m_nainCampaign);
        const bool limitReached = IsBuildingLimitReached(visibleBuildings[i].type);
        const int favorCost = isChaos ? GetChaosFavorCost(visibleBuildings[i].type) : 0;
        const bool canAfford = (gold >= visibleBuildings[i].cost.gold &&
                               wood >= visibleBuildings[i].cost.wood &&
                               stone >= visibleBuildings[i].cost.stone &&
                               food >= visibleBuildings[i].cost.food &&
                               (!isChaos || m_chaosFavor >= favorCost));
        const bool canBuy = !limitReached && canAfford;
        const bool hoverBtn = CheckCollisionPointRec(mousePos, btnBuild);
        if (hoverBtn && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (limitReached) {
                ShowAlert(
                    isUnique
                        ? ("Limite atteinte : 1 seul exemplaire autorise pour " + displayName + " (1/1).")
                        : ("Limite atteinte pour " + displayName + "."),
                    2.5f
                );
                return BuildingType::COUNT;
            }
            if (!canAfford) {
                ShowAlert(
                    "Ressources insuffisantes pour construire " + displayName + ".",
                    2.5f
                );
                return BuildingType::COUNT;
            }
            if (canBuy) {
                gold -= visibleBuildings[i].cost.gold;
                wood -= visibleBuildings[i].cost.wood;
                stone -= visibleBuildings[i].cost.stone;
                food -= visibleBuildings[i].cost.food;
                if (isChaos && favorCost > 0) {
                    m_chaosFavor = std::max(0, m_chaosFavor - favorCost);
                }
                isOpen = false;
                return visibleBuildings[i].type;
            }
        }
    }
    return BuildingType::COUNT;
}
void BuildingShop::Draw(Vector2 mousePos) {
    Draw(mousePos, 999999, 999999, 999999, 999999);
}
void BuildingShop::Draw(Vector2 mousePos, int gold, int wood, int stone, int totalFood) {
    UpdateAlert(GetFrameTime());
    if (!isOpen) {
        if (HasActiveAlert()) {
            DrawAlertBanner(m_alertMessage, GetScreenWidth(), GetScreenHeight());
        }
        return;
    }
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), kOverlayBg);
    Rectangle shopPanel = panelBounds;
    Rectangle closeButton = { shopPanel.x + shopPanel.width - 44.0f, shopPanel.y + 12.0f, 30.0f, 30.0f };
    DrawShadowedRoundedBox(shopPanel, 0.04f, 12, kPanelTop, kPanelBottom, kGoldBright, 2.0f);
    DrawText(
        m_chaosFaction ? "Bâtiments & Infrastructures — CHAOS" : "Bâtiments & Infrastructures",
        static_cast<int>(shopPanel.x) + 20,
        static_cast<int>(shopPanel.y) + 15,
        21,
        kGoldBright
    );
    if (m_chaosFaction) {
        char favorHeader[64];
        std::snprintf(favorHeader, sizeof(favorHeader), "Faveur : %d", m_chaosFavor);
        DrawText(
            favorHeader,
            static_cast<int>(shopPanel.x + shopPanel.width - 210.0f),
            static_cast<int>(shopPanel.y) + 18,
            16,
            kFavorOk
        );
    }
    DrawLineEx(
        { shopPanel.x + 18.0f, shopPanel.y + 48.0f },
        { shopPanel.x + shopPanel.width - 18.0f, shopPanel.y + 48.0f },
        1.5f,
        kGoldMuted
    );
    bool hoverClose = CheckCollisionPointRec(mousePos, closeButton);
    DrawRectangleRounded(
        closeButton,
        0.25f,
        8,
        hoverClose ? Color{ 220, 56, 56, 255 } : Color{ 148, 42, 42, 245 }
    );
    DrawRectangleRoundedLinesEx(closeButton, 0.25f, 8, 1.5f, kGoldBright);
    DrawText("X", static_cast<int>(closeButton.x) + 9, static_cast<int>(closeButton.y) + 6, 17, WHITE);
    const bool isChaos = m_chaosFaction;
    const std::vector<BuildingInfo> buildings = CollectVisibleBuildings(
        m_millUnlocked, m_bakeryUnlocked, isChaos
    );
    float startX = 0.0f, startY = 0.0f, cardWidth = 0.0f, cardHeight = 0.0f;
    ComputeGridMetrics(shopPanel, 58.0f, 16.0f, startX, startY, cardWidth, cardHeight);
    for (size_t i = 0; i < buildings.size(); ++i) {
        int col = static_cast<int>(i) % kGridCols;
        int row = static_cast<int>(i) / kGridCols;
        float posX = startX + static_cast<float>(col) * (cardWidth + kCardSpacingX);
        float posY = startY + static_cast<float>(row) * (cardHeight + kCardSpacingY);
        Rectangle card = { posX, posY, cardWidth, cardHeight };
        Rectangle btnBuild = { posX + 10.0f, posY + cardHeight - 30.0f, cardWidth - 20.0f, 22.0f };
        const std::string displayName = GetDisplayBuildingName(buildings[i], m_nainCampaign, isChaos);
        bool isUnique = IsUniqueBuilding(buildings[i].type, m_nainCampaign);
        bool limitReached = IsBuildingLimitReached(buildings[i].type);
        const int favorCost = isChaos ? GetChaosFavorCost(buildings[i].type) : 0;
        bool canAfford = (gold >= buildings[i].cost.gold &&
                          wood >= buildings[i].cost.wood &&
                          stone >= buildings[i].cost.stone &&
                          totalFood >= buildings[i].cost.food &&
                          (!isChaos || m_chaosFavor >= favorCost));
        bool hoverCard = CheckCollisionPointRec(mousePos, card);
        DrawShadowedRoundedBox(
            card,
            0.08f,
            10,
            hoverCard ? kCardHoverTop : kCardTop,
            hoverCard ? kCardHoverBottom : kCardBottom,
            hoverCard ? kGoldBright : (isUnique ? kUniqueBadgeColor : kBorderSubtle),
            hoverCard ? 2.0f : (isUnique ? 1.5f : 1.2f)
        );
        Texture2D localTex = Texture2D{ 0 };
        const size_t texIndex = static_cast<size_t>(buildings[i].type);
        if (buildings[i].type != BuildingType::COUNT && texIndex < m_textures.size()) {
            localTex = m_textures[texIndex];
        }
        Rectangle iconRect = { posX + 10.0f, posY + 7.0f, 32.0f, 32.0f };
        DrawCardBuildingVisual(iconRect, buildings[i], displayName, localTex);
        DrawRectangleRoundedLinesEx(iconRect, 0.22f, 8, 1.2f, hoverCard ? kGoldBright : kGoldMuted);
        const float titleMaxW = (posX + cardWidth - 8.0f) - (iconRect.x + iconRect.width + 6.0f);
        int titleFontSize = 13;
        if (static_cast<float>(MeasureText(displayName.c_str(), titleFontSize)) > titleMaxW) {
            titleFontSize = 11;
        }
        DrawText(
            displayName.c_str(),
            static_cast<int>(iconRect.x + iconRect.width + 6.0f),
            static_cast<int>(iconRect.y) + 8,
            titleFontSize,
            kGoldBright
        );
        int descY = static_cast<int>(posY) + 43;
        if (isUnique) {
            DrawText("Limite : 1/1", static_cast<int>(posX) + 10, descY, 10, kUniqueBadgeColor);
            descY += 11;
            const char* roleStr = GetStrategicRoleText(buildings[i].type, buildings[i].description, m_nainCampaign, isChaos);
            const std::vector<std::string> roleLines = WrapTextToWidth(roleStr, 10, cardWidth - 20.0f);
            for (const std::string& line : roleLines) {
                DrawText(line.c_str(), static_cast<int>(posX) + 10, descY, 10, kRoleTextColor);
                descY += 10;
            }
        } else {
            const std::vector<std::string> descLines = WrapTextToWidth(buildings[i].description, 10, cardWidth - 20.0f);
            for (const std::string& line : descLines) {
                DrawText(line.c_str(), static_cast<int>(posX) + 10, descY, 10, kTextSecondary);
                descY += 10;
            }
        }
        int costY = static_cast<int>(posY + cardHeight - 48.0f);
        char costStr[64];
        int xOffset = static_cast<int>(posX) + 10;
        if (buildings[i].cost.wood > 0) {
            snprintf(costStr, sizeof(costStr), "Bois:%d ", buildings[i].cost.wood);
            DrawText(costStr, xOffset, costY, 10, (wood >= buildings[i].cost.wood) ? kWoodOk : kCostMissing);
            xOffset += MeasureText(costStr, 10) + 4;
        }
        if (buildings[i].cost.stone > 0) {
            snprintf(costStr, sizeof(costStr), "Pierre:%d ", buildings[i].cost.stone);
            DrawText(costStr, xOffset, costY, 10, (stone >= buildings[i].cost.stone) ? kStoneOk : kCostMissing);
            xOffset += MeasureText(costStr, 10) + 4;
        }
        if (buildings[i].cost.gold > 0) {
            snprintf(costStr, sizeof(costStr), "Or:%d ", buildings[i].cost.gold);
            DrawText(costStr, xOffset, costY, 10, (gold >= buildings[i].cost.gold) ? kGoldOk : kCostMissing);
            xOffset += MeasureText(costStr, 10) + 4;
        }
        if (buildings[i].cost.food > 0) {
            snprintf(costStr, sizeof(costStr), "Nourr:%d", buildings[i].cost.food);
            DrawText(costStr, xOffset, costY, 10, (totalFood >= buildings[i].cost.food) ? kFoodOk : kCostMissing);
            xOffset += MeasureText(costStr, 10) + 4;
        }
        if (isChaos && favorCost > 0) {
            snprintf(costStr, sizeof(costStr), "Fav:%d", favorCost);
            DrawText(costStr, xOffset, costY, 10, (m_chaosFavor >= favorCost) ? kFavorOk : kCostMissing);
        }

        bool hoverBtn = CheckCollisionPointRec(mousePos, btnBuild) && hoverCard;
        if (limitReached) {
            DrawRectangleRounded(btnBuild, 0.25f, 8, kBtnDisabledBg);
            DrawRectangleRoundedLinesEx(btnBuild, 0.25f, 8, 1.0f, kBtnDisabledBorder);
            const char* btnText = "Déjà construit (1/1)";
            int textWidth = MeasureText(btnText, 10);
            DrawText(
                btnText,
                static_cast<int>(btnBuild.x + (btnBuild.width - static_cast<float>(textWidth)) * 0.5f),
                static_cast<int>(btnBuild.y) + 6,
                10,
                kTextSecondary
            );
        } else if (!canAfford) {
            DrawRectangleRounded(btnBuild, 0.25f, 8, kBtnDisabledBg);
            DrawRectangleRoundedLinesEx(btnBuild, 0.25f, 8, 1.0f, kBtnDisabledBorder);
            const char* btnText = "Ressources insuffisantes";
            int textWidth = MeasureText(btnText, 10);
            DrawText(
                btnText,
                static_cast<int>(btnBuild.x + (btnBuild.width - static_cast<float>(textWidth)) * 0.5f),
                static_cast<int>(btnBuild.y) + 6,
                10,
                kTextSecondary
            );
        } else {
            DrawRectangleRounded(btnBuild, 0.25f, 8, hoverBtn ? kBtnReadyHoverTop : kBtnReadyTop);
            DrawRectangleRoundedLinesEx(btnBuild, 0.25f, 8, 1.2f, Fade(WHITE, 0.5f));
            const char* btnText = "Construire";
            int textWidth = MeasureText(btnText, 12);
            DrawText(
                btnText,
                static_cast<int>(btnBuild.x + (btnBuild.width - static_cast<float>(textWidth)) * 0.5f),
                static_cast<int>(btnBuild.y) + 5,
                12,
                WHITE
            );
        }
    }
    if (HasActiveAlert()) {
        DrawAlertBanner(m_alertMessage, GetScreenWidth(), GetScreenHeight());
    }
}