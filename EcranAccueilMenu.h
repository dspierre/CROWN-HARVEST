//
// Created by pmboulnois on 26/11/2026.
//

#ifndef UNTITLED2_ECRANACCUEILMENU_H
#define UNTITLED2_ECRANACCUEILMENU_H

#endif //UNTITLED2_ECRANACCUEILMENU_H
#ifndef ECRAN_ACCUEIL_MENU_H
#define ECRAN_ACCUEIL_MENU_H

#include <string>
#include "raylib.h"

class Menu;

class EcranAccueilMenu {
public:
    EcranAccueilMenu() = default;
    ~EcranAccueilMenu();

    EcranAccueilMenu(const EcranAccueilMenu&) = delete;
    EcranAccueilMenu& operator=(const EcranAccueilMenu&) = delete;

    void ChargerTexture();
    void DechargerTexture();

    // Retourne true si la boucle principale doit passer à l'itération suivante (écran d'accueil actif).
    bool MettreAJourEtDessiner(
        Menu& menu,
        bool& menuDemarre,
        bool& menuQuitte
    );

    [[nodiscard]] int GetDifficulteChoisie() const { return difficulteChoisie_; }
    [[nodiscard]] bool HasTexture() const { return texMenu_.id != 0; }

private:
    static std::string TrouverCheminImageMenu();

    Texture2D texMenu_{};
    bool afficherOptions_ = false;
    int difficulteChoisie_ = 0;
};

#endif // ECRAN_ACCUEIL_MENU_H