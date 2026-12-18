#include "TowerInspector.h"
#include "TowerConfig.h"
#include <algorithm>
#include <cstdio>

#include "TowerManager.h"

void TowerInspector::SelectTowerById(int towerId) {
    m_selectedTowerId = towerId;
}

void TowerInspector::ClearSelection() {
    m_selectedTowerId.reset();
}

bool TowerInspector::HasSelectedTower() const {
    return m_selectedTowerId.has_value();
}

std::optional<int> TowerInspector::GetSelectedTowerId() const {
    return m_selectedTowerId;
}

void TowerInspector::DrawInspectionOverlay(const Tower& tower) const {
    DrawCircleV(tower.position, tower.attackRange, Fade(SKYBLUE, 0.10f));
    DrawCircleLines(static_cast<int>(tower.position.x),
                    static_cast<int>(tower.position.y),
                    tower.attackRange,
                    Fade(SKYBLUE, 0.65f));

    DrawCircleLines(static_cast<int>(tower.position.x),
                    static_cast<int>(tower.position.y),
                    tower.radius + 4.0f,
                    YELLOW);

    const TowerConfig& cfg = TowerCatalog::GetConfig(tower.type);
    int panelW = 230;
    int panelH = 130;
    int panelX = std::max(10, GetScreenWidth() - panelW - 20);
    int panelY = 20;

    DrawRectangle(panelX, panelY, panelW, panelH, Fade(BLACK, 0.82f));
    DrawRectangleLines(panelX, panelY, panelW, panelH, GOLD);

    char line1[96];
    char line2[96];
    char line3[96];
    char line4[96];

    std::snprintf(line1, sizeof(line1), "%s (Niv. %d)", cfg.name.c_str(), tower.level);
    std::snprintf(line2, sizeof(line2), "Degats : %.1f", tower.damage);
    std::snprintf(line3, sizeof(line3), "Portee : %.0f", tower.attackRange);
    std::snprintf(line4, sizeof(line4), "[U] Ameliorer  [S] Vendre");

    DrawText(line1, panelX + 12, panelY + 12, 18, WHITE);
    DrawText(line2, panelX + 12, panelY + 38, 16, LIGHTGRAY);
    DrawText(line3, panelX + 12, panelY + 60, 16, LIGHTGRAY);
    DrawText(line4, panelX + 12, panelY + 94, 15, YELLOW);
}