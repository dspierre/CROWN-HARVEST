//
// Created by pmboulnois on 02/12/2026.
//

#include "InterfaceCampagneNain.h"
#include <algorithm>
#include "raymath.h"

namespace {
constexpr int COUT_OR_BRISE_FER = 75;
constexpr int COUT_PIERRE_BRISE_FER = 30;
constexpr int COUT_NOURRITURE_BRISE_FER = 25;

constexpr int COUT_OR_ARBALETRIER = 55;
constexpr int COUT_BOIS_ARBALETRIER = 35;
constexpr int COUT_NOURRITURE_ARBALETRIER = 15;

constexpr int COUT_OR_ARQUEBUSIER = 85;
constexpr int COUT_BOIS_ARQUEBUSIER = 45;
constexpr int COUT_PIERRE_ARQUEBUSIER = 20;

constexpr int COUT_OR_CATAPULTE = 110;
constexpr int COUT_BOIS_CATAPULTE = 70;
constexpr int COUT_PIERRE_CATAPULTE = 45;

constexpr int COUT_OR_TREBUCHET = 175;
constexpr int COUT_BOIS_TREBUCHET = 95;
constexpr int COUT_PIERRE_TREBUCHET = 85;

constexpr int COUT_OR_CANON = 160;
constexpr int COUT_BOIS_CANON = 50;
constexpr int COUT_PIERRE_CANON = 90;

constexpr int COUT_OR_BOMBARDE = 220;
constexpr int COUT_BOIS_BOMBARDE = 80;
constexpr int COUT_PIERRE_BOMBARDE = 120;
} // namespace

void InterfaceCampagneNain::RecruterBriseFer(GameState& state, NainCampaignSystem& nainSystem, Vector2 pos) const {
    if (state.gold < COUT_OR_BRISE_FER || state.stone < COUT_PIERRE_BRISE_FER || state.food < COUT_NOURRITURE_BRISE_FER) {
        state.TriggerLimitBanner("Ressources insuffisantes pour la Forge des Brise-fer");
        return;
    }

    state.gold -= COUT_OR_BRISE_FER;
    state.stone -= COUT_PIERRE_BRISE_FER;
    state.food -= COUT_NOURRITURE_BRISE_FER;

    const float decalage = static_cast<float>(nainSystem.infanterie.size()) * 16.0f;
    nainSystem.AjouterInfanterie({ pos.x + decalage, pos.y }, true);
    state.TriggerLimitBanner("Brise-fer recrute a la Forge des Brise-fer");
}

void InterfaceCampagneNain::ConstruireEnginSiege(
    GameState& state,
    NainCampaignSystem& nainSystem,
    Vector2 pos,
    NainEnginSiegeType type
) const {
    int coutOr = COUT_OR_CATAPULTE;
    int coutBois = COUT_BOIS_CATAPULTE;
    int coutPierre = COUT_PIERRE_CATAPULTE;
    const char* msg = "Catapulte construite avec ingenieur (Atelier de Siege Nain)";

    switch (type) {
        case NainEnginSiegeType::CATAPULTE_ROCHERS:
            coutOr = COUT_OR_CATAPULTE;
            coutBois = COUT_BOIS_CATAPULTE;
            coutPierre = COUT_PIERRE_CATAPULTE;
            msg = "Catapulte construite avec ingenieur (Atelier de Siege Nain)";
            break;
        case NainEnginSiegeType::TREBUCHET_NAIN:
            coutOr = COUT_OR_TREBUCHET;
            coutBois = COUT_BOIS_TREBUCHET;
            coutPierre = COUT_PIERRE_TREBUCHET;
            msg = "Trebuchet nain construit avec ingenieur (Atelier de Siege Nain)";
            break;
        case NainEnginSiegeType::CANON_BRONZE:
            coutOr = COUT_OR_CANON;
            coutBois = COUT_BOIS_CANON;
            coutPierre = COUT_PIERRE_CANON;
            msg = "Canon de bronze construit avec ingenieur (Atelier de Siege Nain)";
            break;
        case NainEnginSiegeType::BOMBARDES_SIEGE:
            coutOr = COUT_OR_BOMBARDE;
            coutBois = COUT_BOIS_BOMBARDE;
            coutPierre = COUT_PIERRE_BOMBARDE;
            msg = "Bombarde de siege construite avec ingenieur (Atelier de Siege Nain)";
            break;
    }

    if (state.gold < coutOr || state.wood < coutBois || state.stone < coutPierre) {
        state.TriggerLimitBanner("Ressources insuffisantes pour l'Atelier de Siege Nain");
        return;
    }

    state.gold -= coutOr;
    state.wood -= coutBois;
    state.stone -= coutPierre;

    const int indexNouvelEngin = static_cast<int>(nainSystem.enginsSiege.size());
    const float decalage = static_cast<float>(indexNouvelEngin) * 28.0f;
    nainSystem.AjouterEnginSiege({ pos.x + decalage, pos.y }, type);
    nainSystem.RecruterIngenieurPourEngin(indexNouvelEngin);
    state.TriggerLimitBanner(msg);
}

void InterfaceCampagneNain::MettreAJour(
    const GameState& state,
    NainCampaignSystem& nainSystem,
    Vector2 souris,
    bool clicGauchePresse
) {
    if (!state.IsNainCampaign()) {
        FermerTout();
        return;
    }

    const float sh = static_cast<float>(state.screenHeight);
    const Rectangle btnForge = { 20.0f, sh - 120.0f, 220.0f, 36.0f };
    const Rectangle btnAtelier = { 250.0f, sh - 120.0f, 230.0f, 36.0f };

    if (clicGauchePresse) {
        if (CheckCollisionPointRec(souris, btnForge)) {
            m_forgeOuverte = !m_forgeOuverte;
            if (m_forgeOuverte) m_atelierOuvert = false;
            return;
        }
        if (CheckCollisionPointRec(souris, btnAtelier)) {
            m_atelierOuvert = !m_atelierOuvert;
            if (m_atelierOuvert) m_forgeOuverte = false;
            return;
        }
    }

    const Vector2 spawnBase = {
        static_cast<float>(state.screenWidth) * 0.35f,
        sh * 0.50f
    };

    bool clicSurBouton = false;

    if (m_forgeOuverte) {
        const Rectangle btnRecruterBriseFer = { 20.0f, sh - 168.0f, 250.0f, 36.0f };
        const Rectangle btnRecruterArbaletrier = { 20.0f, sh - 208.0f, 250.0f, 36.0f };
        const Rectangle btnRecruterArquebusier = { 20.0f, sh - 248.0f, 250.0f, 36.0f };

        if (CheckCollisionPointRec(souris, btnRecruterBriseFer) ||
            CheckCollisionPointRec(souris, btnRecruterArbaletrier) ||
            CheckCollisionPointRec(souris, btnRecruterArquebusier)) {
            clicSurBouton = true;
        }

        if (clicGauchePresse) {
            GameState& mutableState = const_cast<GameState&>(state);
            if (CheckCollisionPointRec(souris, btnRecruterBriseFer)) {
                RecruterBriseFer(mutableState, nainSystem, spawnBase);
            } else if (CheckCollisionPointRec(souris, btnRecruterArbaletrier)) {
                if (mutableState.gold < COUT_OR_ARBALETRIER ||
                    mutableState.wood < COUT_BOIS_ARBALETRIER ||
                    mutableState.food < COUT_NOURRITURE_ARBALETRIER) {
                    mutableState.TriggerLimitBanner("Ressources insuffisantes pour recruter un Arbaletrier");
                } else {
                    mutableState.gold -= COUT_OR_ARBALETRIER;
                    mutableState.wood -= COUT_BOIS_ARBALETRIER;
                    mutableState.food -= COUT_NOURRITURE_ARBALETRIER;
                    const float decalage = static_cast<float>(nainSystem.arbaletriers.size()) * 18.0f;
                    nainSystem.AjouterArbaletrier(
                        { spawnBase.x + decalage, spawnBase.y - 28.0f },
                        NainArbaletrierType::ARBALETRIER_LEGER
                    );
                    mutableState.TriggerLimitBanner("Arbaletrier nain recrute");
                }
            } else if (CheckCollisionPointRec(souris, btnRecruterArquebusier)) {
                if (mutableState.gold < COUT_OR_ARQUEBUSIER ||
                    mutableState.wood < COUT_BOIS_ARQUEBUSIER ||
                    mutableState.stone < COUT_PIERRE_ARQUEBUSIER) {
                    mutableState.TriggerLimitBanner("Ressources insuffisantes pour recruter un Arquebusier");
                } else {
                    mutableState.gold -= COUT_OR_ARQUEBUSIER;
                    mutableState.wood -= COUT_BOIS_ARQUEBUSIER;
                    mutableState.stone -= COUT_PIERRE_ARQUEBUSIER;
                    const float decalage = static_cast<float>(nainSystem.arquebusiers.size()) * 18.0f;
                    nainSystem.AjouterArquebusier(
                        { spawnBase.x + decalage, spawnBase.y + 28.0f },
                        NainArquebusierType::ARQUEBUSIER_FUSILIER
                    );
                    mutableState.TriggerLimitBanner("Arquebusier nain recrute");
                }
            }
        }
    }

    if (m_atelierOuvert) {
        const Rectangle btnCatapulte = { 250.0f, sh - 168.0f, 175.0f, 34.0f };
        const Rectangle btnTrebuchet = { 432.0f, sh - 168.0f, 175.0f, 34.0f };
        const Rectangle btnCanon     = { 250.0f, sh - 208.0f, 175.0f, 34.0f };
        const Rectangle btnBombarde  = { 432.0f, sh - 208.0f, 175.0f, 34.0f };

        if (CheckCollisionPointRec(souris, btnCatapulte) ||
            CheckCollisionPointRec(souris, btnTrebuchet) ||
            CheckCollisionPointRec(souris, btnCanon) ||
            CheckCollisionPointRec(souris, btnBombarde)) {
            clicSurBouton = true;
        }

        if (clicGauchePresse) {
            if (CheckCollisionPointRec(souris, btnCatapulte)) {
                ConstruireEnginSiege(const_cast<GameState&>(state), nainSystem, spawnBase, NainEnginSiegeType::CATAPULTE_ROCHERS);
            } else if (CheckCollisionPointRec(souris, btnTrebuchet)) {
                ConstruireEnginSiege(const_cast<GameState&>(state), nainSystem, spawnBase, NainEnginSiegeType::TREBUCHET_NAIN);
            } else if (CheckCollisionPointRec(souris, btnCanon)) {
                ConstruireEnginSiege(const_cast<GameState&>(state), nainSystem, spawnBase, NainEnginSiegeType::CANON_BRONZE);
            } else if (CheckCollisionPointRec(souris, btnBombarde)) {
                ConstruireEnginSiege(const_cast<GameState&>(state), nainSystem, spawnBase, NainEnginSiegeType::BOMBARDES_SIEGE);
            }
        }
    }

    if (!clicSurBouton &&
        IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) &&
        nainSystem.enginSelectionneIndex >= 0 &&
        static_cast<size_t>(nainSystem.enginSelectionneIndex) < nainSystem.enginsSiege.size()) {
        nainSystem.OrdonnerDeplacementEnginSiege(
            static_cast<size_t>(nainSystem.enginSelectionneIndex),
            GetMousePosition()
        );
    }
}

void InterfaceCampagneNain::Dessiner(const GameState& state, const NainCampaignSystem& nainSystem) const {
    if (!state.IsNainCampaign()) {
        return;
    }

    nainSystem.DrawIngenieurs();

    const float sh = static_cast<float>(state.screenHeight);
    const Rectangle btnForge = { 20.0f, sh - 120.0f, 220.0f, 36.0f };
    const Rectangle btnAtelier = { 250.0f, sh - 120.0f, 230.0f, 36.0f };

    DrawRectangleRec(btnForge, m_forgeOuverte ? Color{ 140, 85, 30, 255 } : Color{ 55, 45, 38, 240 });
    DrawRectangleLinesEx(btnForge, 2.0f, GOLD);
    DrawText(NOM_FORGE_BRISE_FER, static_cast<int>(btnForge.x) + 12, static_cast<int>(btnForge.y) + 9, 17, WHITE);

    DrawRectangleRec(btnAtelier, m_atelierOuvert ? Color{ 140, 85, 30, 255 } : Color{ 55, 45, 38, 240 });
    DrawRectangleLinesEx(btnAtelier, 2.0f, GOLD);
    DrawText(NOM_ATELIER_SIEGE, static_cast<int>(btnAtelier.x) + 12, static_cast<int>(btnAtelier.y) + 9, 17, WHITE);

    if (m_forgeOuverte) {
        const Rectangle btnRecruterBriseFer = { 20.0f, sh - 168.0f, 250.0f, 36.0f };
        const Rectangle btnRecruterArbaletrier = { 20.0f, sh - 208.0f, 250.0f, 36.0f };
        const Rectangle btnRecruterArquebusier = { 20.0f, sh - 248.0f, 250.0f, 36.0f };

        DrawRectangleRec(btnRecruterBriseFer, Color{ 85, 65, 45, 245 });
        DrawRectangleLinesEx(btnRecruterBriseFer, 2.0f, GOLD);
        DrawText("Brise-fer (75o/30p/25n)", static_cast<int>(btnRecruterBriseFer.x) + 10, static_cast<int>(btnRecruterBriseFer.y) + 10, 14, RAYWHITE);

        DrawRectangleRec(btnRecruterArbaletrier, Color{ 75, 58, 42, 245 });
        DrawRectangleLinesEx(btnRecruterArbaletrier, 2.0f, SKYBLUE);
        DrawText("Arbaletrier (55o/35b/15n)", static_cast<int>(btnRecruterArbaletrier.x) + 10, static_cast<int>(btnRecruterArbaletrier.y) + 10, 14, RAYWHITE);

        DrawRectangleRec(btnRecruterArquebusier, Color{ 75, 52, 42, 245 });
        DrawRectangleLinesEx(btnRecruterArquebusier, 2.0f, ORANGE);
        DrawText("Arquebusier (85o/45b/20p)", static_cast<int>(btnRecruterArquebusier.x) + 10, static_cast<int>(btnRecruterArquebusier.y) + 10, 14, RAYWHITE);
    }

    if (m_atelierOuvert) {
        const Rectangle btnCatapulte = { 250.0f, sh - 168.0f, 175.0f, 34.0f };
        const Rectangle btnTrebuchet = { 432.0f, sh - 168.0f, 175.0f, 34.0f };
        const Rectangle btnCanon     = { 250.0f, sh - 208.0f, 175.0f, 34.0f };
        const Rectangle btnBombarde  = { 432.0f, sh - 208.0f, 175.0f, 34.0f };

        DrawRectangleRec(btnCatapulte, Color{ 85, 65, 45, 245 });
        DrawRectangleLinesEx(btnCatapulte, 2.0f, ORANGE);
        DrawText("Catapulte (110o/70b/45p)", static_cast<int>(btnCatapulte.x) + 8, static_cast<int>(btnCatapulte.y) + 9, 13, RAYWHITE);

        DrawRectangleRec(btnTrebuchet, Color{ 85, 65, 45, 245 });
        DrawRectangleLinesEx(btnTrebuchet, 2.0f, GOLD);
        DrawText("Trebuchet (175o/95b/85p)", static_cast<int>(btnTrebuchet.x) + 8, static_cast<int>(btnTrebuchet.y) + 9, 13, RAYWHITE);

        DrawRectangleRec(btnCanon, Color{ 85, 65, 45, 245 });
        DrawRectangleLinesEx(btnCanon, 2.0f, YELLOW);
        DrawText("Canon (160o/50b/90p)", static_cast<int>(btnCanon.x) + 8, static_cast<int>(btnCanon.y) + 9, 13, RAYWHITE);

        DrawRectangleRec(btnBombarde, Color{ 85, 65, 45, 245 });
        DrawRectangleLinesEx(btnBombarde, 2.0f, RED);
        DrawText("Bombarde (220o/80b/120p)", static_cast<int>(btnBombarde.x) + 8, static_cast<int>(btnBombarde.y) + 9, 13, RAYWHITE);
    }
}