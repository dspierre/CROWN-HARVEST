//
// Created by pmboulnois on 22/11/2026.
//

#pragma once

#include "TowerInspector.h"

















#include "TowerManager.h"
#include "TowerPlacementController.h"
#include "TowerPlacementFeedback.h"
#include "TowerPlacementMode.h"
#include "TowerPlacementRule.h"

struct TowerSystemContext {
    TowerManager manager;
    TowerPlacementRule rule{TowerPlacementMode::FreeAnywhere};
    TowerPlacementController controller;
    TowerPlacementFeedback feedback;
    TowerInspector inspector;
};

class TowerSystemInitializer {
public:
    static TowerSystemContext CreateContext(
        TowerPlacementMode mode = TowerPlacementMode::FreeAnywhere);

    static void ResetContext(
        TowerSystemContext& context,
        TowerPlacementMode mode = TowerPlacementMode::FreeAnywhere);

    static void ApplyPlacementMode(
        TowerSystemContext& context,
        TowerPlacementMode mode);
};