//
// Created by pmboulnois on 02/12/2026.
//

#ifndef UNTITLED2_JEUORCHESTRATEUR_H
#define UNTITLED2_JEUORCHESTRATEUR_H

#endif //UNTITLED2_JEUORCHESTRATEUR_H
//
// Created by pmboulnois on 02/12/2026.
//

#pragma once

#include <vector>
#include "raylib.h"
#include "EnemyManager.h"
#include "GameState.h"
#include "NainCampaignSystem.h"

class JeuOrchestrateur {
public:
    JeuOrchestrateur();

    void InitialiserNiveau(const std::vector<Vector2>& waypoints);
    void MettreAJour(float dt, const std::vector<Vector2>& waypoints);
    void Dessiner() const;
    void ReinitialiserSiCampagneChangee();

    GameState& GetState() { return m_state; }
    const GameState& GetState() const { return m_state; }

    EnemyManager& GetEnemyManager() { return m_enemyManager; }
    const EnemyManager& GetEnemyManager() const { return m_enemyManager; }

    NainCampaignSystem& GetNainSystem() { return m_nainSystem; }
    const NainCampaignSystem& GetNainSystem() const { return m_nainSystem; }

private:
    void GererEntreesNains();

    GameState m_state{};
    EnemyManager m_enemyManager{};
    NainCampaignSystem m_nainSystem{};
    CampaignId m_derniereCampagneConnue = CampaignId::HOMMES;
    bool m_unitesNainsInitialisees = false;
};