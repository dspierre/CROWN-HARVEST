// TowerSystemUpdater.cpp
#include "TowerSystemUpdater.h"

#include "EconomyManager.h"
#include "Environment.h"
#include "LevelManager.h"
#include "TowerBalance.h"

void TowerSystemUpdater::Update(TowerSystemContext& context,
                                float dt,
                                Vector2 mouse,
                                bool clickedHUD,
                                TowerType hudSelectedType,
                                int& gold,
                                const Environment& environment,
                                EconomyManager& economy,
                                const LevelManager& levelManager,
                                std::vector<Enemy>& enemies,
                                bool allowRightClickCancel) {
    context.controller.HandleSelectionInput(hudSelectedType, allowRightClickCancel);

    if (context.inspector.HasSelectedTower()) {
        if (auto idOpt = context.inspector.GetSelectedTowerId()) {
            const int selectedId = *idOpt;
            if (IsKeyPressed(KEY_U)) {
                if (const Tower* t = context.manager.GetTowerById(selectedId)) {
                    const int baseCost = (t->totalInvested > 0)
                        ? t->totalInvested
                        : GetEffectiveTowerCost(t->type, levelManager);
                    const int upgCost = static_cast<int>(
                        static_cast<float>(baseCost) * 0.6f * static_cast<float>(t->level) + 0.5f);
                    if (gold >= upgCost &&
                        context.manager.UpgradeTower(selectedId, economy, &levelManager)) {
                        gold -= upgCost;
                    }
                }
            } else if (IsKeyPressed(KEY_S)) {
                if (const Tower* t = context.manager.GetTowerById(selectedId)) {
                    const int refund = static_cast<int>(static_cast<float>(t->totalInvested) * 0.7f);
                    if (context.manager.SellTower(selectedId, economy, 0.7f)) {
                        gold += refund;
                        context.inspector.ClearSelection();
                    }
                }
            }
        }
    }

    bool handledClickThisFrame = false;

    if (!clickedHUD && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if (context.controller.HasSelection()) {
            const TowerType selectedType = context.controller.GetSelectedType();
            const int cost = GetEffectiveTowerCost(selectedType, levelManager);

            if (gold >= cost &&
                context.manager.TryPlaceTower(mouse,
                                              selectedType,
                                              environment,
                                              economy,
                                              context.rule,
                                              &levelManager)) {
                gold -= cost;
                context.controller.ClearSelection();
                handledClickThisFrame = true;
            }
        } else {
            const int hitId = context.manager.FindTowerAtPosition(mouse);
            if (hitId != -1) {
                context.inspector.SelectTowerById(hitId);
                handledClickThisFrame = true;
            } else {
                context.inspector.ClearSelection();
            }
        }
    }

    context.manager.Update(dt,
                           mouse,
                           clickedHUD || handledClickThisFrame,
                           context.controller.GetSelectedType(),
                           gold);
    context.manager.UpdateCombat(dt, enemies);
}