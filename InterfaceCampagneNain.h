//
// Created by pmboulnois on 02/12/2026.
//

#pragma once

#include "raylib.h"
#include "GameState.h"
#include "NainCampaignSystem.h"

class InterfaceCampagneNain {
public:
    static constexpr const char* NOM_FORGE_BRISE_FER = "Forge des Brise-fer";
    static constexpr const char* NOM_ATELIER_SIEGE = "Atelier de Siege Nain";

    bool EstOuvert() const { return m_forgeOuverte || m_atelierOuvert; }
    void FermerTout() {
        m_forgeOuverte = false;
        m_atelierOuvert = false;
    }

    void MettreAJour(
        const GameState& state,
        NainCampaignSystem& nainSystem,
        Vector2 souris,
        bool clicGauchePresse
    );
    void Dessiner(const GameState& state, const NainCampaignSystem& nainSystem) const;

private:
    bool m_forgeOuverte = false;
    bool m_atelierOuvert = false;

    void RecruterBriseFer(GameState& state, NainCampaignSystem& nainSystem, Vector2 pos) const;
    void ConstruireEnginSiege(GameState& state, NainCampaignSystem& nainSystem, Vector2 pos, NainEnginSiegeType type) const;
};