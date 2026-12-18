// MarcheNoirChaos.cpp
#include "MarcheNoirChaos.h"
#include <cstdio>
MarcheNoirChaos::MarcheNoirChaos() {
    InitialiserOffres();
}
void MarcheNoirChaos::InitialiserOffres() {
    offres_.clear();

    offres_.push_back(OffreEchangeCrane{
        TypeEchangeMarcheNoir::CRANES_CONTRE_BOIS,
        "Echange : 2 Cranes -> +60 Bois",
        2,
        60,
        0
    });

    offres_.push_back(OffreEchangeCrane{
        TypeEchangeMarcheNoir::CRANES_CONTRE_PIERRE,
        "Echange : 2 Cranes -> +50 Pierre",
        2,
        0,
        50
    });

    offres_.push_back(OffreEchangeCrane{
        TypeEchangeMarcheNoir::CRANES_CONTRE_BOIS,
        "Gros lot : 5 Cranes -> +160 Bois",
        5,
        160,
        0
    });

    offres_.push_back(OffreEchangeCrane{
        TypeEchangeMarcheNoir::CRANES_CONTRE_PIERRE,
        "Gros lot : 5 Cranes -> +140 Pierre",
        5,
        0,
        140
    });
}

const std::vector<OffreEchangeCrane>& MarcheNoirChaos::GetOffres() const {
    return offres_;
}

StatutEchangeMarcheNoir MarcheNoirChaos::ExecuterEchange(std::size_t indexOffre,
                                                      StocksRessourcesChaos& stocks,
                                                      std::string& messageRetour) const {
    if (indexOffre >= offres_.size()) {
        messageRetour = "Offre de Marche Noir invalide.";
        return StatutEchangeMarcheNoir::OFFRE_INCONNUE;
    }

    const OffreEchangeCrane& offre = offres_[indexOffre];
    if (stocks.cranes < offre.coutCranes) {
        char buf[128]{};
        std::snprintf(buf, sizeof(buf),
                      "Cranes insuffisants (%d requis, %d disponibles).",
                      offre.coutCranes, stocks.cranes);
        messageRetour = buf;
        return StatutEchangeMarcheNoir::CRANES_INSUFFISANTS;
    }

    stocks.cranes -= offre.coutCranes;
    stocks.bois += offre.quantiteBoisRecue;
    stocks.pierre += offre.quantitePierreRecue;

    char buf[160]{};
    if (offre.quantiteBoisRecue > 0) {
        std::snprintf(buf, sizeof(buf),
                      "-%d Cranes -> +%d Bois (Total Bois : %d)",
                      offre.coutCranes, offre.quantiteBoisRecue, stocks.bois);
    } else {
        std::snprintf(buf, sizeof(buf),
                      "-%d Cranes -> +%d Pierre (Total Pierre : %d)",
                      offre.coutCranes, offre.quantitePierreRecue, stocks.pierre);
    }
    messageRetour = buf;
    return StatutEchangeMarcheNoir::SUCCES;
}