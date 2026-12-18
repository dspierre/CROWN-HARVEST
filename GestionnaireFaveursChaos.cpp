//
// Created by pmboulnois on 06/12/2026.
//
// GestionnaireFaveursChaos.cpp
#include "GestionnaireFaveursChaos.h"
#include <algorithm>
#include <cstdio>

GestionnaireFaveursChaos::GestionnaireFaveursChaos(int faveursInitiales,
                                                 int seuilInvocation,
                                                 int seuilMaintienWarp)
    : faveurs_(std::max(0, faveursInitiales))
    , seuilInvocation_(std::max(0, seuilInvocation))
    , seuilMaintienWarp_(std::max(0, seuilMaintienWarp))
    , accumulateur_(0.0f) {}

int GestionnaireFaveursChaos::GetFaveurs() const {
    return faveurs_;
}

int GestionnaireFaveursChaos::GetSeuilInvocation() const {
    return seuilInvocation_;
}

int GestionnaireFaveursChaos::GetSeuilMaintienWarp() const {
    return seuilMaintienWarp_;
}

float GestionnaireFaveursChaos::GetAccumulateurCanalisation() const {
    return accumulateur_;
}

void GestionnaireFaveursChaos::DefinirFaveurs(int nouvelleValeur) {
    faveurs_ = std::max(0, nouvelleValeur);
}

void GestionnaireFaveursChaos::AjouterFaveurs(int delta) {
    faveurs_ = std::max(0, faveurs_ + delta);
}

bool GestionnaireFaveursChaos::ConsommerFaveurs(int cout) {
    if (cout <= 0) {
        return true;
    }
    if (faveurs_ < cout) {
        return false;
    }
    faveurs_ -= cout;
    return true;
}

void GestionnaireFaveursChaos::MettreAJourCanalisation(float dt, float faveursParSeconde) {
    if (dt <= 0.0f || faveursParSeconde <= 0.0f) {
        return;
    }

    accumulateur_ += dt * faveursParSeconde;
    const int gain = static_cast<int>(accumulateur_);
    if (gain > 0) {
        faveurs_ += gain;
        accumulateur_ -= static_cast<float>(gain);
    }
}

bool GestionnaireFaveursChaos::PeutOuvrirInvocation() const {
    return faveurs_ >= seuilInvocation_;
}

bool GestionnaireFaveursChaos::PeutInvoquerDemon(int coutFaveurs) const {
    return PeutOuvrirInvocation() && faveurs_ >= std::max(0, coutFaveurs);
}

int GestionnaireFaveursChaos::FaveursManquantesPourInvocation(int coutFaveurs) const {
    const int requis = std::max(seuilInvocation_, std::max(0, coutFaveurs));
    return std::max(0, requis - faveurs_);
}

bool GestionnaireFaveursChaos::EntitesSurnaturellesMaintenues() const {
    return faveurs_ >= seuilMaintienWarp_;
}

EtatLienSurnaturel GestionnaireFaveursChaos::GetEtatLien() const {
    return EntitesSurnaturellesMaintenues()
        ? EtatLienSurnaturel::STABLE
        : EtatLienSurnaturel::INSTABLE_DISSIPATION;
}

RapportMaintienFaveurs GestionnaireFaveursChaos::EvaluerEtAppliquerMaintien(
    int nbEntitesWarpActives,
    int nbMortelsNonMutesActifs,
    bool appliquerDissipation) {
    RapportMaintienFaveurs rapport{};
    rapport.faveursActuelles = faveurs_;
    rapport.mortelsConserves = std::max(0, nbMortelsNonMutesActifs);

    if (EntitesSurnaturellesMaintenues()) {
        rapport.etat = EtatLienSurnaturel::STABLE;
        rapport.entitesWarpDissipees = 0;
        rapport.messageStatut = "Lien des Dieux Sombres stable : entites surnaturelles maintenues.";
        return rapport;
    }

    rapport.etat = EtatLienSurnaturel::INSTABLE_DISSIPATION;
    const int warpActives = std::max(0, nbEntitesWarpActives);
    rapport.entitesWarpDissipees = appliquerDissipation ? warpActives : 0;

    char buf[192]{};
    std::snprintf(buf,
                  sizeof(buf),
                  "Faveurs basses (%d < %d) : %d entites Warp/Enfers dissipees, %d mortels maintenus.",
                  faveurs_,
                  seuilMaintienWarp_,
                  rapport.entitesWarpDissipees,
                  rapport.mortelsConserves);
    rapport.messageStatut = buf;
    return rapport;
}

void GestionnaireFaveursChaos::Reinitialiser(int faveursInitiales) {
    faveurs_ = std::max(0, faveursInitiales);
    accumulateur_ = 0.0f;
}