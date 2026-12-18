//
// Created by pmboulnois on 20/11/2026.
//
#include "RangedUnitShop.h"
#include <algorithm>
#include <cstdio>
#include "RangedUnitSystem.h"
#include "cmake-build-debug/_deps/raylib-src/src/raylib.h"

RangedUnitShop::RangedUnitShop(int screenWidth, int screenHeight)
    : screenWidth_(screenWidth), screenHeight_(screenHeight) {}

bool RangedUnitShop::CanAffordUnit(RangedUnitType type, int gold, int wood, int stone, int totalFood) const {
    if (type == RangedUnitType::COUNT) return false;
    const UnitCost& cost = RangedUnitDatabase::GetInfo(type).cost;
    return gold >= cost.gold &&
           wood >= cost.wood &&
           stone >= cost.stone &&
           totalFood >= cost.food;
}

void RangedUnitShop::SpendCost(const UnitCost& cost, int& gold, int& wood, int& stone, int& food) const {
    gold = std::max(0, gold - cost.gold);
    wood = std::max(0, wood - cost.wood);
    stone = std::max(0, stone - cost.stone);
    food = std::max(0, food - cost.food);
}

bool RangedUnitShop::TryRecruitUnit(
    RangedUnitType type,
    RangedUnitSystem& unitSystem,
    Vector2 spawnPos,
    int& gold,
    int& wood,
    int& stone,
    int& food
) const {
    if (type == RangedUnitType::COUNT) return false;

    const RangedUnitInfo& info = RangedUnitDatabase::GetInfo(type);
    const int totalFood = food; // Si tu gères le pain séparément dans main.cpp, passe totalFood ou gère-le avant appel

    if (!CanAffordUnit(type, gold, wood, stone, totalFood)) {
        printf("Ressources insuffisantes pour recruter : %s\n", info.name.c_str());
        return false;
    }

    SpendCost(info.cost, gold, wood, stone, food);
    RangedFaction TODO;
    unitSystem.SpawnUnit(spawnPos, type, TODO);
    printf("Unité recrutée : %s\n", info.name.c_str());
    return true;
}

Rectangle RangedUnitShop::GetPanelRect() const {
    const float panelW = 540.0f;
    const float panelH = 380.0f;
    return {
        (static_cast<float>(screenWidth_) - panelW) * 0.5f,
        (static_cast<float>(screenHeight_) - panelH) * 0.5f,
        panelW,
        panelH
    };
}

Rectangle RangedUnitShop::GetCardRect(int index) const {
    const Rectangle panel = GetPanelRect();
    const float marginX = 20.0f;
    const float startY = panel.y + 52.0f;
    const float cardH = 54.0f;
    const float gap = 8.0f;

    return {
        panel.x + marginX,
        startY + static_cast<float>(index) * (cardH + gap),
        panel.width - marginX * 2.0f,
        cardH
    };
}

RangedUnitType RangedUnitShop::HandleInput(
    Vector2 mouse,
    RangedUnitSystem& unitSystem,
    int& gold,
    int& wood,
    int& stone,
    int& food,
    int totalFood
) {
    if (!isOpen_) return RangedUnitType::COUNT;

    if (IsKeyPressed(KEY_ESCAPE)) {
        isOpen_ = false;
        return RangedUnitType::COUNT;
    }

    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        return RangedUnitType::COUNT;
    }

    const Rectangle panel = GetPanelRect();
    if (!CheckCollisionPointRec(mouse, panel)) {
        isOpen_ = false;
        return RangedUnitType::COUNT;
    }

    const auto& units = RangedUnitDatabase::GetAllUnits();
    for (int i = 0; i < static_cast<int>(units.size()); ++i) {
        const Rectangle card = GetCardRect(i);
        if (CheckCollisionPointRec(mouse, card)) {
            const RangedUnitType type = units[i].type;
            if (!CanAffordUnit(type, gold, wood, stone, totalFood)) {
                printf("Ressources insuffisantes pour : %s\n", units[i].name.c_str());
                return RangedUnitType::COUNT;
            }
            SpendCost(units[i].cost, gold, wood, stone, food);
            RangedFaction TODO;
            unitSystem.SpawnUnit(spawnPosition_, type, TODO);
            printf("Recrutement réussi : %s\n", units[i].name.c_str());
            return type;
        }
    }

    return RangedUnitType::COUNT;
}

void RangedUnitShop::Draw(Vector2 mouse, int gold, int wood, int stone, int totalFood) const {
    if (!isOpen_) return;

    const Rectangle panel = GetPanelRect();
    DrawRectangle(0, 0, screenWidth_, screenHeight_, Color{ 0, 0, 0, 120 });
    DrawRectangleRounded(panel, 0.06f, 8, Color{ 20, 24, 33, 245 });
    DrawRectangleRoundedLinesEx(panel, 0.06f, 8, 2.0f, GOLD);

    DrawText("RECRUTEMENT — UNITÉS À DISTANCE", static_cast<int>(panel.x) + 20, static_cast<int>(panel.y) + 16, 18, GOLD);
    DrawText("[Échap ou clic dehors pour fermer]", static_cast<int>(panel.x) + 290, static_cast<int>(panel.y) + 20, 12, LIGHTGRAY);

    const auto& units = RangedUnitDatabase::GetAllUnits();
    for (int i = 0; i < static_cast<int>(units.size()); ++i) {
        const auto& info = units[i];
        const Rectangle card = GetCardRect(i);
        const bool affordable = CanAffordUnit(info.type, gold, wood, stone, totalFood);
        const bool hovered = CheckCollisionPointRec(mouse, card);

        Color bgColor = affordable
            ? (hovered ? Color{ 55, 72, 102, 255 } : Color{ 34, 42, 58, 240 })
            : Color{ 45, 32, 36, 220 };

        DrawRectangleRounded(card, 0.15f, 6, bgColor);
        DrawRectangleRoundedLinesEx(card, 0.15f, 6, 1.0f, affordable ? Color{ 212, 175, 55, 220 } : GRAY);

        DrawText(info.name.c_str(), static_cast<int>(card.x) + 12, static_cast<int>(card.y) + 8, 15, affordable ? RAYWHITE : GRAY);
        DrawText(
            TextFormat("Dégâts: %d | Portée: %.0f | Péné: %.0f%%",
                       info.stats.damage, info.stats.range, info.stats.armorPenetration * 100.0f),
            static_cast<int>(card.x) + 12,
            static_cast<int>(card.y) + 30,
            12,
            LIGHTGRAY
        );

        DrawText(
            TextFormat("Or:%d Bois:%d Pier:%d Nour:%d",
                       info.cost.gold, info.cost.wood, info.cost.stone, info.cost.food),
            static_cast<int>(card.x) + 265,
            static_cast<int>(card.y) + 18,
            12,
            affordable ? YELLOW : RED
        );
    }
}