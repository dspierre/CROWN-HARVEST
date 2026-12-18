#include "CalendrierSurvieSystem.h"

#include <algorithm>
#include <cstdio>
#include <string>
#include "GameState.h"

CalendrierSurvieSystem::CalendrierSurvieSystem(float vitesseNormale)
    : vitesseUnitesNormale_(vitesseNormale) {}

void CalendrierSurvieSystem::Initialiser(GameState& state, float vitesseNormale) {
    timerJournee_ = 0.0f;
    jourActuel_ = 1;
    famineActive_ = false;
    vitesseUnitesNormale_ = (vitesseNormale > 0.0f) ? vitesseNormale : 1.0f;
    derniereConsoJour_ = 0;
    state.currentDay = jourActuel_;

    std::printf("[Calendrier] Debut de partie — %s - Jour %d\n", ObtenirNomSaison(jourActuel_), jourActuel_);
    std::fflush(stdout);
}

const char* CalendrierSurvieSystem::ObtenirNomSaison(int jourActuel) {
    // Commence toujours par PRINTEMPS (index 0) dans le vrai monde, 90 jours par saison
    const int indexSaison = ((std::max(1, jourActuel) - 1) / JOURS_PAR_SAISON) % 4;
    switch (static_cast<SaisonMonde>(indexSaison)) {
        case SaisonMonde::PRINTEMPS:
            return "Printemps";
        case SaisonMonde::ETE:
            return "Ete";
        case SaisonMonde::AUTOMNE:
            return "Automne";
        case SaisonMonde::HIVER:
            return "Hiver";
        default:
            return "Printemps";
    }
}

int CalendrierSurvieSystem::CalculerConsommationJour(
    int activePeasants,
    int archersCount,
    int chevaliersCount,
    int sorciersCount
) {
    const int consoPaysans = std::max(0, activePeasants) * CONSO_PAYSAN_PAR_JOUR;
    const int consoArchers = std::max(0, archersCount) * CONSO_ARCHER_PAR_JOUR;
    const int consoChevaliers = std::max(0, chevaliersCount) * CONSO_CHEVALIER_PAR_JOUR;
    const int consoSorciers = std::max(0, sorciersCount) * CONSO_SORCIER_PAR_JOUR;
    return consoPaysans + consoArchers + consoChevaliers + consoSorciers;
}

void CalendrierSurvieSystem::MettreAJour(
    float dt,
    bool /*enPauseOuBoutique*/,
    GameState& state,
    int activePeasants,
    int archersCount,
    int chevaliersCount,
    int sorciersCount
) {
    const float dtSecurise = std::clamp(dt, 0.0f, 0.25f);
    if (dtSecurise > 0.0f && state.lives > 0) {
        timerJournee_ += dtSecurise;
        while (timerJournee_ >= DUREE_JOUR_SECONDES) {
            timerJournee_ -= DUREE_JOUR_SECONDES;
            jourActuel_++;

            const int consoJour = CalculerConsommationJour(
                activePeasants, archersCount, chevaliersCount, sorciersCount
            );
            derniereConsoJour_ = consoJour;

            const char* saison = ObtenirNomSaison(jourActuel_);
            const float baseSpeed = (vitesseUnitesNormale_ > 0.0f) ? vitesseUnitesNormale_ : 1.0f;

            if (state.food >= consoJour) {
                state.food -= consoJour;
                famineActive_ = false;
                state.unitSpeedMultiplier = baseSpeed;
                std::printf(
                    "[Calendrier] %s - Jour %d | Conso: %d | Nourriture restante: %d | Famine: NON\n",
                    saison, jourActuel_, consoJour, state.food
                );
            } else {
                state.food = 0;
                famineActive_ = true;
                state.unitSpeedMultiplier = baseSpeed * MULTIPLICATEUR_VITESSE_FAMINE;
                state.TriggerLimitBanner("Famine ! Vos troupes manquent de vivres");
                std::printf(
                    "[Calendrier] %s - Jour %d | Conso: %d | Nourriture restante: 0 | Famine: OUI (vitesse x%.2f)\n",
                    saison, jourActuel_, consoJour, MULTIPLICATEUR_VITESSE_FAMINE
                );
            }
            std::fflush(stdout);
        }
    }
    state.currentDay = jourActuel_;
}

void CalendrierSurvieSystem::DessinerBandeauFamine(int screenWidth) const {
    if (!famineActive_) {
        return;
    }

    const int largeurBandeau = std::min(780, screenWidth - 40);
    const int x = (screenWidth - largeurBandeau) / 2;
    const int y = 128;
    const int hauteur = 54;

    DrawRectangle(x, y, largeurBandeau, hauteur, { 110, 18, 18, 235 });
    DrawRectangleLinesEx(
        { static_cast<float>(x), static_cast<float>(y), static_cast<float>(largeurBandeau), static_cast<float>(hauteur) },
        2.5f,
        { 240, 80, 80, 255 }
    );
    DrawText(
        "Famine ! Vos troupes manquent de vivres",
        x + 18,
        y + 8,
        22,
        RAYWHITE
    );
    const std::string sousTitre = TextFormat(
        "%s - Jour %d — Vitesse des unites ralentie (besoin journalier : %d)",
        ObtenirNomSaison(jourActuel_),
        jourActuel_,
        derniereConsoJour_
    );
    DrawText(sousTitre.c_str(), x + 18, y + 32, 16, { 255, 205, 195, 255 });
}