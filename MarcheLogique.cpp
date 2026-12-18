//
// Created by pmboulnois on 24/11/2026.
//
#include "MarcheLogique.h"
#include <algorithm>

MarcheLogique::MarcheLogique(int screenWidth, int screenHeight)
    : interface_(screenWidth, screenHeight) {}

void MarcheLogique::SetOpen(bool open) {
    ouvert_ = open;
}

void MarcheLogique::Toggle() {
    ouvert_ = !ouvert_;
}

int MarcheLogique::GetPrixBaseOr(MarcheMateriau mat) const {
    switch (mat) {
        case MarcheMateriau::BOIS:       return 10;
        case MarcheMateriau::PIERRE:     return 12;
        case MarcheMateriau::NOURRITURE: return 8;
    }
    return 10;
}

int MarcheLogique::GetCoutAchatOr(MarcheMateriau mat, int quantite) const {
    const int q = std::max(1, quantite);
    return GetPrixBaseOr(mat) * q;
}

int MarcheLogique::GetGainVenteOr(MarcheMateriau mat, int quantite) const {
    const int q = std::max(1, quantite);
    const int brut = static_cast<int>(static_cast<float>(GetPrixBaseOr(mat) * q) * kRatioVenteOr);
    return std::max(1, brut);
}

int MarcheLogique::GetCoutMateriaux(MarcheMateriau cible, int quantite, MarcheModePaiement mode) const {
    const int q = std::max(1, quantite);
    const int base = GetPrixBaseOr(cible) * q;
    const int mult = (mode == MarcheModePaiement::MATERIAUX_X10)
        ? kMultiplicateurX10
        : kMultiplicateurX3;
    return std::max(1, base * mult);
}

int* MarcheLogique::PointeurStock(MarcheMateriau mat, int& bois, int& pierre, int& nourriture) const {
    switch (mat) {
        case MarcheMateriau::BOIS:       return &bois;
        case MarcheMateriau::PIERRE:     return &pierre;
        case MarcheMateriau::NOURRITURE: return &nourriture;
    }
    return &bois;
}

void MarcheLogique::DefinirMessage(const std::string& msg, float duree) {
    messageStatut_ = msg;
    timerStatut_ = duree;
}

bool MarcheLogique::AcheterAvecOr(
    MarcheMateriau mat,
    int quantite,
    int& orStock,
    int& bois,
    int& pierre,
    int& nourriture
) {
    const int q = std::max(1, quantite);
    const int coutOr = GetCoutAchatOr(mat, q);
    if (orStock < coutOr) {
        DefinirMessage("Pas assez d'or !");
        return false;
    }
    int* stockCible = PointeurStock(mat, bois, pierre, nourriture);
    orStock -= coutOr;
    *stockCible += q;
    DefinirMessage(TextFormat("Achete +%d %s (-%d Or)", q, MarcheInterface::NomMateriau(mat), coutOr));
    return true;
}

bool MarcheLogique::VendrePourOr(
    MarcheMateriau mat,
    int quantite,
    int& orStock,
    int& bois,
    int& pierre,
    int& nourriture
) {
    const int q = std::max(1, quantite);
    int* stockCible = PointeurStock(mat, bois, pierre, nourriture);
    if (*stockCible < q) {
        DefinirMessage(TextFormat("Pas assez de %s !", MarcheInterface::NomMateriau(mat)));
        return false;
    }
    const int gainOr = GetGainVenteOr(mat, q);
    *stockCible -= q;
    orStock += gainOr;
    DefinirMessage(TextFormat("Vendu %d %s (+%d Or)", q, MarcheInterface::NomMateriau(mat), gainOr));
    return true;
}

bool MarcheLogique::EchangerMateriaux(
    MarcheMateriau source,
    MarcheMateriau cible,
    int quantite,
    MarcheModePaiement mode,
    int& bois,
    int& pierre,
    int& nourriture
) {
    if (source == cible) {
        DefinirMessage("Selectionnez deux materiaux differents");
        return false;
    }
    const int q = std::max(1, quantite);
    const int coutSource = GetCoutMateriaux(cible, q, mode);
    int* stockSource = PointeurStock(source, bois, pierre, nourriture);
    int* stockCible = PointeurStock(cible, bois, pierre, nourriture);

    if (*stockSource < coutSource) {
        DefinirMessage(TextFormat("Manque %d %s", coutSource, MarcheInterface::NomMateriau(source)));
        return false;
    }

    *stockSource -= coutSource;
    *stockCible += q;
    const int mult = (mode == MarcheModePaiement::MATERIAUX_X10)
        ? kMultiplicateurX10
        : kMultiplicateurX3;
    DefinirMessage(TextFormat(
        "Echange +%d %s contre %d %s (x%d)",
        q,
        MarcheInterface::NomMateriau(cible),
        coutSource,
        MarcheInterface::NomMateriau(source),
        mult
    ));
    return true;
}

bool MarcheLogique::GererEntrees(
    Vector2 souris,
    bool clicGauchePresse,
    float dt,
    int& orStock,
    int& bois,
    int& pierre,
    int& nourriture
) {
    if (timerStatut_ > 0.0f) {
        timerStatut_ = std::max(0.0f, timerStatut_ - dt);
        if (timerStatut_ == 0.0f) {
            messageStatut_.clear();
        }
    }

    if (!ouvert_) {
        return false;
    }

    const MarcheRects r = interface_.CalculerRects();
    if (!CheckCollisionPointRec(souris, r.panneau)) {
        return false;
    }

    if (!clicGauchePresse) {
        return true;
    }
    if (CheckCollisionPointRec(souris, r.boutonFermer)) {
        ouvert_ = false;
        return true;
    }
    // Materiau cible
    if (CheckCollisionPointRec(souris, r.cibleBois))       { materiauCible_ = MarcheMateriau::BOIS; return true; }
    if (CheckCollisionPointRec(souris, r.ciblePierre))     { materiauCible_ = MarcheMateriau::PIERRE; return true; }
    if (CheckCollisionPointRec(souris, r.cibleNourriture)) { materiauCible_ = MarcheMateriau::NOURRITURE; return true; }
    // Quantite
    if (CheckCollisionPointRec(souris, r.qte1))  { quantite_ = 1; return true; }
    if (CheckCollisionPointRec(souris, r.qte10)) { quantite_ = 10; return true; }
    if (CheckCollisionPointRec(souris, r.qte50)) { quantite_ = 50; return true; }
    // Mode de paiement
    if (CheckCollisionPointRec(souris, r.modeOr))  { modePaiement_ = MarcheModePaiement::OR; return true; }
    if (CheckCollisionPointRec(souris, r.modeX3))  { modePaiement_ = MarcheModePaiement::MATERIAUX_X3; return true; }
    if (CheckCollisionPointRec(souris, r.modeX10)) { modePaiement_ = MarcheModePaiement::MATERIAUX_X10; return true; }
    // Materiau source
    if (modePaiement_ != MarcheModePaiement::OR) {
        if (CheckCollisionPointRec(souris, r.sourceBois))       { materiauSource_ = MarcheMateriau::BOIS; return true; }
        if (CheckCollisionPointRec(souris, r.sourcePierre))     { materiauSource_ = MarcheMateriau::PIERRE; return true; }
        if (CheckCollisionPointRec(souris, r.sourceNourriture)) { materiauSource_ = MarcheMateriau::NOURRITURE; return true; }
    }
    // Actions : Acheter / Echanger vs Vendre / Troquer
    if (CheckCollisionPointRec(souris, r.boutonAcheter)) {
        if (modePaiement_ == MarcheModePaiement::OR) {
            AcheterAvecOr(materiauCible_, quantite_, orStock, bois, pierre, nourriture);
        } else {
            EchangerMateriaux(materiauSource_, materiauCible_, quantite_, modePaiement_, bois, pierre, nourriture);
        }
        return true;
    }
    if (CheckCollisionPointRec(souris, r.boutonVendre)) {
        if (modePaiement_ == MarcheModePaiement::OR) {
            VendrePourOr(materiauCible_, quantite_, orStock, bois, pierre, nourriture);
        } else {
            EchangerMateriaux(materiauCible_, materiauSource_, quantite_, modePaiement_, bois, pierre, nourriture);
        }
        return true;
    }
    return true;
}
MarcheEtatAffichage MarcheLogique::ConstruireEtatAffichage(
    int orStock,
    int bois,
    int pierre,
    int nourriture
) const {
    MarcheEtatAffichage etat{};
    etat.ouvert = ouvert_;
    etat.orStock = orStock;
    etat.boisStock = bois;
    etat.pierreStock = pierre;
    etat.nourritureStock = nourriture;
    etat.materiauCible = materiauCible_;
    etat.materiauSource = materiauSource_;
    etat.modePaiement = modePaiement_;
    etat.quantite = quantite_;
    etat.coutAchatOr = GetCoutAchatOr(materiauCible_, quantite_);
    etat.gainVenteOr = GetGainVenteOr(materiauCible_, quantite_);
    etat.coutMateriaux = GetCoutMateriaux(materiauCible_, quantite_, modePaiement_);
    etat.messageStatut = messageStatut_;
    return etat;
}
void MarcheLogique::Dessiner(Vector2 souris, int orStock, int bois, int pierre, int nourriture) const {
    if (!ouvert_) {
        return;
    }
    interface_.Dessiner(souris, ConstruireEtatAffichage(orStock, bois, pierre, nourriture));
}