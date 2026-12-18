// TowerPlacementController.cpp
#include "TowerPlacementController.h"
#include "raylib.h"

void TowerPlacementController::Reset() {
    m_selectedType = TowerType::NONE;
    m_lastSeenHudType = TowerType::NONE;
    m_cancelledManually = false;
}

void TowerPlacementController::SelectType(TowerType type) {
    m_selectedType = type;
    m_cancelledManually = false;
}

void TowerPlacementController::ClearSelection() {
    m_selectedType = TowerType::NONE;
    m_cancelledManually = true;
}

bool TowerPlacementController::HasSelection() const {
    return m_selectedType != TowerType::NONE;
}

TowerType TowerPlacementController::GetSelectedType() const {
    return m_selectedType;
}

void TowerPlacementController::HandleSelectionInput(TowerType hudSelectedType,
                                                  bool allowRightClickCancel) {
    if (IsKeyPressed(KEY_ESCAPE) || (allowRightClickCancel && IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))) {
        ClearSelection();
        m_lastSeenHudType = hudSelectedType;
        return;
    }

    if (hudSelectedType != TowerType::NONE) {
        if (hudSelectedType != m_lastSeenHudType || !m_cancelledManually) {
            m_selectedType = hudSelectedType;
            m_cancelledManually = false;
        }
    } else {
        m_cancelledManually = false;
    }

    m_lastSeenHudType = hudSelectedType;
}