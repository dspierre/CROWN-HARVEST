#include "TowerPlacementRule.h"
#include "Environment.h"

namespace {

float DistanceToSegmentSq(Vector2 p, Vector2 a, Vector2 b) {
    const Vector2 ab = Vector2Subtract(b, a);
    const float lenSq = Vector2LengthSqr(ab);
    if (lenSq <= 0.0001f) {
        return Vector2LengthSqr(Vector2Subtract(p, a));
    }
    const Vector2 ap = Vector2Subtract(p, a);
    const float t = std::clamp(Vector2DotProduct(ap, ab) / lenSq, 0.0f, 1.0f);
    const Vector2 closest = Vector2Add(a, Vector2Scale(ab, t));
    return Vector2LengthSqr(Vector2Subtract(p, closest));
}

float GetTowerAttackRangeFallback(TowerType type) {
    switch (type) {
        case TowerType::ARCHER:
            return 210.0f;
        case TowerType::ARCANE:
            return 240.0f;
        default:
            return 200.0f;
    }
}

} // namespace

TowerPlacementRule::TowerPlacementRule(TowerPlacementMode mode)
    : m_mode(mode) {}

void TowerPlacementRule::SetMode(TowerPlacementMode mode) {
    m_mode = mode;
}

TowerPlacementMode TowerPlacementRule::GetMode() const {
    return m_mode;
}

bool TowerPlacementRule::AllowsFreePlacement() const {
    return m_mode == TowerPlacementMode::FreeAnywhere;
}

float TowerPlacementRule::DistanceToPolyline(Vector2 point, const std::vector<Vector2>& waypoints) {
    if (waypoints.empty()) {
        return std::numeric_limits<float>::max();
    }
    if (waypoints.size() == 1) {
        return Vector2Distance(point, waypoints[0]);
    }

    float minDistSq = std::numeric_limits<float>::max();
    for (size_t i = 0; i + 1 < waypoints.size(); ++i) {
        const float dSq = DistanceToSegmentSq(point, waypoints[i], waypoints[i + 1]);
        if (dSq < minDistSq) {
            minDistSq = dSq;
        }
    }
    return std::sqrt(minDistSq);
}

TerrainZoneType TowerPlacementRule::ClassifyZone(
    Vector2 position,
    const Environment& env,
    const TowerPlacementConfig& config) const {
    if (CheckCollisionPointRec(position, config.castleRect)) {
        return TerrainZoneType::CASTLE;
    }

    const auto& waypoints = env.GetWaypoints();
    const float distToPath = DistanceToPolyline(position, waypoints);
    if (distToPath <= config.minDistanceToPath * 0.65f) {
        return TerrainZoneType::PATH;
    }

    if (std::fabs(position.x - 640.0f) <= config.riverHalfWidth) {
        return TerrainZoneType::RIVER;
    }

    for (const auto& node : env.GetResourceNodes()) {
        if (Vector2Distance(position, node.position) <= config.fieldDetectionRadius) {
            return TerrainZoneType::FIELD;
        }
    }

    return TerrainZoneType::FREE;
}

PlacementResult TowerPlacementRule::EvaluatePlacement(
    Vector2 position,
    TowerType towerType,
    const Environment& env,
    const std::vector<Vector2>& existingTowers,
    int screenWidth,
    int screenHeight,
    const TowerPlacementConfig& config) const {
    constexpr float kMargin = 24.0f;
    if (position.x < kMargin || position.x > static_cast<float>(screenWidth) - kMargin ||
        position.y < kMargin || position.y > static_cast<float>(screenHeight) - kMargin) {
        return PlacementResult::INVALID_OUT_OF_BOUNDS;
    }

    for (const Vector2& existingPos : existingTowers) {
        if (Vector2Distance(position, existingPos) < config.minTowerSpacing) {
            return PlacementResult::INVALID_OVERLAP;
        }
    }

    if (AllowsFreePlacement()) {
        return PlacementResult::VALID;
    }

    const TerrainZoneType zone = ClassifyZone(position, env, config);
    if (zone == TerrainZoneType::CASTLE) {
        return PlacementResult::INVALID_ON_CASTLE;
    }
    if (zone == TerrainZoneType::RIVER) {
        return PlacementResult::INVALID_ON_RIVER;
    }
    if (zone == TerrainZoneType::FIELD) {
        return PlacementResult::INVALID_ON_FIELD;
    }
    if (zone == TerrainZoneType::PATH) {
        return PlacementResult::INVALID_ON_PATH;
    }

    const auto& waypoints = env.GetWaypoints();
    if (!waypoints.empty()) {
        const float distToPath = DistanceToPolyline(position, waypoints);
        if (distToPath < config.minDistanceToPath) {
            return PlacementResult::INVALID_TOO_CLOSE_TO_PATH;
        }

        float effectiveMaxDist = config.maxDistanceToPath;
        if (config.useTowerAttackRangeAsMax) {
            effectiveMaxDist = std::max(
                config.minDistanceToPath + 20.0f,
                GetTowerAttackRangeFallback(towerType) - config.attackRangeMargin
            );
        }

        if (distToPath > effectiveMaxDist) {
            return PlacementResult::INVALID_TOO_FAR_FROM_PATH;
        }
    }

    return PlacementResult::VALID;
}

const char* TowerPlacementRule::GetPlacementResultMessage(PlacementResult result) {
    switch (result) {
        case PlacementResult::VALID:
            return "Emplacement valide";
        case PlacementResult::INVALID_ON_PATH:
            return "Impossible : sur le chemin";
        case PlacementResult::INVALID_TOO_CLOSE_TO_PATH:
            return "Impossible : trop proche du chemin";
        case PlacementResult::INVALID_TOO_FAR_FROM_PATH:
            return "Impossible : trop loin du chemin";
        case PlacementResult::INVALID_ON_RIVER:
            return "Impossible : sur la rivière";
        case PlacementResult::INVALID_ON_CASTLE:
            return "Impossible : sur le château";
        case PlacementResult::INVALID_ON_FIELD:
            return "Impossible : sur un champ / ressource";
        case PlacementResult::INVALID_OUT_OF_BOUNDS:
            return "Impossible : hors de la zone de jeu";
        case PlacementResult::INVALID_OVERLAP:
            return "Impossible : trop proche d'une autre tour";
        default:
            return "Emplacement invalide";
    }
}