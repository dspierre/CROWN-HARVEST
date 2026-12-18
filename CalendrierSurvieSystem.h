#ifndef CALENDRIER_SURVIE_SYSTEM_H
#define CALENDRIER_SURVIE_SYSTEM_H

#include "raylib.h"

struct GameState;

enum class SaisonMonde {
    PRINTEMPS = 0,
    ETE = 1,
    AUTOMNE = 2,
    HIVER = 3
};

class CalendrierSurvieSystem {
public:
    static constexpr float DUREE_JOUR_SECONDES = 30.0f;
    static constexpr int JOURS_PAR_SAISON = 90;
    static constexpr int CONSO_PAYSAN_PAR_JOUR = 1;
    static constexpr int CONSO_ARCHER_PAR_JOUR = 2;
    static constexpr int CONSO_CHEVALIER_PAR_JOUR = 3;
    static constexpr int CONSO_SORCIER_PAR_JOUR = 1;
    static constexpr float MULTIPLICATEUR_VITESSE_FAMINE = 0.65f;

    explicit CalendrierSurvieSystem(float vitesseNormale = 1.0f);

    void Initialiser(GameState& state, float vitesseNormale);
    void MettreAJour(
        float dt,
        bool enPauseOuBoutique,
        GameState& state,
        int activePeasants,
        int archersCount,
        int chevaliersCount,
        int sorciersCount
    );

    void DessinerBandeauFamine(int screenWidth) const;

    static const char* ObtenirNomSaison(int jourActuel);
    static int CalculerConsommationJour(
        int activePeasants,
        int archersCount,
        int chevaliersCount,
        int sorciersCount
    );

    [[nodiscard]] int GetJourActuel() const { return jourActuel_; }
    [[nodiscard]] float GetTimerJournee() const { return timerJournee_; }
    [[nodiscard]] bool IsFamineActive() const { return famineActive_; }
    [[nodiscard]] int GetDerniereConsoJour() const { return derniereConsoJour_; }

private:
    float timerJournee_ = 0.0f;
    int jourActuel_ = 1;
    bool famineActive_ = false;
    float vitesseUnitesNormale_ = 1.0f;
    int derniereConsoJour_ = 0;
};

#endif // CALENDRIER_SURVIE_SYSTEM_H