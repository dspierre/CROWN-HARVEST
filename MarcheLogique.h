//
// Created by pmboulnois on 24/11/2026.
//

#ifndef UNTITLED2_MARCHELOGIQUE_H
#define UNTITLED2_MARCHELOGIQUE_H

#endif //UNTITLED2_MARCHELOGIQUE_H
#pragma once

#include <string>
#include "raylib.h"
#include "MarcheInterface.h"

class MarcheLogique {
public:
    explicit MarcheLogique(int screenWidth = 1280, int screenHeight = 720);

    void SetOpen(bool open);
    void Toggle();
    bool IsOpen() const { return ouvert_; }

    int GetPrixBaseOr(MarcheMateriau mat) const;
    int GetCoutAchatOr(MarcheMateriau mat, int quantite) const;
    int GetGainVenteOr(MarcheMateriau mat, int quantite) const;
    int GetCoutMateriaux(MarcheMateriau cible, int quantite, MarcheModePaiement mode) const;

    bool AcheterAvecOr(MarcheMateriau mat, int quantite, int& orStock, int& bois, int& pierre, int& nourriture);
    bool VendrePourOr(MarcheMateriau mat, int quantite, int& orStock, int& bois, int& pierre, int& nourriture);
    bool EchangerMateriaux(
        MarcheMateriau source,
        MarcheMateriau cible,
        int quantite,
        MarcheModePaiement mode,
        int& bois,
        int& pierre,
        int& nourriture
    );

    bool GererEntrees(
        Vector2 souris,
        bool clicGauchePresse,
        float dt,
        int& orStock,
        int& bois,
        int& pierre,
        int& nourriture
    );

    void Dessiner(Vector2 souris, int orStock, int bois, int pierre, int nourriture) const;

private:
    static constexpr int kMultiplicateurX3 = 3;
    static constexpr int kMultiplicateurX10 = 10;
    static constexpr float kRatioVenteOr = 0.6f;

    bool ouvert_ = false;
    MarcheMateriau materiauCible_ = MarcheMateriau::BOIS;
    MarcheMateriau materiauSource_ = MarcheMateriau::PIERRE;
    MarcheModePaiement modePaiement_ = MarcheModePaiement::OR;
    int quantite_ = 10;

    std::string messageStatut_;
    float timerStatut_ = 0.0f;
    MarcheInterface interface_;

    int* PointeurStock(MarcheMateriau mat, int& bois, int& pierre, int& nourriture) const;
    void DefinirMessage(const std::string& msg, float duree = 2.5f);
    MarcheEtatAffichage ConstruireEtatAffichage(int orStock, int bois, int pierre, int nourriture) const;
};