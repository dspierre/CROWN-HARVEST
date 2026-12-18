// TowerPlacementController.h
#pragma once

#include "Types.h"

class TowerPlacementController {
public:
    void SelectType(TowerType type);
    void ClearSelection();

    bool HasSelection() const;
    TowerType GetSelectedType() const;

    void HandleSelectionInput(TowerType hudSelectedType, bool allowRightClickCancel = true);

    void Reset();

private:
    TowerType m_selectedType = TowerType::NONE;
    TowerType m_lastSeenHudType = TowerType::NONE;
    bool m_cancelledManually = false;
};