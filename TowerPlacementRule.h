#pragma once

#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>
#include "raylib.h"
#include "raymath.h"
#include "Types.h"
#include "TowerPlacementMode.h"

class Environment;

enum class TerrainZoneType {
    FREE,
    PATH,
    RIVER,
    CASTLE,
    FIELD
};

enum class PlacementResult {
    VALID,
    INVALID_ON_PATH,
    INVALID_TOO_CLOSE_TO_PATH,
    INVALID_TOO_FAR_FROM_PATH,
    INVALID_ON_RIVER,
    INVALID_ON_CASTLE,
    INVALID_ON_FIELD,
    INVALID_OUT_OF_BOUNDS,
    INVALID_OVERLAP
};

struct TowerPlacementConfig {
    float minDistanceToPath = 28.0f;
    float maxDistanceToPath = 230.0f;
    float minTowerSpacing = 44.0f;
    float riverHalfWidth = 34.0f;
    float fieldDetectionRadius = 42.0f;
    Rectangle castleRect = { 1080.0f, 450.0f, 140.0f, 130.0f };
    bool useTowerAttackRangeAsMax = false;
    float attackRangeMargin = 16.0f;
};

class TowerPlacementRule {
public:
    TowerPlacementRule() = default;
    explicit TowerPlacementRule(TowerPlacementMode mode);
    virtual ~TowerPlacementRule() = default;

    void SetMode(TowerPlacementMode mode);
    [[nodiscard]] TowerPlacementMode GetMode() const;

    [[nodiscard]] virtual bool AllowsFreePlacement() const;

    [[nodiscard]] virtual PlacementResult EvaluatePlacement(
        Vector2 position,
        TowerType towerType,
        const Environment& env,
        const std::vector<Vector2>& existingTowers = {},
        int screenWidth = 1280,
        int screenHeight = 720,
        const TowerPlacementConfig& config = {}) const;

    [[nodiscard]] virtual TerrainZoneType ClassifyZone(
        Vector2 position,
        const Environment& env,
        const TowerPlacementConfig& config = {}) const;

    [[nodiscard]] static float DistanceToPolyline(
        Vector2 point,
        const std::vector<Vector2>& waypoints);

    [[nodiscard]] static const char* GetPlacementResultMessage(PlacementResult result);

private:
    TowerPlacementMode m_mode = TowerPlacementMode::FreeAnywhere;
};