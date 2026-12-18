//
// Created for Chaos Marauder Barracks UI
//
#include "ChaosMarauderInterfaceManager.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <utility>

namespace {

float Clamp01(float v) {
    return std::clamp(v, 0.0f, 1.0f);
}

float EaseOutCubic(float t) {
    const float inv = 1.0f - Clamp01(t);
    return 1.0f - inv * inv * inv;
}

Color VariantAccentColor(ChaosMarauderType type) {
    switch (type) {
        case ChaosMarauderType::BLOOD_MARAUDER:
            return Color{ 165, 50, 210, 255 };
        case ChaosMarauderType::BLOOD_REAVER_RAIDER:
            return Color{ 210, 45, 85, 255 };
        case ChaosMarauderType::BLOOD_BERSERKER:
            return Color{ 235, 35, 45, 255 };
        case ChaosMarauderType::RAGGED_FANATIC:
            return Color{ 125, 85, 155, 255 };
        default:
            return Color{ 180, 60, 220, 255 };
    }
}

} // namespace

ChaosMarauderInterfaceManager::ChaosMarauderInterfaceManager(int screenWidth, int screenHeight)
    : screenWidth_(std::max(640, screenWidth)),
      screenHeight_(std::max(480, screenHeight)) {
    icons_.fill(Texture2D{});
}

ChaosMarauderInterfaceManager::~ChaosMarauderInterfaceManager() {
    UnloadIcons();
    UnloadCustomFont();
}

void ChaosMarauderInterfaceManager::SetScreenSize(int width, int height) {
    screenWidth_ = std::max(640, width);
    screenHeight_ = std::max(480, height);
}

bool ChaosMarauderInterfaceManager::LoadCustomFont(const std::string& fontPath, int baseFontSize) {
    UnloadCustomFont();
    baseFontSize_ = std::max(14, baseFontSize);
    Font loaded = LoadFontEx(fontPath.c_str(), baseFontSize_, nullptr, 0);
    if (loaded.texture.id == 0) {
        hasCustomFont_ = false;
        return false;
    }
    SetTextureFilter(loaded.texture, TEXTURE_FILTER_BILINEAR);
    customFont_ = loaded;
    hasCustomFont_ = true;
    return true;
}

void ChaosMarauderInterfaceManager::UnloadCustomFont() {
    if (hasCustomFont_ && customFont_.texture.id != 0) {
        UnloadFont(customFont_);
    }
    customFont_ = Font{};
    hasCustomFont_ = false;
}

void ChaosMarauderInterfaceManager::LoadIcons(const std::string& folderPath) {
    UnloadIcons();

    const std::array<std::string, static_cast<size_t>(ChaosMarauderType::COUNT)> paths = {
        folderPath + "/icon_blood_marauder.png",
        folderPath + "/icon_blood_reaver_raider.png",
        folderPath + "/icon_blood_berserker.png",
        folderPath + "/icon_ragged_fanatic.png"
    };

    for (size_t i = 0; i < paths.size(); ++i) {
        Texture2D tex = LoadTexture(paths[i].c_str());
        if (tex.id != 0) {
            SetTextureFilter(tex, TEXTURE_FILTER_BILINEAR);
        }
        icons_[i] = tex;
    }

    iconsLoaded_ = true;
}

void ChaosMarauderInterfaceManager::UnloadIcons() {
    if (!iconsLoaded_) {
        return;
    }
    for (Texture2D& tex : icons_) {
        if (tex.id != 0) {
            UnloadTexture(tex);
            tex = Texture2D{};
        }
    }
    iconsLoaded_ = false;
}

void ChaosMarauderInterfaceManager::OpenAt(Vector2 buildingPos) {
    buildingPos_ = buildingPos;
    spawnPos_ = { buildingPos.x, buildingPos.y + 42.0f };
    isOpen_ = true;
    pickingRallyPoint_ = false;
}

void ChaosMarauderInterfaceManager::Close() {
    isOpen_ = false;
    pickingRallyPoint_ = false;
}

void ChaosMarauderInterfaceManager::SetOpen(bool cond) {
    if (cond) {
        if (buildingPos_.x == 0.0f && buildingPos_.y == 0.0f) {
            spawnPos_ = { static_cast<float>(screenWidth_) * 0.5f, static_cast<float>(screenHeight_) * 0.5f };
        }
        isOpen_ = true;
    } else {
        Close();
    }
}

bool ChaosMarauderInterfaceManager::CanAfford(const ChaosMarauderCost& cost, int gold, int wood, int stone, int totalFood) {
    return gold >= cost.gold &&
           wood >= cost.wood &&
           stone >= cost.stone &&
           totalFood >= cost.food;
}

void ChaosMarauderInterfaceManager::TriggerRecruit(int index, int gold, int wood, int stone, int totalFood) {
    const auto& variants = ChaosMarauderDatabase::GetAllVariants();
    if (index < 0 || index >= static_cast<int>(variants.size())) {
        return;
    }

    const ChaosMarauderInfo& info = variants[static_cast<size_t>(index)];
    if (!CanAfford(info.cost, gold, wood, stone, totalFood)) {
        feedbackMessage_ = "Ressources insuffisantes pour " + info.name;
        feedbackTimer_ = 2.0f;
        return;
    }

    lastRecruitedIndex_ = index;
    flashTimer_ = 0.35f;
    feedbackMessage_ = info.name + " mobilise !";
    feedbackTimer_ = 2.0f;

    const float animOffsetY = (1.0f - EaseOutCubic(openAnim_)) * 24.0f;
    const Rectangle card = GetCardRect(index, animOffsetY);
    const Rectangle btn = GetActionButtonRect(card);
    SpawnRecruitEffects(card, btn);

    if (onRecruit_) {
        onRecruit_(info.type, spawnPos_);
    }
}

void ChaosMarauderInterfaceManager::SpawnRecruitEffects(const Rectangle& card, const Rectangle& btn) {
    const Vector2 center{ btn.x + btn.width * 0.5f, btn.y + btn.height * 0.5f };
    for (int i = 0; i < 14; ++i) {
        const float angle = (6.2831853f * static_cast<float>(i)) / 14.0f + 0.15f * static_cast<float>(i % 3);
        const float speed = 45.0f + static_cast<float>((i * 19) % 75);
        SparkParticle p;
        p.pos = center;
        p.vel = { std::cos(angle) * speed, std::sin(angle) * speed - 15.0f };
        p.life = 0.0f;
        p.maxLife = 0.35f + 0.03f * static_cast<float>(i % 5);
        p.size = 2.5f + static_cast<float>(i % 3);
        sparks_.push_back(p);
    }
    (void)card;
}

Rectangle ChaosMarauderInterfaceManager::GetPanelRect(float animOffsetY) const {
    const float width = std::min(540.0f, static_cast<float>(screenWidth_) - 40.0f);
    const float height = 430.0f;
    const float x = (static_cast<float>(screenWidth_) - width) * 0.5f;
    const float y = (static_cast<float>(screenHeight_) - height) * 0.5f - 20.0f + animOffsetY;
    return Rectangle{ x, y, width, height };
}

Rectangle ChaosMarauderInterfaceManager::GetCloseButtonRect() const {
    const Rectangle panel = GetPanelRect(0.0f);
    return Rectangle{ panel.x + panel.width - 38.0f, panel.y + 12.0f, 26.0f, 26.0f };
}

Rectangle ChaosMarauderInterfaceManager::GetRallyButtonRect() const {
    const Rectangle panel = GetPanelRect(0.0f);
    return Rectangle{ panel.x + panel.width - 178.0f, panel.y + 12.0f, 132.0f, 26.0f };
}

Rectangle ChaosMarauderInterfaceManager::GetCardRect(int index, float animOffsetY) const {
    const Rectangle panel = GetPanelRect(animOffsetY);
    const float padX = 16.0f;
    const float startY = panel.y + 54.0f;
    const float cardHeight = 76.0f;
    const float gapY = 8.0f;
    return Rectangle{
        panel.x + padX,
        startY + static_cast<float>(index) * (cardHeight + gapY),
        panel.width - padX * 2.0f,
        cardHeight
    };
}

Rectangle ChaosMarauderInterfaceManager::GetActionButtonRect(const Rectangle& card) {
    const float btnWidth = 104.0f;
    const float btnHeight = 34.0f;
    return Rectangle{
        card.x + card.width - btnWidth - 12.0f,
        card.y + (card.height - btnHeight) * 0.5f,
        btnWidth,
        btnHeight
    };
}

bool ChaosMarauderInterfaceManager::HandleInput(Vector2 mouse, const int& gold, const int& wood, const int& stone, const int& totalFood) {
    if (pickingRallyPoint_) {
        if (IsKeyPressed(KEY_ESCAPE)) {
            pickingRallyPoint_ = false;
            return true;
        }
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            rallyPos_ = mouse;
            hasCustomRally_ = true;
            pickingRallyPoint_ = false;
            feedbackMessage_ = "Point de ralliement defini";
            feedbackTimer_ = 1.6f;
            if (onRallyPoint_) {
                onRallyPoint_(rallyPos_);
            }
            return true;
        }
        return true;
    }

    if (!isOpen_) {
        return false;
    }

    if (IsKeyPressed(KEY_ESCAPE)) {
        Close();
        return true;
    }

    if (!IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        return true;
    }

    const float animOffsetY = (1.0f - EaseOutCubic(openAnim_)) * 24.0f;
    const Rectangle panel = GetPanelRect(animOffsetY);
    const Rectangle closeBtn = GetCloseButtonRect();
    const Rectangle rallyBtn = GetRallyButtonRect();

    if (CheckCollisionPointRec(mouse, closeBtn)) {
        Close();
        return true;
    }

    if (CheckCollisionPointRec(mouse, rallyBtn)) {
        pickingRallyPoint_ = true;
        feedbackMessage_ = "Cliquez sur la carte pour placer le ralliement";
        feedbackTimer_ = 2.5f;
        return true;
    }

    const auto& variants = ChaosMarauderDatabase::GetAllVariants();
    for (int i = 0; i < static_cast<int>(variants.size()); ++i) {
        const Rectangle card = GetCardRect(i, animOffsetY);
        const Rectangle btn = GetActionButtonRect(card);
        if (CheckCollisionPointRec(mouse, btn) || CheckCollisionPointRec(mouse, card)) {
            TriggerRecruit(i, gold, wood, stone, totalFood);
            return true;
        }
    }

    if (!CheckCollisionPointRec(mouse, panel)) {
        Close();
        return true;
    }

    return true;
}

void ChaosMarauderInterfaceManager::Update(float dt) {
    if (dt <= 0.0f) {
        return;
    }

    const float targetAnim = isOpen_ ? 1.0f : 0.0f;
    const float animSpeed = 7.5f;
    if (openAnim_ < targetAnim) {
        openAnim_ = std::min(targetAnim, openAnim_ + dt * animSpeed);
    } else if (openAnim_ > targetAnim) {
        openAnim_ = std::max(targetAnim, openAnim_ - dt * animSpeed);
    }

    if (feedbackTimer_ > 0.0f) {
        feedbackTimer_ = std::max(0.0f, feedbackTimer_ - dt);
        if (feedbackTimer_ == 0.0f) {
            feedbackMessage_.clear();
        }
    }

    if (flashTimer_ > 0.0f) {
        flashTimer_ = std::max(0.0f, flashTimer_ - dt);
        if (flashTimer_ == 0.0f) {
            lastRecruitedIndex_ = -1;
        }
    }

    for (SparkParticle& p : sparks_) {
        p.life += dt;
        p.pos.x += p.vel.x * dt;
        p.pos.y += p.vel.y * dt;
        p.vel.y += 140.0f * dt;
    }
    sparks_.erase(
        std::remove_if(sparks_.begin(), sparks_.end(), [](const SparkParticle& p) {
            return p.life >= p.maxLife;
        }),
        sparks_.end()
    );
}

void ChaosMarauderInterfaceManager::Draw(Vector2 mouse, const int& gold, const int& wood, const int& stone, const int& totalFood) const {
    if (!IsOpen() && sparks_.empty()) {
        return;
    }

    const float eased = EaseOutCubic(openAnim_);
    const float animOffsetY = (1.0f - eased) * 24.0f;
    const Rectangle panel = GetPanelRect(animOffsetY);

    if (IsOpen()) {
        DrawRectangle(0, 0, screenWidth_, screenHeight_, Color{ 8, 5, 12, static_cast<unsigned char>(120.0f * eased) });

        DrawRectangleRec(panel, Color{ 20, 14, 28, static_cast<unsigned char>(242.0f * eased) });
        DrawRectangleLinesEx(panel, 2.0f, Color{ 160, 48, 200, static_cast<unsigned char>(255.0f * eased) });

        DrawTextExSafe("CASERNE DU CHAOS - MARAUDEURS SANGLANTS",
                       { panel.x + 16.0f, panel.y + 15.0f },
                       18.0f,
                       1.0f,
                       Color{ 235, 145, 255, 255 });

        const Rectangle rallyBtn = GetRallyButtonRect();
        const bool rallyHover = CheckCollisionPointRec(mouse, rallyBtn);
        DrawRectangleRec(rallyBtn, rallyHover ? Color{ 85, 32, 110, 255 } : Color{ 48, 24, 66, 255 });
        DrawRectangleLinesEx(rallyBtn, 1.5f, Color{ 195, 85, 235, 255 });
        DrawCenteredTextSafe("Ralliement", rallyBtn, 13.0f, RAYWHITE);

        const Rectangle closeBtn = GetCloseButtonRect();
        const bool closeHover = CheckCollisionPointRec(mouse, closeBtn);
        DrawRectangleRec(closeBtn, closeHover ? Color{ 165, 30, 50, 255 } : Color{ 55, 22, 35, 255 });
        DrawRectangleLinesEx(closeBtn, 1.5f, Color{ 220, 80, 105, 255 });
        DrawCenteredTextSafe("X", closeBtn, 14.0f, RAYWHITE);

        const auto& variants = ChaosMarauderDatabase::GetAllVariants();
        const ChaosMarauderInfo* hoveredInfo = nullptr;
        bool hoveredAffordable = false;

        for (int i = 0; i < static_cast<int>(variants.size()); ++i) {
            const ChaosMarauderInfo& info = variants[static_cast<size_t>(i)];
            const Rectangle card = GetCardRect(i, animOffsetY);
            const Rectangle btn = GetActionButtonRect(card);
            const bool cardHover = CheckCollisionPointRec(mouse, card);
            const bool btnHover = CheckCollisionPointRec(mouse, btn);
            const bool affordable = CanAfford(info.cost, gold, wood, stone, totalFood);
            const bool flashed = (i == lastRecruitedIndex_ && flashTimer_ > 0.0f);
            const Color accent = VariantAccentColor(info.type);

            Color cardBg = cardHover ? Color{ 42, 26, 56, 255 } : Color{ 28, 20, 38, 245 };
            if (flashed) {
                cardBg = Color{ 90, 28, 115, 255 };
            }

            DrawRectangleRec(card, cardBg);
            DrawRectangleLinesEx(card, cardHover ? 2.0f : 1.2f, cardHover ? accent : Color{ 95, 58, 120, 220 });

            const Rectangle iconBox{ card.x + 10.0f, card.y + 11.0f, 54.0f, 54.0f };
            DrawRectangleRec(iconBox, Color{ 16, 12, 22, 255 });
            DrawRectangleLinesEx(iconBox, 1.5f, accent);

            const size_t idx = static_cast<size_t>(info.type);
            if (idx < icons_.size() && icons_[idx].id != 0) {
                const Texture2D& tex = icons_[idx];
                const Rectangle src{ 0.0f, 0.0f, static_cast<float>(tex.width), static_cast<float>(tex.height) };
                const Rectangle dst{ iconBox.x + 3.0f, iconBox.y + 3.0f, iconBox.width - 6.0f, iconBox.height - 6.0f };
                DrawTexturePro(tex, src, dst, { 0.0f, 0.0f }, 0.0f, WHITE);
            } else {
                DrawCircle(static_cast<int>(iconBox.x + iconBox.width * 0.5f),
                           static_cast<int>(iconBox.y + iconBox.height * 0.5f),
                           16.0f,
                           accent);
            }

            const float textX = iconBox.x + iconBox.width + 12.0f;
            const float maxTextWidth = btn.x - textX - 10.0f;

            DrawTextExSafe(info.name.c_str(), { textX, card.y + 8.0f }, 15.0f, 0.8f, RAYWHITE);
            DrawWrappedDescriptionSafe(info.role, textX, card.y + 26.0f, maxTextWidth, 12.0f, Color{ 205, 195, 215, 255 });

            char costBuf[96];
            std::snprintf(costBuf, sizeof(costBuf), "Or:%d  Bois:%d  Pierre:%d  Nour:%d",
                          info.cost.gold, info.cost.wood, info.cost.stone, info.cost.food);
            DrawTextExSafe(costBuf,
                           { textX, card.y + 54.0f },
                           11.5f,
                           0.6f,
                           affordable ? Color{ 240, 195, 95, 255 } : Color{ 225, 85, 95, 255 });

            Color btnColor = affordable
                ? (btnHover ? Color{ 165, 38, 95, 255 } : Color{ 125, 25, 75, 255 })
                : Color{ 48, 42, 54, 220 };
            DrawRectangleRec(btn, btnColor);
            DrawRectangleLinesEx(btn, 1.5f, affordable ? Color{ 240, 95, 155, 255 } : Color{ 95, 85, 105, 200 });
            DrawCenteredTextSafe("Recruter", btn, 13.0f, affordable ? RAYWHITE : Color{ 140, 135, 145, 255 });

            if (cardHover) {
                hoveredInfo = &info;
                hoveredAffordable = affordable;
            }
        }

        char footerBuf[128];
        std::snprintf(footerBuf, sizeof(footerBuf), "Actifs: %d | Or: %d | Bois: %d | Pierre: %d | Nour: %d",
                      deployedCount_, gold, wood, stone, totalFood);
        DrawTextExSafe(footerBuf,
                       { panel.x + 16.0f, panel.y + panel.height - 26.0f },
                       12.5f,
                       0.6f,
                       Color{ 195, 180, 210, 255 });

        if (!feedbackMessage_.empty()) {
            DrawTextExSafe(feedbackMessage_.c_str(),
                           { panel.x + 16.0f, panel.y + panel.height + 8.0f },
                           14.0f,
                           0.8f,
                           Color{ 255, 165, 195, 255 });
        }

        if (hoveredInfo != nullptr) {
            DrawHoverTooltip(mouse, *hoveredInfo, hoveredAffordable);
        }
    }

    for (const SparkParticle& p : sparks_) {
        const float alpha = Clamp01(1.0f - (p.life / p.maxLife));
        DrawCircleV(p.pos, p.size, Color{ 225, 65, 215, static_cast<unsigned char>(alpha * 255.0f) });
    }
}

void ChaosMarauderInterfaceManager::DrawWorldOverlay(Vector2 mouse) const {
    if (hasCustomRally_) {
        DrawCircleLinesV(rallyPos_, 14.0f, Color{ 210, 50, 220, 230 });
        DrawCircleV(rallyPos_, 4.0f, Color{ 230, 40, 75, 255 });
    }

    if (pickingRallyPoint_) {
        DrawCircleLinesV(mouse, 16.0f, Color{ 240, 90, 255, 255 });
        DrawText("Clic gauche: Ralliement | Echap: Annuler",
                 static_cast<int>(mouse.x) + 18,
                 static_cast<int>(mouse.y) - 10,
                 14,
                 Color{ 255, 190, 255, 255 });
    }
}

void ChaosMarauderInterfaceManager::DrawTextExSafe(const char* text, Vector2 pos, float fontSize, float spacing, Color color) const {
    if (text == nullptr) {
        return;
    }
    if (hasCustomFont_ && customFont_.texture.id != 0) {
        DrawTextEx(customFont_, text, pos, fontSize, spacing, color);
    } else {
        DrawText(text, static_cast<int>(pos.x), static_cast<int>(pos.y), static_cast<int>(fontSize), color);
    }
}

void ChaosMarauderInterfaceManager::DrawCenteredTextSafe(const char* text, Rectangle box, float fontSize, Color color) const {
    if (text == nullptr) {
        return;
    }
    Vector2 size{ 0.0f, 0.0f };
    if (hasCustomFont_ && customFont_.texture.id != 0) {
        size = MeasureTextEx(customFont_, text, fontSize, 0.8f);
    } else {
        size.x = static_cast<float>(MeasureText(text, static_cast<int>(fontSize)));
        size.y = fontSize;
    }

    const Vector2 pos{
        box.x + (box.width - size.x) * 0.5f,
        box.y + (box.height - size.y) * 0.5f
    };
    DrawTextExSafe(text, pos, fontSize, 0.8f, color);
}

void ChaosMarauderInterfaceManager::DrawWrappedDescriptionSafe(const std::string& text, float x, float y, float maxWidth, float fontSize, Color color) const {
    if (text.empty() || maxWidth <= 10.0f) {
        return;
    }

    std::string line;
    std::string word;
    float currentY = y;

    auto measure = [&](const std::string& s) -> float {
        if (hasCustomFont_ && customFont_.texture.id != 0) {
            return MeasureTextEx(customFont_, s.c_str(), fontSize, 0.6f).x;
        }
        return static_cast<float>(MeasureText(s.c_str(), static_cast<int>(fontSize)));
    };

    for (size_t i = 0; i <= text.size(); ++i) {
        const char c = (i < text.size()) ? text[i] : ' ';
        if (c == ' ' || c == '\n') {
            if (!word.empty()) {
                const std::string candidate = line.empty() ? word : (line + " " + word);
                if (measure(candidate) <= maxWidth) {
                    line = candidate;
                } else {
                    DrawTextExSafe(line.c_str(), { x, currentY }, fontSize, 0.6f, color);
                    currentY += fontSize + 2.0f;
                    line = word;
                }
                word.clear();
            }
            if (c == '\n' && !line.empty()) {
                DrawTextExSafe(line.c_str(), { x, currentY }, fontSize, 0.6f, color);
                currentY += fontSize + 2.0f;
                line.clear();
            }
        } else {
            word.push_back(c);
        }
    }

    if (!line.empty()) {
        DrawTextExSafe(line.c_str(), { x, currentY }, fontSize, 0.6f, color);
    }
}

void ChaosMarauderInterfaceManager::DrawHoverTooltip(Vector2 mouse, const ChaosMarauderInfo& info, bool affordable) const {
    const float width = 320.0f;
    const float height = 148.0f;
    float x = mouse.x + 16.0f;
    float y = mouse.y + 16.0f;

    if (x + width > static_cast<float>(screenWidth_) - 10.0f) {
        x = mouse.x - width - 16.0f;
    }
    if (y + height > static_cast<float>(screenHeight_) - 10.0f) {
        y = mouse.y - height - 16.0f;
    }
    x = std::max(10.0f, x);
    y = std::max(10.0f, y);

    const Rectangle box{ x, y, width, height };
    DrawRectangleRec(box, Color{ 15, 11, 22, 248 });
    DrawRectangleLinesEx(box, 1.5f, VariantAccentColor(info.type));

    DrawTextExSafe(info.name.c_str(), { x + 10.0f, y + 8.0f }, 14.5f, 0.8f, RAYWHITE);
    DrawWrappedDescriptionSafe(info.behavior, x + 10.0f, y + 28.0f, width - 20.0f, 11.5f, Color{ 220, 210, 230, 255 });
    DrawWrappedDescriptionSafe(info.visuals, x + 10.0f, y + 76.0f, width - 20.0f, 11.0f, Color{ 185, 150, 210, 255 });

    char statsBuf[96];
    std::snprintf(statsBuf, sizeof(statsBuf), "PV: %d | ATQ: %d | ARM: %d | %s",
                  info.stats.maxHealth,
                  info.stats.damage,
                  info.stats.armor,
                  affordable ? "Disponible" : "Manque ressources");
    DrawTextExSafe(statsBuf,
                   { x + 10.0f, y + height - 22.0f },
                   11.5f,
                   0.6f,
                   affordable ? Color{ 140, 235, 155, 255 } : Color{ 240, 100, 110, 255 });
}