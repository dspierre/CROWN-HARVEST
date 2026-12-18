// TowerSystemRenderer.cpp
#include "TowerSystemRenderer.h"
#include <type_traits>
#include "Environment.h"
#include "LevelManager.h"
#include "TowerBalance.h"
#include "TowerConfig.h"
namespace {
template <typename InspectorT>
int ResolveSelectedTowerId(const InspectorT& inspector) {
    if (!inspector.HasSelectedTower()) {
        return -1;
    }
    auto rawId = inspector.GetSelectedTowerId();
    using IdType = std::decay_t<decltype(rawId)>;
    if constexpr (std::is_integral_v<IdType>) {
        return static_cast<int>(rawId);
    } else if constexpr (std::is_pointer_v<IdType>) {
        return (rawId != nullptr) ? static_cast<int>(*rawId) : -1;
    } else {
        // Cas std::optional<int> (ou type similaire avec has_value())
        return rawId.has_value() ? static_cast<int>(*rawId) : -1;
    }
}
} // namespace
void TowerSystemRenderer::PhaseDRAW(const TowerSystemContext& context,
                                    Vector2 mouse,
                                    float time,
                                    bool clickedHUD,
                                    int gold,
                                    const Environment& environment,
                                    const LevelManager& levelManager) {
    // --- A. Dessin des tours (pads + placement libre) ---
    const int selectedId = ResolveSelectedTowerId(context.inspector);
    const TowerType controllerSelectedType = context.controller.GetSelectedType();

    context.manager.Draw(mouse, time, controllerSelectedType);
    context.manager.DrawPlacedTowers(time, selectedId);

    // --- B. Aperçu fantôme en mode placement ---
    if (!clickedHUD && context.controller.HasSelection() && controllerSelectedType != TowerType::NONE) {
        const TowerConfig& cfg = TowerCatalog::GetConfig(controllerSelectedType);
        const TowerBaseStats baseStats = GetTowerBaseStats(controllerSelectedType);
        const int cost = GetEffectiveTowerCost(controllerSelectedType, levelManager);

        const float radius = (cfg.collisionRadius > 0.0f) ? cfg.collisionRadius : 20.0f;
        const float range = (baseStats.range > 0.0f) ? baseStats.range : cfg.attackRange;
        const bool canPlace =
            (gold >= cost) &&
            context.manager.CanPlaceTowerAt(mouse, controllerSelectedType, environment, context.rule);

        context.feedback.DrawGhostPreview(mouse, controllerSelectedType, radius, range, canPlace);
    }

    // --- C. Panneau d'inspection de la tour sélectionnée ---
    if (context.inspector.HasSelectedTower() && selectedId >= 0) {
        const Tower* selectedTower = context.manager.GetTowerById(selectedId);
        if (selectedTower != nullptr) {
            context.inspector.DrawInspectionOverlay(*selectedTower);
        }
    }
}

void TowerSystemRenderer::Draw(const TowerSystemContext& context,
                               Vector2 mouse,
                               float time,
                               bool clickedHUD,
                               int gold,
                               const Environment& environment,
                               const LevelManager& levelManager) {
    PhaseDRAW(context, mouse, time, clickedHUD, gold, environment, levelManager);
}