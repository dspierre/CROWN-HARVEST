#include "RangerInterfaceManager.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <vector>

namespace {
float DistancePoints(Vector2 a, Vector2 b) {
    const float dx = a.x - b.x;
    const float dy = a.y - b.y;
    return std::sqrt(dx * dx + dy * dy);
}

std::string GetChaosUnitTitle(RangedUnitType type) {
    switch (type) {
        case RangedUnitType::ARCHER:
            return "Tireur du Chaos";
        case RangedUnitType::LONGBOWMAN:
            return "Longue-Portee du Chaos";
        case RangedUnitType::ARBALETRIER:
            return "Arbaletrier Maudit";
        case RangedUnitType::ECLAIREUR:
            return "Traqueur du Chaos";
        case RangedUnitType::ARQUEBUSIER:
            return "Arquebusier Infernal";
        default:
            return "Tireur du Chaos";
    }
}

std::string GetChaosUnitDescription(RangedUnitType type, const std::string& fallback) {
    switch (type) {
        case RangedUnitType::ECLAIREUR:
            return "Harcele a distance avec grande mobilite sous la banniere du Chaos.";
        case RangedUnitType::ARQUEBUSIER:
            return "Tir lourd perforant adapte aux lignes corrompues du Chaos.";
        case RangedUnitType::ARBALETRIER:
            return "Carreau puissant pour fixer les cibles avant l'assaut du Chaos.";
        default:
            return fallback.empty() ? "Unite a distance alignee sur la faction Chaos." : fallback;
    }
}

const char* GetUnitRoleBadge(RangedUnitType type, bool isChaos) {
    if (isChaos) {
        switch (type) {
            case RangedUnitType::ECLAIREUR:
                return "RAPIDE";
            case RangedUnitType::ARQUEBUSIER:
                return "PERCE-ARMURE";
            case RangedUnitType::ARBALETRIER:
                return "CHOC LOURD";
            default:
                return "HARCELEUR";
        }
    }
    switch (type) {
        case RangedUnitType::ARCHER:
            return "RAPIDE";
        case RangedUnitType::LONGBOWMAN:
            return "LONGUE PORTEE";
        case RangedUnitType::ARBALETRIER:
            return "PERCE-ARMURE";
        case RangedUnitType::ECLAIREUR:
            return "HARCELEUR";
        case RangedUnitType::ARQUEBUSIER:
            return "CHOC LOURD";
        default:
            return "TIREUR";
    }
}

char GetUnitMonogram(const std::string& name) {
    for (unsigned char ch : name) {
        if (std::isalnum(ch)) {
            return static_cast<char>(std::toupper(ch));
        }
    }
    return 'A';
}

Color LerpColor(Color a, Color b, float t) {
    const float clamped = std::clamp(t, 0.0f, 1.0f);
    return Color{
        static_cast<unsigned char>(a.r + (b.r - a.r) * clamped),
        static_cast<unsigned char>(a.g + (b.g - a.g) * clamped),
        static_cast<unsigned char>(a.b + (b.b - a.b) * clamped),
        static_cast<unsigned char>(a.a + (b.a - a.a) * clamped)
    };
}

void DrawHorizontalGradientRect(Rectangle rect, Color left, Color right) {
    const int steps = std::max(1, static_cast<int>(rect.width));
    const float stepW = rect.width / static_cast<float>(steps);
    for (int s = 0; s < steps; ++s) {
        const float t = (steps > 1) ? static_cast<float>(s) / static_cast<float>(steps - 1) : 0.0f;
        DrawRectangleRec(
            { rect.x + static_cast<float>(s) * stepW, rect.y, stepW + 1.0f, rect.height },
            LerpColor(left, right, t)
        );
    }
}

void DrawWrappedText(const std::string& text,
                     float x,
                     float y,
                     float maxWidth,
                     int fontSize,
                     Color color,
                     int maxLines = 3) {
    if (text.empty() || maxLines <= 0) {
        return;
    }

    std::string currentLine;
    int lineIndex = 0;
    size_t pos = 0;

    while (pos < text.size() && lineIndex < maxLines) {
        size_t spacePos = text.find(' ', pos);
        std::string word = (spacePos == std::string::npos)
            ? text.substr(pos)
            : text.substr(pos, spacePos - pos);
        pos = (spacePos == std::string::npos) ? text.size() : spacePos + 1;

        std::string candidate = currentLine.empty() ? word : (currentLine + " " + word);
        if (MeasureText(candidate.c_str(), fontSize) <= static_cast<int>(maxWidth)) {
            currentLine = candidate;
        } else {
            if (!currentLine.empty()) {
                if (lineIndex == maxLines - 1) {
                    while (!currentLine.empty() &&
                           MeasureText((currentLine + "...").c_str(), fontSize) > static_cast<int>(maxWidth)) {
                        currentLine.pop_back();
                    }
                    DrawText((currentLine + "...").c_str(),
                             static_cast<int>(x),
                             static_cast<int>(y + static_cast<float>(lineIndex) * (fontSize + 4.0f)),
                             fontSize,
                             color);
                    return;
                }
                DrawText(currentLine.c_str(),
                         static_cast<int>(x),
                         static_cast<int>(y + static_cast<float>(lineIndex) * (fontSize + 4.0f)),
                         fontSize,
                         color);
                ++lineIndex;
                currentLine = word;
            } else {
                currentLine = word;
            }
        }
    }

    if (!currentLine.empty() && lineIndex < maxLines) {
        DrawText(currentLine.c_str(),
                 static_cast<int>(x),
                 static_cast<int>(y + static_cast<float>(lineIndex) * (fontSize + 4.0f)),
                 fontSize,
                 color);
    }
}
} // namespace

RangerInterfaceManager::RangerInterfaceManager(int screenWidth, int screenHeight)
    : screenWidth_(std::max(640, screenWidth)), screenHeight_(std::max(480, screenHeight)) {}

void RangerInterfaceManager::SetScreenSize(int screenWidth, int screenHeight) {
    screenWidth_ = std::max(640, screenWidth);
    screenHeight_ = std::max(480, screenHeight);
}

void RangerInterfaceManager::OpenAt(Vector2 buildingPos) {
    buildingPos_ = buildingPos;
    spawnPos_ = { buildingPos.x + 56.0f, buildingPos.y };
    isOpen_ = true;
    settingRallyPoint_ = false;
    feedbackMessage_.clear();
    feedbackTimer_ = 0.0f;

    const auto units = GetDisplayedUnits();
    if (!units.empty()) {
        const bool found = std::any_of(units.begin(), units.end(), [&](const RangedUnitInfo& u) {
            return u.type == selectedUnitType_;
        });
        if (!found) {
            selectedUnitType_ = units.front().type;
        }
    }
}

void RangerInterfaceManager::Close() {
    isOpen_ = false;
    settingRallyPoint_ = false;
}

void RangerInterfaceManager::ToggleAt(Vector2 buildingPos) {
    if (isOpen_ && DistancePoints(buildingPos_, buildingPos) <= 10.0f) {
        Close();
    } else {
        OpenAt(buildingPos);
    }
}

void RangerInterfaceManager::UpdateFeedback(float dt) {
    if (feedbackTimer_ > 0.0f) {
        feedbackTimer_ -= dt;
        if (feedbackTimer_ <= 0.0f) {
            feedbackTimer_ = 0.0f;
            feedbackMessage_.clear();
        }
    }
}

bool RangerInterfaceManager::CanAfford(const UnitCost& cost, int gold, int wood, int stone, int totalFood) const {
    return gold >= cost.gold &&
           wood >= cost.wood &&
           stone >= cost.stone &&
           totalFood >= cost.food;
}

bool RangerInterfaceManager::TrySelectAndRecruit(const RangedUnitInfo& info,
                                                 int gold,
                                                 int wood,
                                                 int stone,
                                                 int totalFood) {
    selectedUnitType_ = info.type;
    if (!CanAfford(info.cost, gold, wood, stone, totalFood)) {
        feedbackError_ = true;
        feedbackTimer_ = 2.5f;
        feedbackMessage_ = "Ressources insuffisantes pour " + GetDisplayUnitName(info);
        return false;
    }

    if (onRecruit_) {
        onRecruit_(info.type, spawnPos_);
    }

    feedbackError_ = false;
    feedbackTimer_ = 2.0f;
    feedbackMessage_ = "Recrute : " + GetDisplayUnitName(info);
    return true;
}

std::vector<RangedUnitInfo> RangerInterfaceManager::GetDisplayedUnits() const {
    RangedFaction targetFaction = RangedFaction::HOMMES;
    if (isChaosCampaign_) {
        targetFaction = RangedFaction::CHAOS;
    } else if (isNainCampaign_) {
        targetFaction = RangedFaction::NAINS;
    }

    std::vector<RangedUnitInfo> filtered = RangedUnitDatabase::GetUnitsForFaction(targetFaction);
    if (!filtered.empty()) {
        return filtered;
    }
    return RangedUnitDatabase::GetAllUnits();
}

std::string RangerInterfaceManager::GetDisplayUnitName(const RangedUnitInfo& info) const {
    if (isChaosCampaign_) {
        return GetChaosUnitTitle(info.type);
    }
    return info.name;
}

std::string RangerInterfaceManager::GetDisplayUnitDescription(const RangedUnitInfo& info) const {
    if (isChaosCampaign_) {
        return GetChaosUnitDescription(info.type, info.description);
    }
    return info.description;
}

Rectangle RangerInterfaceManager::GetPanelRect() const {
    const float w = std::min(1140.0f, static_cast<float>(screenWidth_) - 48.0f);
    const float h = std::min(510.0f, static_cast<float>(screenHeight_) - 120.0f);
    const float x = (static_cast<float>(screenWidth_) - w) * 0.5f;
    const float y = std::max(28.0f, (static_cast<float>(screenHeight_) - h) * 0.42f);
    return { x, y, w, h };
}

Rectangle RangerInterfaceManager::GetCloseButtonRect() const {
    const Rectangle panel = GetPanelRect();
    return { panel.x + panel.width - 54.0f, panel.y + 14.0f, 38.0f, 38.0f };
}

Rectangle RangerInterfaceManager::GetRallyButtonRect() const {
    const Rectangle panel = GetPanelRect();
    return { panel.x + panel.width - 216.0f, panel.y + 14.0f, 152.0f, 38.0f };
}

Rectangle RangerInterfaceManager::GetCardRect(int index, int count) const {
    const Rectangle panel = GetPanelRect();
    const int safeCount = std::max(1, count);
    const float margin = 16.0f;
    const float gap = 14.0f;
    const float topOffset = 94.0f;
    const float bottomMargin = 28.0f;
    const float usableW = panel.width - margin * 2.0f - gap * static_cast<float>(safeCount - 1);
    const float cardW = std::max(150.0f, usableW / static_cast<float>(safeCount));
    const float cardH = std::max(240.0f, panel.height - topOffset - bottomMargin);
    const float cardX = panel.x + margin + static_cast<float>(index) * (cardW + gap);
    const float cardY = panel.y + topOffset;
    return { cardX, cardY, cardW, cardH };
}

Rectangle RangerInterfaceManager::GetRecruitButtonRect(const Rectangle& card) const {
    return { card.x + 12.0f, card.y + card.height - 46.0f, card.width - 24.0f, 34.0f };
}

bool RangerInterfaceManager::HandleInput(Vector2 mouse,
                                         int gold,
                                         int wood,
                                         int stone,
                                         int totalFood) {
    if (!isOpen_) {
        return false;
    }

    if (IsKeyPressed(KEY_ESCAPE)) {
        if (settingRallyPoint_) {
            settingRallyPoint_ = false;
        } else {
            Close();
        }
        return true;
    }

    if (settingRallyPoint_) {
        if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
            settingRallyPoint_ = false;
            return true;
        }
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            spawnPos_ = mouse;
            settingRallyPoint_ = false;
            if (onRally_) {
                onRally_(mouse);
            }
            feedbackError_ = false;
            feedbackTimer_ = 2.0f;
            feedbackMessage_ = "Point de ralliement mis a jour";
            return true;
        }
        return true;
    }

    const auto units = GetDisplayedUnits();
    const int hotkeyKeys[4] = { KEY_ONE, KEY_TWO, KEY_THREE, KEY_FOUR };
    for (int i = 0; i < std::min(4, static_cast<int>(units.size())); ++i) {
        if (IsKeyPressed(hotkeyKeys[i])) {
            TrySelectAndRecruit(units[i], gold, wood, stone, totalFood);
            return true;
        }
    }

    const Rectangle panel = GetPanelRect();
    if (!CheckCollisionPointRec(mouse, panel)) {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Close();
            return false;
        }
        return false;
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if (CheckCollisionPointRec(mouse, GetCloseButtonRect())) {
            Close();
            return true;
        }

        if (CheckCollisionPointRec(mouse, GetRallyButtonRect())) {
            settingRallyPoint_ = true;
            feedbackError_ = false;
            feedbackTimer_ = 2.5f;
            feedbackMessage_ = "Cliquez sur la carte pour placer le ralliement";
            return true;
        }

        for (int i = 0; i < static_cast<int>(units.size()); ++i) {
            const Rectangle card = GetCardRect(i, static_cast<int>(units.size()));
            const Rectangle recruitBtn = GetRecruitButtonRect(card);
            if (CheckCollisionPointRec(mouse, recruitBtn)) {
                TrySelectAndRecruit(units[i], gold, wood, stone, totalFood);
                return true;
            }
            if (CheckCollisionPointRec(mouse, card)) {
                selectedUnitType_ = units[i].type;
                return true;
            }
        }
    }

    return true;
}

void RangerInterfaceManager::Draw(Vector2 mouse,
                                  int gold,
                                  int wood,
                                  int stone,
                                  int totalFood) const {
    if (!isOpen_) {
        return;
    }

    const Rectangle panel = GetPanelRect();
    const Color bgPanel = Color{ 20, 15, 24, 248 };
    const Color goldBorder = isChaosCampaign_ ? Color{ 196, 78, 72, 255 } : Color{ 182, 138, 74, 255 };
    const Color goldBright = isChaosCampaign_ ? Color{ 238, 122, 92, 255 } : Color{ 232, 184, 102, 255 };
    const Color textMuted = Color{ 186, 178, 194, 255 };

    // Panneau principal sombre violace
    DrawRectangleRec({ panel.x + 4.0f, panel.y + 5.0f, panel.width, panel.height }, Color{ 0, 0, 0, 145 });
    DrawRectangleRec(panel, bgPanel);
    DrawRectangleLinesEx(panel, 2.0f, goldBorder);

    // En-tete du panneau
    const char* titleText = isChaosCampaign_
        ? "Archerie & Tireurs du Chaos"
        : (isNainCampaign_ ? "Tir & Balistique Naine" : "Archerie & Tireurs");
    DrawText(titleText,
             static_cast<int>(panel.x + 16.0f),
             static_cast<int>(panel.y + 12.0f),
             22,
             goldBright);
    DrawText("Tireurs disponibles : 4  |  [1-4] Recruter  |  [Echap] Fermer",
             static_cast<int>(panel.x + 16.0f),
             static_cast<int>(panel.y + 38.0f),
             12,
             textMuted);

    // Barre de ressources compacte sous le titre
    const Rectangle resBar{ panel.x + 16.0f, panel.y + 58.0f, 360.0f, 26.0f };
    DrawRectangleRec(resBar, Color{ 29, 22, 34, 245 });
    DrawRectangleLinesEx(resBar, 1.0f, Color{ 122, 94, 62, 255 });
    char resBuf[128];
    std::snprintf(resBuf,
                  sizeof(resBuf),
                  "Or : %d  |  Bois : %d  |  Pierre : %d  |  Nourr. : %d",
                  gold,
                  wood,
                  stone,
                  totalFood);
    DrawText(resBuf,
             static_cast<int>(resBar.x + 10.0f),
             static_cast<int>(resBar.y + 7.0f),
             12,
             Color{ 226, 212, 184, 255 });

    // Bouton Point de ralliement
    const Rectangle rallyBtn = GetRallyButtonRect();
    const bool hoverRally = CheckCollisionPointRec(mouse, rallyBtn);
    DrawHorizontalGradientRect(
        rallyBtn,
        settingRallyPoint_ ? Color{ 165, 118, 42, 255 } : (hoverRally ? Color{ 118, 82, 36, 255 } : Color{ 82, 56, 26, 255 }),
        settingRallyPoint_ ? Color{ 112, 74, 24, 255 } : (hoverRally ? Color{ 78, 52, 22, 255 } : Color{ 54, 36, 16, 255 })
    );
    DrawRectangleLinesEx(rallyBtn, 1.5f, goldBright);
    const char* rallyLabel = settingRallyPoint_ ? "Cibler carte..." : "Point de ralliement";
    const int rallyW = MeasureText(rallyLabel, 13);
    DrawText(rallyLabel,
             static_cast<int>(rallyBtn.x + (rallyBtn.width - static_cast<float>(rallyW)) * 0.5f),
             static_cast<int>(rallyBtn.y + (rallyBtn.height - 13.0f) * 0.5f),
             13,
             RAYWHITE);

    // Bouton Fermer [X]
    const Rectangle closeBtn = GetCloseButtonRect();
    const bool hoverClose = CheckCollisionPointRec(mouse, closeBtn);
    DrawRectangleRec(closeBtn, hoverClose ? Color{ 168, 46, 52, 255 } : Color{ 74, 28, 34, 255 });
    DrawRectangleLinesEx(closeBtn, 1.5f, Color{ 195, 92, 82, 255 });
    const int closeW = MeasureText("X", 16);
    DrawText("X",
             static_cast<int>(closeBtn.x + (closeBtn.width - static_cast<float>(closeW)) * 0.5f),
             static_cast<int>(closeBtn.y + (closeBtn.height - 16.0f) * 0.5f),
             16,
             Color{ 245, 145, 135, 255 });

    // Cartes d'unites
    const auto units = GetDisplayedUnits();
    for (int i = 0; i < static_cast<int>(units.size()); ++i) {
        const RangedUnitInfo& info = units[i];
        const Rectangle card = GetCardRect(i, static_cast<int>(units.size()));
        const bool isSelected = (info.type == selectedUnitType_);
        const bool affordable = CanAfford(info.cost, gold, wood, stone, totalFood);

        DrawRectangleRec(card, Color{ 25, 19, 30, 248 });
        DrawRectangleLinesEx(card, isSelected ? 2.2f : 1.4f, isSelected ? goldBright : goldBorder);

        // Bandeau haut en degrade
        const Rectangle banner{ card.x + 8.0f, card.y + 8.0f, card.width - 16.0f, 68.0f };
        Color gradLeft = Color{ 132, 92, 34, 255 };
        Color gradRight = Color{ 58, 42, 20, 255 };
        if (i == 1) {
            gradLeft = Color{ 138, 66, 36, 255 };
            gradRight = Color{ 62, 30, 22, 255 };
        } else if (i == 2) {
            gradLeft = Color{ 136, 48, 44, 255 };
            gradRight = Color{ 56, 24, 30, 255 };
        } else if (i >= 3) {
            gradLeft = Color{ 74, 96, 136, 255 };
            gradRight = Color{ 38, 48, 72, 255 };
        }
        DrawHorizontalGradientRect(banner, gradLeft, gradRight);
        DrawRectangleLinesEx(banner, 1.2f, goldBright);

        // Carreau monogramme a gauche
        const Rectangle badgeBox{ banner.x + 8.0f, banner.y + 10.0f, 44.0f, 46.0f };
        DrawRectangleRec(badgeBox, Color{ 34, 25, 32, 235 });
        DrawRectangleLinesEx(badgeBox, 1.2f, goldBright);
        const std::string displayName = GetDisplayUnitName(info);
        const char monoStr[2] = { GetUnitMonogram(displayName), '\0' };
        const int monoW = MeasureText(monoStr, 20);
        DrawText(monoStr,
                 static_cast<int>(badgeBox.x + (badgeBox.width - static_cast<float>(monoW)) * 0.5f),
                 static_cast<int>(badgeBox.y + 12.0f),
                 20,
                 RAYWHITE);

        // Nom, PV et pastille de role
        const float infoX = badgeBox.x + badgeBox.width + 10.0f;
        const float maxInfoW = std::max(40.0f, (banner.x + banner.width - 8.0f) - infoX);
        std::string shortName = displayName;
        while (!shortName.empty() &&
               MeasureText(shortName.c_str(), 15) > static_cast<int>(maxInfoW)) {
            shortName.pop_back();
        }
        DrawText(shortName.c_str(),
                 static_cast<int>(infoX),
                 static_cast<int>(banner.y + 8.0f),
                 15,
                 RAYWHITE);

        char pvBuf[32];
        std::snprintf(pvBuf, sizeof(pvBuf), "PV %d", info.stats.maxHealth);
        DrawText(pvBuf,
                 static_cast<int>(infoX),
                 static_cast<int>(banner.y + 26.0f),
                 12,
                 Color{ 238, 224, 196, 255 });

        const char* roleText = GetUnitRoleBadge(info.type, isChaosCampaign_);
        const int roleW = MeasureText(roleText, 10) + 12;
        const Rectangle rolePill{ infoX, banner.y + 43.0f, static_cast<float>(roleW), 16.0f };
        DrawRectangleRec(rolePill, Color{ 44, 30, 34, 235 });
        DrawRectangleLinesEx(rolePill, 1.0f, goldBright);
        DrawText(roleText,
                 static_cast<int>(rolePill.x + 6.0f),
                 static_cast<int>(rolePill.y + 3.0f),
                 10,
                 goldBright);

        // Description
        const std::string desc = GetDisplayUnitDescription(info);
        DrawWrappedText(desc,
                        card.x + 12.0f,
                        banner.y + banner.height + 10.0f,
                        card.width - 24.0f,
                        12,
                        textMuted,
                        3);

        // Encadre des statistiques
        const Rectangle statsBox{ card.x + 12.0f, banner.y + banner.height + 64.0f, card.width - 24.0f, 26.0f };
        DrawRectangleRec(statsBox, Color{ 32, 24, 38, 245 });
        DrawRectangleLinesEx(statsBox, 1.0f, Color{ 118, 92, 66, 255 });
        char statsBuf[80];
        std::snprintf(statsBuf,
                      sizeof(statsBuf),
                      "ATQ %d  ·  Port %.0f  ·  Vit %.0f",
                      info.stats.damage,
                      info.stats.range,
                      info.stats.moveSpeed);
        const int statsW = MeasureText(statsBuf, 11);
        DrawText(statsBuf,
                 static_cast<int>(statsBox.x + (statsBox.width - static_cast<float>(statsW)) * 0.5f),
                 static_cast<int>(statsBox.y + 7.0f),
                 11,
                 Color{ 236, 214, 174, 255 });

        // Deux jauges horizontales fines
        const float barY = statsBox.y + statsBox.height + 12.0f;
        const float halfW = (card.width - 34.0f) * 0.5f;
        const float rangeRatio = std::clamp(info.stats.range / 260.0f, 0.15f, 1.0f);
        const float speedRatio = std::clamp(info.stats.moveSpeed / 160.0f, 0.15f, 1.0f);

        DrawRectangle(static_cast<int>(card.x + 12.0f), static_cast<int>(barY), static_cast<int>(halfW), 5, Color{ 56, 48, 66, 255 });
        DrawRectangle(static_cast<int>(card.x + 12.0f), static_cast<int>(barY), static_cast<int>(halfW * rangeRatio), 5, Color{ 232, 138, 52, 255 });

        DrawRectangle(static_cast<int>(card.x + 22.0f + halfW), static_cast<int>(barY), static_cast<int>(halfW), 5, Color{ 56, 48, 66, 255 });
        DrawRectangle(static_cast<int>(card.x + 22.0f + halfW), static_cast<int>(barY), static_cast<int>(halfW * speedRatio), 5, Color{ 82, 132, 224, 255 });

        DrawText("Portee tir", static_cast<int>(card.x + 12.0f), static_cast<int>(barY + 9.0f), 11, textMuted);
        DrawText("Mobilite", static_cast<int>(card.x + 22.0f + halfW), static_cast<int>(barY + 9.0f), 11, textMuted);

        // Statut + couts verticaux avec pastilles
        const float costStartY = barY + 28.0f;
        DrawText(affordable ? "Peut recruter" : "Ressources insuffisantes",
                 static_cast<int>(card.x + 12.0f),
                 static_cast<int>(costStartY),
                 12,
                 affordable ? Color{ 236, 194, 92, 255 } : Color{ 226, 96, 96, 255 });

        struct CostEntry {
            const char* label;
            int value;
            bool ok;
            Color dotColor;
        };
        const CostEntry costs[4] = {
            { "Bois", info.cost.wood, wood >= info.cost.wood, Color{ 224, 152, 84, 255 } },
            { "Or", info.cost.gold, gold >= info.cost.gold, Color{ 238, 198, 72, 255 } },
            { "Pierre", info.cost.stone, stone >= info.cost.stone, Color{ 168, 178, 196, 255 } },
            { "Nourr.", info.cost.food, totalFood >= info.cost.food, Color{ 226, 118, 92, 255 } }
        };

        int rowIdx = 0;
        for (const auto& c : costs) {
            if (c.value <= 0) continue;
            const float cy = costStartY + 18.0f + static_cast<float>(rowIdx++) * 16.0f;
            if (cy + 14.0f > GetRecruitButtonRect(card).y - 4.0f) break;
            DrawCircle(static_cast<int>(card.x + 17.0f), static_cast<int>(cy + 6.0f), 3.5f, c.dotColor);
            char lineBuf[48];
            std::snprintf(lineBuf, sizeof(lineBuf), "%s : %d", c.label, c.value);
            DrawText(lineBuf,
                     static_cast<int>(card.x + 26.0f),
                     static_cast<int>(cy),
                     12,
                     c.ok ? Color{ 234, 224, 206, 255 } : Color{ 226, 96, 96, 255 });
        }

        // Bouton Recruter [i + 1]
        const Rectangle btn = GetRecruitButtonRect(card);
        const bool hoverBtn = CheckCollisionPointRec(mouse, btn);
        if (affordable) {
            DrawHorizontalGradientRect(
                btn,
                hoverBtn ? Color{ 196, 136, 48, 255 } : Color{ 162, 108, 34, 255 },
                hoverBtn ? Color{ 138, 92, 28, 255 } : Color{ 108, 70, 20, 255 }
            );
            DrawRectangleLinesEx(btn, 1.4f, goldBright);
        } else {
            DrawRectangleRec(btn, Color{ 56, 46, 62, 245 });
            DrawRectangleLinesEx(btn, 1.2f, Color{ 104, 88, 112, 255 });
        }

        char btnBuf[32];
        std::snprintf(btnBuf, sizeof(btnBuf), "Recruter [%d]", i + 1);
        const int btnW = MeasureText(btnBuf, 14);
        DrawText(btnBuf,
                 static_cast<int>(btn.x + (btn.width - static_cast<float>(btnW)) * 0.5f),
                 static_cast<int>(btn.y + (btn.height - 14.0f) * 0.5f),
                 14,
                 affordable ? RAYWHITE : Color{ 158, 148, 168, 255 });
    }

    if (!feedbackMessage_.empty() && feedbackTimer_ > 0.0f) {
        DrawText(feedbackMessage_.c_str(),
                 static_cast<int>(panel.x + 16.0f),
                 static_cast<int>(panel.y + panel.height - 22.0f),
                 13,
                 feedbackError_ ? Color{ 236, 102, 102, 255 } : Color{ 132, 228, 152, 255 });
    }
}