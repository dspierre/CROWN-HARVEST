//
// Created by pmboulnois on 08/12/2026.
//
#include "RangedInterfaceManagerElfe.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <string>

namespace {
constexpr Color kBgOverlay      = { 0, 0, 0, 165 };
constexpr Color kPanelBg        = { 10, 22, 18, 254 };
constexpr Color kHeaderBg       = { 17, 36, 30, 255 };
constexpr Color kGoldBorder     = { 206, 170, 72, 255 };
constexpr Color kGoldSoft       = { 238, 202, 92, 255 };
constexpr Color kJadeAccent     = { 112, 224, 176, 255 };
constexpr Color kRetreatColor   = { 235, 118, 86, 255 };
constexpr Color kCardBg         = { 18, 34, 28, 248 };
constexpr Color kCardHover      = { 28, 54, 44, 255 };
constexpr Color kCardLocked     = { 38, 24, 27, 238 };
constexpr Color kStatBoxBg      = { 12, 25, 21, 245 };
constexpr Color kTooltipBg      = { 13, 27, 23, 254 };
constexpr int   kMaxQueueSize   = 5;

void DrawProgressBar(Rectangle rect, float value01, Color fillColor, Color trackColor = { 26, 42, 36, 255 }) {
    const float clamped = std::clamp(value01, 0.0f, 1.0f);
    DrawRectangleRounded(rect, 0.45f, 4, trackColor);
    if (clamped > 0.001f) {
        Rectangle fill{ rect.x, rect.y, rect.width * clamped, rect.height };
        DrawRectangleRounded(fill, 0.45f, 4, fillColor);
    }
}

int ComputeMaxAffordable(const ElfRangedUnitInfo& info, int gold, int wood, int stone, int totalFood) {
    int maxCount = 99;
    const auto checkCap = [&](int current, int cost) {
        if (cost > 0) {
            maxCount = std::min(maxCount, std::max(0, current / cost));
        }
    };
    checkCap(gold, info.cost.gold);
    checkCap(wood, info.cost.wood);
    checkCap(stone, info.cost.stone);
    checkCap(totalFood, info.cost.food);
    return maxCount == 99 ? 0 : maxCount;
}

float GetTrainDuration(const ElfRangedUnitInfo& info) {
    return info.isElite ? 3.0f : 1.8f;
}
} // namespace

ElfRangedInterfaceManager::ElfRangedInterfaceManager(int screenWidth, int screenHeight)
    : screenWidth_(screenWidth), screenHeight_(screenHeight) {}

ElfRangedInterfaceManager::~ElfRangedInterfaceManager() {
    UnloadIcons();
}

void ElfRangedInterfaceManager::SetScreenSize(int screenWidth, int screenHeight) {
    screenWidth_ = screenWidth;
    screenHeight_ = screenHeight;
}

void ElfRangedInterfaceManager::LoadIcons(const std::string& folderPath) {
    UnloadIcons();
    const std::array<std::string, static_cast<size_t>(ElfRangedUnitType::COUNT)> files = {
        "icon_eclaireur_aethelgard.png",
        "icon_archer_long_arc.png",
        "icon_sentinelle_etoile_argent.png"
    };

    const std::string root = (!folderPath.empty() && folderPath.back() != '/' && folderPath.back() != '\\')
        ? folderPath + "/"
        : folderPath;

    for (size_t i = 0; i < files.size(); ++i) {
        const std::string fullPath = root + files[i];
        icons_[i] = FileExists(fullPath.c_str()) ? LoadTexture(fullPath.c_str()) : Texture2D{};
    }
    iconsLoaded_ = true;
}

void ElfRangedInterfaceManager::UnloadIcons() {
    for (auto& tex : icons_) {
        if (tex.id != 0) {
            UnloadTexture(tex);
            tex = Texture2D{};
        }
    }
    iconsLoaded_ = false;
}

void ElfRangedInterfaceManager::OpenAt(Vector2 buildingPos) {
    pavilionPosition_ = buildingPos;
    isOpen_ = true;
    settingRallyMode_ = false;
    settingRetreatMode_ = false;
}

void ElfRangedInterfaceManager::Close() {
    isOpen_ = false;
    settingRallyMode_ = false;
    settingRetreatMode_ = false;
}

void ElfRangedInterfaceManager::EnqueueUnit(const ElfRangedUnitInfo& info) {
    if (static_cast<int>(queue_.size()) >= kMaxQueueSize) {
        feedbackMessage_ = "File d'attente pleine (max 5 rangers)";
        feedbackTimer_ = 2.2f;
        return;
    }

    QueueEntry entry;
    entry.type = info.type;
    entry.name = info.name;
    entry.elapsed = 0.0f;
    entry.duration = GetTrainDuration(info);
    queue_.push_back(entry);

    lastSelectedType_ = info.type;
    feedbackMessage_ = "En formation : " + info.name;
    feedbackTimer_ = 2.2f;
}

void ElfRangedInterfaceManager::UpdateQueue(float dt) {
    if (queue_.empty()) {
        return;
    }

    QueueEntry& current = queue_.front();
    current.elapsed += dt;

    if (current.elapsed >= current.duration) {
        const ElfRangedUnitType completedType = current.type;
        const std::string completedName = current.name;
        queue_.erase(queue_.begin());

        if (onRecruit_) {
            onRecruit_(completedType, pavilionPosition_);
        }
        feedbackMessage_ = "Pret au combat : " + completedName;
        feedbackTimer_ = 2.4f;
    }
}

void ElfRangedInterfaceManager::Update(float dt) {
    if (feedbackTimer_ > 0.0f) {
        feedbackTimer_ = std::max(0.0f, feedbackTimer_ - dt);
    }
    UpdateQueue(dt);
}

Rectangle ElfRangedInterfaceManager::GetPanelRect() const {
    const float sw = static_cast<float>(screenWidth_);
    const float sh = static_cast<float>(screenHeight_);
    const float w = std::min(1280.0f, sw - 48.0f);
    const float h = std::min(770.0f, sh - 48.0f);
    return {
        (sw - w) * 0.5f,
        (sh - h) * 0.5f,
        w,
        h
    };
}

Rectangle ElfRangedInterfaceManager::GetCardRect(int index) const {
    const Rectangle panel = GetPanelRect();
    const auto& units = ElfRangedUnitDatabase::GetAllUnits();
    const int count = std::max(1, static_cast<int>(units.size()));

    constexpr float padX = 22.0f;
    constexpr float gapX = 16.0f;
    const float topY = panel.y + 118.0f;
    const float bottomY = panel.y + panel.height - 118.0f;

    const float usableW = panel.width - padX * 2.0f - gapX * static_cast<float>(count - 1);
    const float cardW = usableW / static_cast<float>(count);
    const float cardH = std::max(240.0f, bottomY - topY);

    return {
        panel.x + padX + static_cast<float>(index) * (cardW + gapX),
        topY,
        cardW,
        cardH
    };
}

Rectangle ElfRangedInterfaceManager::GetRallyButtonRect() const {
    const Rectangle panel = GetPanelRect();
    return {
        panel.x + panel.width - 496.0f,
        panel.y + 18.0f,
        152.0f,
        36.0f
    };
}

Rectangle ElfRangedInterfaceManager::GetRetreatPlaceButtonRect() const {
    const Rectangle panel = GetPanelRect();
    return {
        panel.x + panel.width - 336.0f,
        panel.y + 18.0f,
        148.0f,
        36.0f
    };
}

Rectangle ElfRangedInterfaceManager::GetRetreatOrderButtonRect() const {
    const Rectangle panel = GetPanelRect();
    return {
        panel.x + panel.width - 180.0f,
        panel.y + 18.0f,
        120.0f,
        36.0f
    };
}

Rectangle ElfRangedInterfaceManager::GetCloseButtonRect() const {
    const Rectangle panel = GetPanelRect();
    return {
        panel.x + panel.width - 50.0f,
        panel.y + 18.0f,
        36.0f,
        36.0f
    };
}

bool ElfRangedInterfaceManager::HandleInput(Vector2 mouse, int gold, int wood, int stone, int totalFood) {
    if (!isOpen_) return false;

    if (IsKeyPressed(KEY_ESCAPE)) {
        if (settingRallyMode_ || settingRetreatMode_) {
            settingRallyMode_ = false;
            settingRetreatMode_ = false;
            feedbackMessage_ = "Placement annule";
            feedbackTimer_ = 1.8f;
        } else {
            Close();
        }
        return true;
    }

    if (IsKeyPressed(KEY_R)) {
        settingRallyMode_ = !settingRallyMode_;
        settingRetreatMode_ = false;
        feedbackMessage_ = settingRallyMode_
            ? "Cliquez sur la carte pour poser le point de ralliement"
            : "Mode ralliement desactive";
        feedbackTimer_ = 2.6f;
        return true;
    }

    if (IsKeyPressed(KEY_B)) {
        settingRetreatMode_ = !settingRetreatMode_;
        settingRallyMode_ = false;
        feedbackMessage_ = settingRetreatMode_
            ? "Cliquez sur la carte pour poser le point de repli"
            : "Mode point de repli desactive";
        feedbackTimer_ = 2.6f;
        return true;
    }

    const auto& units = ElfRangedUnitDatabase::GetAllUnits();
    int hotkeyIndex = -1;
    if (IsKeyPressed(KEY_ONE))   hotkeyIndex = 0;
    if (IsKeyPressed(KEY_TWO))   hotkeyIndex = 1;
    if (IsKeyPressed(KEY_THREE)) hotkeyIndex = 2;

    const bool clicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    if (!clicked && hotkeyIndex < 0) {
        return true;
    }

    if (settingRallyMode_) {
        if (clicked) {
            rallyPoint_ = mouse;
            hasRallyPoint_ = true;
            if (onRally_) {
                onRally_(mouse);
            }
            settingRallyMode_ = false;
            feedbackMessage_ = "Point de ralliement elfique pose";
            feedbackTimer_ = 2.4f;
        }
        return true;
    }

    if (settingRetreatMode_) {
        if (clicked) {
            retreatPoint_ = mouse;
            hasRetreatPoint_ = true;
            if (onRetreat_) {
                onRetreat_(mouse);
            }
            settingRetreatMode_ = false;
            feedbackMessage_ = "Point de repli elfique pose";
            feedbackTimer_ = 2.4f;
        }
        return true;
    }

    if (clicked) {
        const Rectangle panel = GetPanelRect();
        const Rectangle closeBtn = GetCloseButtonRect();
        if (CheckCollisionPointRec(mouse, closeBtn) || !CheckCollisionPointRec(mouse, panel)) {
            Close();
            return true;
        }

        if (CheckCollisionPointRec(mouse, GetRallyButtonRect())) {
            settingRallyMode_ = true;
            settingRetreatMode_ = false;
            feedbackMessage_ = "Cliquez sur la carte pour poser le point de ralliement";
            feedbackTimer_ = 3.0f;
            return true;
        }

        if (CheckCollisionPointRec(mouse, GetRetreatPlaceButtonRect())) {
            settingRetreatMode_ = true;
            settingRallyMode_ = false;
            feedbackMessage_ = "Cliquez sur la carte pour poser le point de repli";
            feedbackTimer_ = 3.0f;
            return true;
        }

        if (CheckCollisionPointRec(mouse, GetRetreatOrderButtonRect())) {
            if (!hasRetreatPoint_) {
                retreatPoint_ = pavilionPosition_;
                hasRetreatPoint_ = true;
            }
            if (onOrderRetreat_) {
                onOrderRetreat_();
            }
            feedbackMessage_ = "Ordre de repli envoye aux archers selectionnes";
            feedbackTimer_ = 2.4f;
            return true;
        }
    }

    for (int i = 0; i < static_cast<int>(units.size()); ++i) {
        const Rectangle card = GetCardRect(i);
        const Rectangle recruitBtn{ card.x + 14.0f, card.y + card.height - 44.0f, card.width - 28.0f, 32.0f };
        const bool triggeredByClick = clicked && (CheckCollisionPointRec(mouse, card) || CheckCollisionPointRec(mouse, recruitBtn));
        const bool triggeredByKey = (hotkeyIndex == i);

        if (triggeredByClick || triggeredByKey) {
            const auto& info = units[i];
            const bool affordable =
                gold >= info.cost.gold &&
                wood >= info.cost.wood &&
                stone >= info.cost.stone &&
                totalFood >= info.cost.food;

            if (!affordable) {
                feedbackMessage_ = "Ressources insuffisantes pour " + info.name;
                feedbackTimer_ = 2.4f;
                return true;
            }

            EnqueueUnit(info);
            return true;
        }
    }

    return true;
}

void ElfRangedInterfaceManager::DrawWorldRallyPreview() const {
    if (!hasRallyPoint_ && !settingRallyMode_) {
        return;
    }

    if (hasRallyPoint_) {
        DrawLineEx(pavilionPosition_, rallyPoint_, 2.0f, Color{ 112, 224, 176, 155 });
        DrawCircleLines(static_cast<int>(rallyPoint_.x), static_cast<int>(rallyPoint_.y), 16.0f, kJadeAccent);
        DrawCircleV(rallyPoint_, 5.0f, kGoldSoft);
        DrawText("Ralliement", static_cast<int>(rallyPoint_.x) + 12, static_cast<int>(rallyPoint_.y) - 18, 13, kGoldSoft);
    }

    if (settingRallyMode_) {
        const Vector2 mouse = GetMousePosition();
        DrawLineEx(pavilionPosition_, mouse, 2.0f, kGoldSoft);
        DrawCircleLines(static_cast<int>(mouse.x), static_cast<int>(mouse.y), 20.0f, kGoldSoft);
    }
}

void ElfRangedInterfaceManager::DrawWorldMarkers() const {
    DrawWorldRallyPreview();

    if (hasRetreatPoint_ || settingRetreatMode_) {
        const Vector2 target = settingRetreatMode_ ? GetMousePosition() : retreatPoint_;
        const Color col = settingRetreatMode_ ? kGoldSoft : kRetreatColor;
        DrawLineEx(pavilionPosition_, target, 1.8f, Color{ 235, 118, 86, 125 });
        DrawCircleLines(static_cast<int>(target.x), static_cast<int>(target.y), 16.0f, col);
        DrawCircleV(target, 5.0f, col);
        DrawText("Point de repli [G]", static_cast<int>(target.x) + 12, static_cast<int>(target.y) + 4, 13, col);
    }
}

void ElfRangedInterfaceManager::DrawQueueBar(Rectangle panel) const {
    const Rectangle qBox{ panel.x + 22.0f, panel.y + panel.height - 106.0f, panel.width - 44.0f, 54.0f };
    DrawRectangleRounded(qBox, 0.14f, 6, Color{ 14, 28, 23, 248 });
    ::DrawRectangleRoundedLinesEx(qBox, 0.14f, 6, 1.2f, Color{ 95, 155, 125, 165 });

    if (queue_.empty()) {
        DrawText(
            "File d'attente vide — [1-3] ou clic pour former  |  Glisser pour selectionner  |  Clic droit avancer/reculer  |  [S] reculer  |  [G] repli",
            static_cast<int>(qBox.x + 14.0f),
            static_cast<int>(qBox.y + 19.0f),
            13,
            Color{ 175, 205, 190, 220 }
        );
        return;
    }

    const QueueEntry& active = queue_.front();
    const float progress = active.duration > 0.0f
        ? std::clamp(active.elapsed / active.duration, 0.0f, 1.0f)
        : 0.0f;

    DrawText(
        TextFormat("Formation : %s (%.0f%%)   |   File : %d / %d",
            active.name.c_str(),
            progress * 100.0f,
            static_cast<int>(queue_.size()),
            kMaxQueueSize),
        static_cast<int>(qBox.x + 14.0f),
        static_cast<int>(qBox.y + 8.0f),
        14,
        kGoldSoft
    );

    DrawProgressBar(
        Rectangle{ qBox.x + 14.0f, qBox.y + 30.0f, 340.0f, 12.0f },
        progress,
        kJadeAccent
    );

    float slotX = qBox.x + 374.0f;
    for (size_t i = 0; i < queue_.size(); ++i) {
        const Rectangle slot{ slotX, qBox.y + 11.0f, 134.0f, 32.0f };
        DrawRectangleRounded(
            slot,
            0.2f,
            5,
            i == 0 ? Color{ 28, 76, 56, 255 } : Color{ 20, 44, 35, 240 }
        );
        ::DrawRectangleRoundedLinesEx(slot, 0.2f, 5, 1.0f, i == 0 ? kGoldSoft : kJadeAccent);
        DrawText(
            TextFormat("#%zu %s", i + 1, queue_[i].name.c_str()),
            static_cast<int>(slot.x + 8.0f),
            static_cast<int>(slot.y + 9.0f),
            12,
            RAYWHITE
        );
        slotX += 142.0f;
    }
}

void ElfRangedInterfaceManager::Draw(Vector2 mouse, int gold, int wood, int stone, int totalFood) const {
    if (!isOpen_) return;

    if (settingRallyMode_ || settingRetreatMode_) {
        const Color ringCol = settingRallyMode_ ? kJadeAccent : kRetreatColor;
        const char* prompt = settingRallyMode_
            ? "Cliquez pour poser le ralliement ([R] ou [Echap] annuler)"
            : "Cliquez pour poser le point de repli ([B] ou [Echap] annuler)";

        DrawCircleLines(static_cast<int>(mouse.x), static_cast<int>(mouse.y), 22.0f, ringCol);
        DrawCircleLines(static_cast<int>(mouse.x), static_cast<int>(mouse.y), 8.0f, kGoldSoft);
        DrawText(prompt, static_cast<int>(mouse.x) + 24, static_cast<int>(mouse.y) - 12, 15, RAYWHITE);
        return;
    }

    const Rectangle panel = GetPanelRect();
    DrawRectangle(0, 0, screenWidth_, screenHeight_, kBgOverlay);
    DrawRectangleRounded(panel, 0.025f, 10, kPanelBg);
    ::DrawRectangleRoundedLinesEx(panel, 0.025f, 10, 2.2f, kGoldBorder);

    const Rectangle header{ panel.x + 2.0f, panel.y + 2.0f, panel.width - 4.0f, 64.0f };
    DrawRectangleRounded(header, 0.025f, 8, kHeaderBg);
    DrawLineEx(
        Vector2{ panel.x + 16.0f, panel.y + 66.0f },
        Vector2{ panel.x + panel.width - 16.0f, panel.y + 66.0f },
        1.5f,
        Color{ 206, 170, 72, 130 }
    );

    DrawText(
        "SANCTUAIRE DES RANGERS — ARCHERS ELFIQUES",
        static_cast<int>(panel.x + 22.0f),
        static_cast<int>(panel.y + 13.0f),
        22,
        kGoldSoft
    );
    DrawText(
        TextFormat(
            "Rangers deployes : %d   |   [1-3] Former   |   [R] Ralliement   |   [B] Placer repli   |   [G] Repli   |   [Echap] Fermer",
            deployedCount_
        ),
        static_cast<int>(panel.x + 22.0f),
        static_cast<int>(panel.y + 41.0f),
        12,
        kJadeAccent
    );

    const Rectangle rallyBtn = GetRallyButtonRect();
    const bool hoverRally = CheckCollisionPointRec(mouse, rallyBtn);
    DrawRectangleRounded(rallyBtn, 0.18f, 6, hoverRally ? Color{ 38, 108, 78, 255 } : Color{ 24, 68, 50, 240 });
    ::DrawRectangleRoundedLinesEx(rallyBtn, 0.18f, 6, 1.5f, kGoldBorder);
    DrawText("Ralliement [R]", static_cast<int>(rallyBtn.x + 20.0f), static_cast<int>(rallyBtn.y + 10.0f), 14, RAYWHITE);

    const Rectangle retreatPlaceBtn = GetRetreatPlaceButtonRect();
    const bool hoverRetreatPlace = CheckCollisionPointRec(mouse, retreatPlaceBtn);
    DrawRectangleRounded(retreatPlaceBtn, 0.18f, 6, hoverRetreatPlace ? Color{ 120, 62, 46, 255 } : Color{ 78, 42, 34, 240 });
    ::DrawRectangleRoundedLinesEx(retreatPlaceBtn, 0.18f, 6, 1.5f, kRetreatColor);
    DrawText("Poser repli [B]", static_cast<int>(retreatPlaceBtn.x + 20.0f), static_cast<int>(retreatPlaceBtn.y + 10.0f), 14, RAYWHITE);

    const Rectangle retreatOrderBtn = GetRetreatOrderButtonRect();
    const bool hoverRetreatOrder = CheckCollisionPointRec(mouse, retreatOrderBtn);
    DrawRectangleRounded(retreatOrderBtn, 0.18f, 6, hoverRetreatOrder ? Color{ 165, 76, 48, 255 } : Color{ 112, 52, 36, 240 });
    ::DrawRectangleRoundedLinesEx(retreatOrderBtn, 0.18f, 6, 1.5f, kGoldSoft);
    DrawText("Repli [G]", static_cast<int>(retreatOrderBtn.x + 22.0f), static_cast<int>(retreatOrderBtn.y + 10.0f), 14, RAYWHITE);

    const Rectangle closeBtn = GetCloseButtonRect();
    const bool hoverClose = CheckCollisionPointRec(mouse, closeBtn);
    DrawRectangleRounded(closeBtn, 0.2f, 6, hoverClose ? Color{ 195, 58, 48, 255 } : Color{ 125, 40, 34, 235 });
    ::DrawRectangleRoundedLinesEx(closeBtn, 0.2f, 6, 1.5f, kGoldBorder);
    DrawText("X", static_cast<int>(closeBtn.x + 12.0f), static_cast<int>(closeBtn.y + 8.0f), 20, RAYWHITE);

    const Rectangle resBar{ panel.x + 22.0f, panel.y + 76.0f, panel.width - 44.0f, 32.0f };
    DrawRectangleRounded(resBar, 0.25f, 6, Color{ 15, 29, 24, 240 });
    ::DrawRectangleRoundedLinesEx(resBar, 0.25f, 6, 1.0f, Color{ 90, 145, 118, 140 });
    DrawText(
        TextFormat("Or : %d    |    Bois : %d    |    Pierre : %d    |    Nourriture : %d", gold, wood, stone, totalFood),
        static_cast<int>(resBar.x + 14.0f),
        static_cast<int>(resBar.y + 9.0f),
        14,
        Color{ 225, 238, 228, 255 }
    );

    const auto& units = ElfRangedUnitDatabase::GetAllUnits();
    const ElfRangedUnitInfo* hoveredInfo = nullptr;

    for (int i = 0; i < static_cast<int>(units.size()); ++i) {
        const auto& info = units[i];
        const Rectangle card = GetCardRect(i);
        const bool affordable =
            gold >= info.cost.gold &&
            wood >= info.cost.wood &&
            stone >= info.cost.stone &&
            totalFood >= info.cost.food;
        const bool hovered = CheckCollisionPointRec(mouse, card);
        if (hovered) {
            hoveredInfo = &info;
        }

        const Color cardBg = affordable ? (hovered ? kCardHover : kCardBg) : kCardLocked;
        const Color cardBorder = hovered
            ? kGoldSoft
            : (info.isElite ? kJadeAccent : Color{ 82, 148, 114, 220 });

        DrawRectangleRounded(card, 0.045f, 8, cardBg);
        ::DrawRectangleRoundedLinesEx(card, 0.045f, 8, hovered ? 2.2f : 1.4f, cardBorder);

        const Rectangle iconBox{ card.x + 14.0f, card.y + 14.0f, 54.0f, 54.0f };
        const size_t idx = static_cast<size_t>(info.type);
        if (iconsLoaded_ && idx < icons_.size() && icons_[idx].id != 0) {
            const Texture2D& tex = icons_[idx];
            DrawTexturePro(
                tex,
                Rectangle{ 0.0f, 0.0f, static_cast<float>(tex.width), static_cast<float>(tex.height) },
                iconBox,
                Vector2{ 0.0f, 0.0f },
                0.0f,
                WHITE
            );
            ::DrawRectangleRoundedLinesEx(iconBox, 0.16f, 6, 1.5f, cardBorder);
        } else {
            const Color badgeCol = info.isElite
                ? Color{ 38, 128, 142, 255 }
                : (i == 1 ? Color{ 34, 112, 82, 255 } : Color{ 52, 134, 76, 255 });
            DrawRectangleRounded(iconBox, 0.16f, 6, badgeCol);
            ::DrawRectangleRoundedLinesEx(iconBox, 0.16f, 6, 1.5f, RAYWHITE);
            const char glyph = !info.name.empty() ? info.name[0] : 'A';
            DrawText(TextFormat("%c", glyph), static_cast<int>(iconBox.x + 19.0f), static_cast<int>(iconBox.y + 16.0f), 24, RAYWHITE);
        }

        DrawText(info.name.c_str(), static_cast<int>(card.x + 78.0f), static_cast<int>(card.y + 15.0f), 18, affordable ? kGoldSoft : LIGHTGRAY);

        const Rectangle roleTag{ card.x + 78.0f, card.y + 41.0f, card.width - 92.0f, 22.0f };
        DrawRectangleRounded(roleTag, 0.35f, 6, info.isElite ? Color{ 28, 72, 84, 240 } : Color{ 26, 62, 46, 240 });
        DrawText(
            info.roleLabel.c_str(),
            static_cast<int>(roleTag.x + 10.0f),
            static_cast<int>(roleTag.y + 4.0f),
            13,
            info.isElite ? kJadeAccent : Color{ 175, 232, 196, 255 }
        );

        DrawText(info.description.c_str(), static_cast<int>(card.x + 14.0f), static_cast<int>(card.y + 80.0f), 13, Color{ 205, 224, 214, 255 });

        const Rectangle statsBox{ card.x + 14.0f, card.y + 118.0f, card.width - 28.0f, 92.0f };
        DrawRectangleRounded(statsBox, 0.08f, 6, kStatBoxBg);
        ::DrawRectangleRoundedLinesEx(statsBox, 0.08f, 6, 1.0f, Color{ 75, 125, 102, 130 });

        DrawText(
            TextFormat("ATQ %d   |   Portee %.0f   |   Cadence %.2fs", info.stats.damage, info.stats.range, info.stats.attackCooldown),
            static_cast<int>(statsBox.x + 10.0f),
            static_cast<int>(statsBox.y + 9.0f),
            13,
            RAYWHITE
        );

        const float pene01 = std::clamp(info.stats.armorPenetration, 0.0f, 1.0f);
        const float range01 = std::clamp(info.stats.range / 360.0f, 0.0f, 1.0f);

        DrawText(TextFormat("Pene %.0f%%", pene01 * 100.0f), static_cast<int>(statsBox.x + 10.0f), static_cast<int>(statsBox.y + 34.0f), 12, kGoldSoft);
        DrawProgressBar(Rectangle{ statsBox.x + 10.0f, statsBox.y + 50.0f, (statsBox.width - 30.0f) * 0.5f, 8.0f }, pene01, kGoldBorder);

        DrawText(TextFormat("Allonge %.0f", info.stats.range), static_cast<int>(statsBox.x + statsBox.width * 0.5f + 6.0f), static_cast<int>(statsBox.y + 34.0f), 12, kJadeAccent);
        DrawProgressBar(Rectangle{ statsBox.x + statsBox.width * 0.5f + 6.0f, statsBox.y + 50.0f, (statsBox.width - 30.0f) * 0.5f, 8.0f }, range01, kJadeAccent);

        const int maxCap = ComputeMaxAffordable(info, gold, wood, stone, totalFood);
        DrawText(
            affordable ? TextFormat("Statut : Pret (max %d)", maxCap) : "Statut : Ressources manquantes",
            static_cast<int>(statsBox.x + 10.0f),
            static_cast<int>(statsBox.y + 67.0f),
            12,
            affordable ? kJadeAccent : Color{ 235, 110, 100, 255 }
        );

        float costY = statsBox.y + statsBox.height + 10.0f;
        const auto drawCostLine = [&](const char* label, int costVal, int currentVal, Color okColor) {
            if (costVal <= 0) return;
            const bool ok = currentVal >= costVal;
            const char* line = ok
                ? TextFormat("%s : %d  (reste %d)", label, costVal, currentVal - costVal)
                : TextFormat("%s : %d  (manque %d)", label, costVal, costVal - currentVal);
            DrawText(line, static_cast<int>(card.x + 16.0f), static_cast<int>(costY), 13, ok ? okColor : Color{ 235, 105, 95, 255 });
            costY += 18.0f;
        };

        drawCostLine("Or", info.cost.gold, gold, kGoldSoft);
        drawCostLine("Bois", info.cost.wood, wood, Color{ 215, 175, 92, 255 });
        drawCostLine("Pierre", info.cost.stone, stone, Color{ 195, 210, 220, 255 });
        drawCostLine("Nourr.", info.cost.food, totalFood, kJadeAccent);

        const Rectangle recruitBtn{ card.x + 14.0f, card.y + card.height - 44.0f, card.width - 28.0f, 32.0f };
        const bool hoverBtn = CheckCollisionPointRec(mouse, recruitBtn);
        const Color btnCol = !affordable
            ? Color{ 58, 52, 56, 220 }
            : ((hovered || hoverBtn) ? Color{ 68, 198, 126, 255 } : Color{ 44, 152, 96, 245 });

        DrawRectangleRounded(recruitBtn, 0.16f, 6, btnCol);
        ::DrawRectangleRoundedLinesEx(recruitBtn, 0.16f, 6, 1.2f, affordable ? kGoldSoft : GRAY);
        const char* btnText = TextFormat("Former [%d]", i + 1);
        const int btnW = MeasureText(btnText, 15);
        DrawText(
            btnText,
            static_cast<int>(recruitBtn.x + (recruitBtn.width - static_cast<float>(btnW)) * 0.5f),
            static_cast<int>(recruitBtn.y + 8.0f),
            15,
            affordable ? Color{ 10, 24, 16, 255 } : LIGHTGRAY
        );
    }

    DrawQueueBar(panel);

    if (feedbackTimer_ > 0.0f && !feedbackMessage_.empty()) {
        DrawText(
            feedbackMessage_.c_str(),
            static_cast<int>(panel.x + 24.0f),
            static_cast<int>(panel.y + panel.height - 40.0f),
            15,
            kGoldSoft
        );
    }

    if (hoveredInfo != nullptr) {
        constexpr float tipW = 305.0f;
        constexpr float tipH = 124.0f;
        float tipX = mouse.x + 18.0f;
        float tipY = mouse.y + 18.0f;
        if (tipX + tipW > static_cast<float>(screenWidth_) - 12.0f) {
            tipX = mouse.x - tipW - 18.0f;
        }
        if (tipY + tipH > static_cast<float>(screenHeight_) - 12.0f) {
            tipY = mouse.y - tipH - 18.0f;
        }

        const Rectangle tip{ tipX, tipY, tipW, tipH };
        DrawRectangleRounded(tip, 0.1f, 6, kTooltipBg);
        ::DrawRectangleRoundedLinesEx(tip, 0.1f, 6, 1.6f, kGoldSoft);
        DrawText(hoveredInfo->name.c_str(), static_cast<int>(tip.x + 12.0f), static_cast<int>(tip.y + 10.0f), 16, kGoldSoft);
        DrawText(
            TextFormat("Degats : %d  |  Portee : %.0f px", hoveredInfo->stats.damage, hoveredInfo->stats.range),
            static_cast<int>(tip.x + 12.0f),
            static_cast<int>(tip.y + 34.0f),
            13,
            RAYWHITE
        );
        DrawText(
            TextFormat("Cadence : %.2fs  |  Pene : %.0f%%", hoveredInfo->stats.attackCooldown, hoveredInfo->stats.armorPenetration * 100.0f),
            static_cast<int>(tip.x + 12.0f),
            static_cast<int>(tip.y + 56.0f),
            13,
            kJadeAccent
        );
        DrawText(
            TextFormat("Cout : %d Or / %d Bois / %d Pierre / %d Nourr.", hoveredInfo->cost.gold, hoveredInfo->cost.wood, hoveredInfo->cost.stone, hoveredInfo->cost.food),
            static_cast<int>(tip.x + 12.0f),
            static_cast<int>(tip.y + 78.0f),
            12,
            kGoldSoft
        );
        DrawText(
            hoveredInfo->isElite ? "Rang : Garde d'elite elfique" : "Rang : Archer des forets",
            static_cast<int>(tip.x + 12.0f),
            static_cast<int>(tip.y + 98.0f),
            12,
            Color{ 205, 225, 215, 255 }
        );
    }
}