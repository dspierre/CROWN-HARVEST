//
// Created by pmboulnois on 06/12/2026.
//

#ifndef UNTITLED2_GESTIONNAIREFAVEURSCHAOS_H
#define UNTITLED2_GESTIONNAIREFAVEURSCHAOS_H

#endif //UNTITLED2_GESTIONNAIREFAVEURSCHAOS_H
// GestionnaireFaveursChaos.h
#pragma once

#include <algorithm>
#include <string>

enum class CategorieEntiteChaos {
    MORTEL_NON_MUTE,     // Reste sur le terrain meme si les Faveurs chutent
    MUTE_CORROMPU,       // Guerrier / mutation chaotique
    ENTITE_WARP_ENFERS   // Demons invoques, Cavaliers de l'Apocalypse, gardien surnaturel
};

enum class EtatLienSurnaturel {
    STABLE,              // Faveurs >= seuil de maintien : toutes les entites tiennent
    INSTABLE_DISSIPATION // Faveurs < seuil de maintien : entites Warp / Enfers dissipees
};

struct RapportMaintienFaveurs {
    EtatLienSurnaturel etat = EtatLienSurnaturel::STABLE;
    int faveursActuelles = 0;
    int entitesWarpDissipees = 0;
    int mortelsConserves = 0;
    std::string messageStatut;
};

class GestionnaireFaveursChaos {
public:
    static constexpr int SEUIL_INVOCATION_DEMONS = 180;
    static constexpr int SEUIL_MAINTIEN_WARP = 50;

    explicit GestionnaireFaveursChaos(int faveursInitiales = 180,
                                     int seuilInvocation = SEUIL_INVOCATION_DEMONS,
                                     int seuilMaintienWarp = SEUIL_MAINTIEN_WARP);

    // Lecture et modification des Faveurs (remplace totalement la nourriture)
    [[nodiscard]] int GetFaveurs() const;
    [[nodiscard]] int GetSeuilInvocation() const;
    [[nodiscard]] int GetSeuilMaintienWarp() const;
    [[nodiscard]] float GetAccumulateurCanalisation() const;

    void DefinirFaveurs(int nouvelleValeur);
    void AjouterFaveurs(int delta);
    bool ConsommerFaveurs(int cout);

    // Canalisation continue par sorciers, pretres et Seigneur Demoniaque
    void MettreAJourCanalisation(float dt, float faveursParSeconde);

    // Seuils et regles de maintien
    [[nodiscard]] bool PeutOuvrirInvocation() const;
    [[nodiscard]] bool PeutInvoquerDemon(int coutFaveurs) const;
    [[nodiscard]] int FaveursManquantesPourInvocation(int coutFaveurs) const;
    [[nodiscard]] bool EntitesSurnaturellesMaintenues() const;
    [[nodiscard]] EtatLienSurnaturel GetEtatLien() const;

    // Applique la regle de chute sous le seuil : les entites Warp / Enfers se dissipent,
    // tandis que les mortels non mutes restent sur le terrain.
    RapportMaintienFaveurs EvaluerEtAppliquerMaintien(int nbEntitesWarpActives,
                                                       int nbMortelsNonMutesActifs,
                                                       bool appliquerDissipation = true);

    void Reinitialiser(int faveursInitiales = 180);

private:
    int faveurs_ = 180;
    int seuilInvocation_ = SEUIL_INVOCATION_DEMONS;
    int seuilMaintienWarp_ = SEUIL_MAINTIEN_WARP;
    float accumulateur_ = 0.0f;
};