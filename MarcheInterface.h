//
// Created by pmboulnois on 24/11/2026.
//
#ifndef UNTITLED2_MARCHEINTERFACE_H
#define UNTITLED2_MARCHEINTERFACE_H
#endif //UNTITLED2_MARCHEINTERFACE_H
#pragma once
#include <string>
#include "raylib.h"
enum class MarcheMateriau {
    BOIS,
    PIERRE,
    NOURRITURE
};
enum class MarcheModePaiement {
    OR,
    MATERIAUX_X3,
    MATERIAUX_X10
};
struct MarcheEtatAffichage {
    bool ouvert = false;
    int orStock = 0;
    int boisStock = 0;
    int pierreStock = 0;
    int nourritureStock = 0;
    MarcheMateriau materiauCible = MarcheMateriau::BOIS;
    MarcheMateriau materiauSource = MarcheMateriau::PIERRE;
    MarcheModePaiement modePaiement = MarcheModePaiement::OR;
    int quantite = 10;
    int coutAchatOr = 0;
    int gainVenteOr = 0;
    int coutMateriaux = 0;
    std::string messageStatut;
};

struct MarcheRects {
    Rectangle panneau;
    Rectangle boutonFermer;
    Rectangle cibleBois;
    Rectangle ciblePierre;
    Rectangle cibleNourriture;
    Rectangle qte1;
    Rectangle qte10;
    Rectangle qte50;
    Rectangle modeOr;
    Rectangle modeX3;
    Rectangle modeX10;
    Rectangle sourceBois;
    Rectangle sourcePierre;
    Rectangle sourceNourriture;
    Rectangle boutonAcheter;
    Rectangle boutonVendre;
};
class MarcheInterface {
public:
    MarcheInterface(int screenWidth = 1280, int screenHeight = 720);
    void SetScreenSize(int screenWidth, int screenHeight);
    MarcheRects CalculerRects() const;
    void Dessiner(Vector2 souris, const MarcheEtatAffichage& etat) const;
    static Color CouleurMateriau(MarcheMateriau mat);
    static const char* NomMateriau(MarcheMateriau mat);
private:
    int screenWidth_;
    int screenHeight_;
    void DessinerBandeauRessources(const Rectangle& panneau, const MarcheEtatAffichage& etat) const;
    void DessinerBoutonOption(
        Rectangle rect,
        const char* texte,
        bool actif,
        bool survole,
        Color accent
    ) const;
    void DessinerBoutonAction(
        Rectangle rect,
        const char* texte,
        const char* sousTitre,
        bool survole,
        Color couleurFond,
        Color bordure
    ) const;
};