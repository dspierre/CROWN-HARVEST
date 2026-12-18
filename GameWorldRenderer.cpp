#include "GameWorldRenderer.h"
#include "GameInputController.h"
#include "SpellGameController.h"
#include "TowerPlacementRule.h"
#include "TechnologyData.h"
#include "InterfaceCampagneNain.h"
#include "NainCampaignSystem.h"
#include "AssetStore.h"
#include "CavalryInterfaceElfe.h"
#include "CavalryUnitRenderer.h"
#include "CavalryUnitSystemElfe.h"
#include "HUD.h"
#include "RangedUnitRenderer.h"
#include <algorithm>
#include <cmath>

void DessinerOverlayElfesActif(GameState& state, float time, Vector2 mouse);

namespace {

void DrawFlourAndBreadInlineBadge(const GameState& state, float x, float y) {
    const char* label = TextFormat(
        "Farine: %d sacs | Pain: %d",
        state.flourSacks,
        state.bread
    );
    constexpr int fontSize = 15;
    const float textWidth = static_cast<float>(MeasureText(label, fontSize));
    const float pillWidth = std::max(195.0f, textWidth + 20.0f);
    constexpr float pillHeight = 26.0f;

    const Rectangle pillRect{ x, y, pillWidth, pillHeight };
    DrawRectangleRounded(pillRect, 0.25f, 8, Color{ 18, 22, 32, 240 });
    DrawRectangleRoundedLinesEx(pillRect, 0.25f, 8, 1.4f, Color{ 212, 168, 72, 235 });
    DrawText(label, static_cast<int>(x) + 10, static_cast<int>(y) + 5, fontSize, Color{ 245, 224, 155, 255 });
}

void DrawChaosMaterialsTopBar(const GameRenderContext& ctx, int gold, int wood, int stone, int lives) {
    const int skulls = std::max(0, ctx.chaosMaterials.skulls);
    const int favor = std::max(0, ctx.chaosMaterials.favor);
    const int threshold = std::max(1, ctx.chaosMaterials.summonThreshold);

    const float barX = 24.0f;
    const float barY = 74.0f;
    const float barWidth = std::min(960.0f, static_cast<float>(ctx.state.screenWidth) - 48.0f);
    constexpr float barHeight = 36.0f;

    const Rectangle barRect{ barX, barY, barWidth, barHeight };
    DrawRectangleRounded(barRect, 0.25f, 8, Color{ 16, 18, 26, 242 });
    DrawRectangleRoundedLinesEx(barRect, 0.25f, 8, 1.5f, Color{ 205, 55, 55, 245 });

    constexpr int fontSize = 15;
    const int textY = static_cast<int>(barY + (barHeight - static_cast<float>(fontSize)) * 0.5f);
    float cursorX = barX + 14.0f;
    constexpr float gap = 18.0f;

    auto drawItem = [&](const char* text, Color col) {
        DrawText(text, static_cast<int>(cursorX), textY, fontSize, col);
        cursorX += static_cast<float>(MeasureText(text, fontSize)) + gap;
    };

    auto drawSep = [&]() {
        DrawText("|", static_cast<int>(cursorX - gap * 0.5f), textY, fontSize, Color{ 120, 125, 140, 190 });
    };

    drawItem(TextFormat("Or: %d", gold), GOLD);
    drawSep();
    drawItem(TextFormat("Bois: %d", wood), Color{ 195, 140, 80, 255 });
    drawSep();
    drawItem(TextFormat("Pierre: %d", stone), LIGHTGRAY);
    drawSep();
    drawItem(TextFormat("Crane: %d", skulls), Color{ 235, 230, 220, 255 });
    drawSep();

    const bool ready = favor >= threshold;
    drawItem(
        TextFormat("Faveur: %d/%d", favor, threshold),
        ready ? Color{ 255, 85, 85, 255 } : Color{ 220, 115, 180, 255 }
    );
    drawSep();
    drawItem(TextFormat("Vies: %d", lives), Color{ 255, 140, 140, 255 });
}

void DrawMountedArcherArrow(Vector2 startPos, Vector2 targetPos, float timer, float duration) {
    if (timer <= 0.0f || duration <= 0.0f) {
        return;
    }

    const float progress = std::clamp(1.0f - (timer / duration), 0.0f, 1.0f);
    const float dx = targetPos.x - startPos.x;
    const float dy = targetPos.y - startPos.y;
    const float totalDist = std::sqrt(dx * dx + dy * dy);
    if (totalDist <= 1.0f) {
        return;
    }

    const float dirX = dx / totalDist;
    const float dirY = dy / totalDist;
    const float perpX = -dirY;
    const float perpY = dirX;

    // Position actuelle de la pointe de la flèche en vol
    const Vector2 tip{
        startPos.x + dx * progress,
        startPos.y + dy * progress
    };

    constexpr float shaftLength = 22.0f;
    const Vector2 tail{
        tip.x - dirX * shaftLength,
        tip.y - dirY * shaftLength
    };

    // Hampe en bois clair / ivoire
    DrawLineEx(tail, tip, 2.2f, Color{ 245, 232, 195, 255 });

    // Pointe de flèche métallique en triangle
    constexpr float headLength = 8.0f;
    constexpr float headHalfWidth = 4.5f;
    const Vector2 baseTip{
        tip.x - dirX * headLength,
        tip.y - dirY * headLength
    };
    const Vector2 leftWing{
        baseTip.x + perpX * headHalfWidth,
        baseTip.y + perpY * headHalfWidth
    };
    const Vector2 rightWing{
        baseTip.x - perpX * headHalfWidth,
        baseTip.y - perpY * headHalfWidth
    };
    DrawTriangle(tip, leftWing, rightWing, Color{ 220, 240, 255, 255 });

    // Empennage doré/elfique à l'arrière de la flèche
    constexpr float fletchOffset = 3.0f;
    constexpr float fletchSpread = 3.5f;
    const Vector2 fBase{
        tail.x + dirX * fletchOffset,
        tail.y + dirY * fletchOffset
    };
    DrawLineEx(
        tail,
        Vector2{ fBase.x + perpX * fletchSpread, fBase.y + perpY * fletchSpread },
        1.6f,
        GOLD
    );
    DrawLineEx(
        tail,
        Vector2{ fBase.x - perpX * fletchSpread, fBase.y - perpY * fletchSpread },
        1.6f,
        GOLD
    );
}

} // namespace

void GameWorldRenderer::RenderFrame(GameRenderContext& ctx) {
    const auto& s = ctx.state;
    const bool isChaosActive = s.IsChaosCampaign();
    int gold = s.gold;
    const int wood = s.wood;
    const int stone = s.stone;
    const int food = s.food;
    int lives = s.lives;

    BeginDrawing();
        ClearBackground(RAYWHITE);
        ctx.env.DrawBackgroundAndRiver(ctx.time);
        ctx.env.DrawPathAndBridge();
        ctx.enemyManager.Draw();
        ctx.towerManager.Draw(ctx.mouse, ctx.time, ctx.hud.GetSelectedTowerType());
        ctx.towerManager.DrawPlacedTowers(ctx.time, -1);
        ctx.buildingSystem.Draw(ctx.time, -1, true);
        ctx.env.DrawBasesAndScenery(ctx.time);
        ctx.env.DrawAtmosphere();
        ctx.spellInterfaceManager.DrawWorldEffects(
            ctx.mouse, ctx.spellSystem, ctx.spellInterfaceManager.GetSelectedSpell() != SpellType::COUNT
        );
        for (const auto& spellEffect : ctx.activeSpellEffects) {
            SpellGameController::DrawVisualEffect(spellEffect, ctx.time);
        }
        ctx.peasantManager.Draw(ctx.assets.peasantTexture, ctx.mouse, ctx.buildingSystem);
        ctx.peasantOrderPanel.DrawWorldIndicator(ctx.time, ctx.economyBridge.GetPeasants(), ctx.peasantManager);
        ctx.buildingSystem.Draw(ctx.mouse, ctx.env.GetResourceNodes());

        if (ctx.buildingSystem.IsPlacing()) {
            const TowerType previewTowerType = GameState::MapBuildingToTowerType(s.activePlacingBuildingType);
            if (previewTowerType != TowerType::NONE) {
                const bool ok = (s.lastPlacementResult == PlacementResult::VALID);
                const Color ringColor = ok ? Color{ 40, 200, 80, 170 } : Color{ 220, 45, 45, 190 };
                DrawCircleLines(static_cast<int>(ctx.mouse.x), static_cast<int>(ctx.mouse.y), 26.0f, ringColor);
                DrawText(TowerPlacementRule::GetPlacementResultMessage(s.lastPlacementResult),
                         static_cast<int>(ctx.mouse.x) + 16,
                         static_cast<int>(ctx.mouse.y) - 18,
                         15,
                         ok ? DARKGREEN : RED);
            }
        }

        ctx.arcaneWorldController.DrawSorcerers();
        ctx.unitSystem.Draw();
        ctx.rangedUnitRenderer.Draw(ctx.rangedUnitSystem, ctx.mouse, true);
        ctx.cavalryUnitRenderer.Draw(ctx.cavalryUnitSystem, ctx.mouse);
        ctx.buildingInterfaceManager.Draw(ctx.mouse);

        const bool isWaveActive = !ctx.enemyManager.GetEnemies().empty();
        ctx.hud.Draw(
            ctx.mouse,
            ctx.time,
            gold,
            lives,
            ctx.levelManager.GetCurrentWave() + 1,
            !ctx.levelManager.IsLevelFinished(),
            isWaveActive
        );

        if (isChaosActive) {
            DrawChaosMaterialsTopBar(ctx, gold, wood, stone, lives);
        } else {
            ArcaneWorldController::DrawResourceBar(
                ctx.mouse, gold, wood, stone, food, ctx.totalFood, s.wheat, ctx.activePeasants, lives, ctx.economyManager
            );
            const float badgeX = std::min(1060.0f, static_cast<float>(s.screenWidth) - 220.0f);
            DrawFlourAndBreadInlineBadge(s, badgeX, 77.0f);
        }

        ctx.peasantOrderPanel.DrawPanel(ctx.mouse, ctx.economyBridge.GetPeasants(), ctx.economyBridge.GetBuildings());

        if (ctx.activeResearch.type != TechnologyType::COUNT) {
            const auto& rInfo = TechnologyDatabase::GetInfo(ctx.activeResearch.type);
            DrawText(
                TextFormat("Recherche : %s (%.0f%%)", rInfo.name.c_str(), ctx.activeResearch.progress01 * 100.0f),
                20, 152, 14, GOLD
            );
        }
        if (ctx.waveActive) {
            DrawText("Vague en cours — materiaux en pause", 20, 174, 15, ORANGE);
        }
        if (ctx.enemyManager.GetEnemies().empty() && !ctx.intermission && lives > 0 && !ctx.levelManager.IsLevelFinished()) {
            constexpr Rectangle waveBtn = { 320.0f, 26.0f, 170.0f, 36.0f };
            const bool hoverWave = CheckCollisionPointRec(ctx.mouse, waveBtn);
            const Color btnColor = hoverWave ? DARKGREEN : Color{ 34, 139, 34, 255 };
            DrawRectangleRounded(waveBtn, 0.25f, 8, btnColor);
            DrawRectangleRoundedLinesEx(waveBtn, 0.25f, 8, 1.5f, GOLD);
            const char* waveLabel = s.wavesStarted ? "Vague suivante" : "Lancer la vague";
            const int tw = MeasureText(waveLabel, 14);
            DrawText(
                waveLabel,
                static_cast<int>(waveBtn.x + (waveBtn.width - static_cast<float>(tw)) * 0.5f),
                static_cast<int>(waveBtn.y) + 11,
                14,
                WHITE
            );
        }

        ctx.buildingShop.Draw(ctx.mouse, gold, wood, stone, ctx.totalFood);
        ctx.techTreeView.Draw(ctx.mouse);
        ctx.spellInterfaceManager.DrawUI(ctx.mouse, ctx.spellSystem, gold, stone, wood, food);
        ctx.rangerInterfaceManager.Draw(ctx.mouse, gold, wood, stone, ctx.totalFood);
        ctx.cavalryInterfaceManager.Draw(ctx.mouse, gold, wood, stone, ctx.totalFood);
        ctx.marketManager.Draw(ctx.mouse, gold, wood, stone, food);
        ctx.levelManager.HandleAndDrawIntermission(ctx.mouse, s.screenWidth, s.screenHeight, gold, lives);

        if (s.limitBannerTimer > 0.0f) {
            constexpr int bannerHeight = 36;
            constexpr int bannerY = 198;
            const char* bannerText = (s.limitBannerMessage != nullptr) ? s.limitBannerMessage : "";

            DrawRectangle(20, bannerY, std::min(620, s.screenWidth - 40), bannerHeight, Color{ 185, 25, 25, 225 });
            DrawRectangleLinesEx(
                Rectangle{
                    20.0f,
                    static_cast<float>(bannerY),
                    static_cast<float>(std::min(620, s.screenWidth - 40)),
                    static_cast<float>(bannerHeight)
                },
                2.0f,
                Color{ 255, 120, 120, 255 }
            );

            constexpr int fontSize = 18;
            DrawText(bannerText, 32, bannerY + (bannerHeight - fontSize) / 2, fontSize, WHITE);
        }

        if (lives <= 0) {
            DrawRectangle(0, 0, s.screenWidth, s.screenHeight, Color{ 10, 10, 15, 190 });
            const char* msg = "Defaite - Votre royaume est tombe";
            const int w = MeasureText(msg, 32);
            DrawText(msg, (s.screenWidth - w) / 2, s.screenHeight / 2 - 20, 32, RED);
        } else if (ctx.levelManager.IsLevelFinished()) {
            DrawRectangle(0, 0, s.screenWidth, s.screenHeight, Color{ 10, 20, 15, 180 });
            const char* msg = "Victoire ! Niveau termine";
            const int w = MeasureText(msg, 32);
            DrawText(msg, (s.screenWidth - w) / 2, s.screenHeight / 2 - 20, 32, GOLD);
        }

        const char* diagText = TextFormat(
            "FRAME OK | Tours:%d | Ennemis:%d | Vagues:%s",
            static_cast<int>(ctx.towerManager.GetTowers().size()),
            static_cast<int>(ctx.enemyManager.GetEnemies().size()),
            s.wavesStarted ? "ON" : "OFF"
        );
        const int diagW = MeasureText(diagText, 14);
        DrawText(diagText, s.screenWidth - diagW - 20, s.screenHeight - 134, 14, LIME);

        if (ctx.nainSystem != nullptr) {
            ctx.nainSystem->Draw(s);
        }
        if (ctx.inputController != nullptr) {
            ctx.inputController->DrawOverlay(s);
        }
        if (ctx.isElfeActive && ctx.elvenCavalrySystem != nullptr && ctx.elvenCavalryRenderer != nullptr) {
            for (const auto& unit : ctx.elvenCavalrySystem->GetUnits()) {
                if (!unit.active || unit.health <= 0) continue;
                const auto& entry = ctx.elvenCavalryRenderer->GetEntry(unit.type);
                const float dx = ctx.mouse.x - unit.position.x;
                const float dy = ctx.mouse.y - unit.position.y;
                const bool isHovered = (dx * dx + dy * dy) <= (entry.radius * entry.radius);
                ctx.elvenCavalryRenderer->DrawElvenUnit(
                    unit.type,
                    unit.position,
                    static_cast<float>(unit.health),
                    isHovered,
                    unit.selected
                );
                if (unit.shotVisualTimer > 0.0f) {
                    DrawMountedArcherArrow(
                        unit.position,
                        unit.lastShotTarget,
                        unit.shotVisualTimer,
                        ElvenCavalryUnitSystem::kShotVisualDuration
                    );
                }
            }
        }
        DessinerOverlayElfesActif(const_cast<GameState&>(ctx.state), ctx.time, ctx.mouse);
        if (ctx.isElfeActive && ctx.elvenCavalryUI != nullptr &&
            ctx.elvenCavalrySystem != nullptr && ctx.elvenCavalryRenderer != nullptr) {
            ctx.elvenCavalryUI->Draw(*ctx.elvenCavalrySystem, *ctx.elvenCavalryRenderer);
        }
    EndDrawing();
}