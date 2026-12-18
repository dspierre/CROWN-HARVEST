//
// Created by pmboulnois on 22/11/2026.
//

#include "TowerSystemInitializer.h"

TowerSystemContext TowerSystemInitializer::CreateContext(TowerPlacementMode mode) {
    TowerSystemContext context;
    ResetContext(context, mode);
    return context;
}

void TowerSystemInitializer::ResetContext(TowerSystemContext& context, TowerPlacementMode mode) {
    context.manager.ClearTowers();
    context.controller.Reset();
    context.feedback.Clear();
    context.inspector.ClearSelection();
    ApplyPlacementMode(context, mode);
}

void TowerSystemInitializer::ApplyPlacementMode(TowerSystemContext& context, TowerPlacementMode mode) {
    context.rule.SetMode(mode);
}