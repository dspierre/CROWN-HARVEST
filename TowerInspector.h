#pragma once

#include <optional>
#include "raylib.h"

struct Tower;

class TowerInspector {
public:
    void SelectTowerById(int towerId);
    void ClearSelection();
    bool HasSelectedTower() const;
    std::optional<int> GetSelectedTowerId() const;

    void DrawInspectionOverlay(const Tower& tower) const;

private:
    std::optional<int> m_selectedTowerId;
};