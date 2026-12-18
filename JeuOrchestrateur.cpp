//
// Created by pmboulnois on 02/12/2026.
//
//
// Created by pmboulnois on 02/12/2026.
//

#include "JeuOrchestrateur.h"

JeuOrchestrateur::JeuOrchestrateur()
    : m_derniereCampagneConnue(m_state.activeCampaign) {}

void JeuOrchestrateur::ReinitialiserSiCampagneChangee() {
    if (m_state.activeCampaign != m_derniereCampagneConnue) {
        m_derniereCampagneConnue = m_state.activeCampaign;
        m_nainSystem.Clear();
        m_unitesNainsInitialisees = false;
    }

    if (m_state.IsNainCampaign() && !m_unitesNainsInitialisees) {
        m_nainSystem.InitialiserUnitesDefaut(
            static_cast<float>(m_state.screenWidth),
            static_cast<float>(m_state.screenHeight)
        );
        m_unitesNainsInitialisees = true;
    }
}

void JeuOrchestrateur::InitialiserNiveau(const std::vector<Vector2>& waypoints) {
    ReinitialiserSiCampagneChangee();
    if (!waypoints.empty() && !m_enemyManager.IsWaveActive()) {
        m_enemyManager.StartNextWave(waypoints);
    }
}

void JeuOrchestrateur::GererEntreesNains() {
    if (!m_state.IsNainCampaign()) {
        return;
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
        m_nainSystem.DonnerOrdreAttaqueInfanterie(GetMousePosition());
    }
}

void JeuOrchestrateur::MettreAJour(float dt, const std::vector<Vector2>& waypoints) {
    m_state.screenWidth = GetScreenWidth();
    m_state.screenHeight = GetScreenHeight();
    m_state.UpdateTimers(dt);

    ReinitialiserSiCampagneChangee();
    GererEntreesNains();

    m_enemyManager.Update(dt, waypoints, m_state.lives, m_state.gold);
    m_nainSystem.Update(m_state, m_enemyManager, dt);
}

void JeuOrchestrateur::Dessiner() const {
    m_enemyManager.Draw();
    m_nainSystem.Draw(m_state);
}