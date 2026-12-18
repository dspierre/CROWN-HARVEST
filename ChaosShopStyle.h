//
// Created by pmboulnois on 03/12/2026.
//

#ifndef UNTITLED2_CHAOSSHOPSTYLE_H
#define UNTITLED2_CHAOSSHOPSTYLE_H

#endif //UNTITLED2_CHAOSSHOPSTYLE_H
#pragma once

#include "raylib.h"
#include <string>
#include <vector>

enum class ChaosShopBuildingType {
    Maison,
    Archerie,
    Academie,
    Ecurie,
    MarcheNoir,
    TourDefense,
    TourArcanes,
    Scierie,
    Carriere,
    Mine
};

struct ChaosShopCost {
    int bois = 0;
    int pierre = 0;
    int orCost = 0;
    int faveurs = 0;
    int cranes = 0;
};

struct ChaosShopCardData {
    ChaosShopBuildingType type;
    std::string tag;
    std::string titre;
    std::string limiteTexte;
    std::string roleTexte;
    std::string description;
    ChaosShopCost cout;
    Color couleurTag;
    bool boutonActif = true;
};

class ChaosShopStyle {
public:
    ChaosShopStyle();
    const std::vector<ChaosShopCardData>& GetCartes() const;
    void DrawPanneauChaos(Vector2 souris, int largeurEcran, int hauteurEcran) const;
private:
    std::vector<ChaosShopCardData> m_cartes;
    // Palette Chaos : violet sombre, noir obsidienne, or corrompu, rouge sang
    Color m_fondPanneau   = { 16, 11, 26, 250 };
    Color m_bordureOr     = { 218, 162, 68, 255 };
    Color m_fondCarte     = { 27, 17, 42, 255 };
    Color m_bordureViolet = { 132, 48, 212, 255 };
    Color m_bordureSurvol = { 212, 70, 125, 255 };
    Color m_texteClair    = { 238, 232, 248, 255 };
    Color m_texteGris     = { 175, 160, 195, 255 };
    Color m_boutonSang    = { 145, 26, 58, 255 };
    Color m_boutonSurvol  = { 190, 38, 76, 255 };
    Color m_boutonGris    = { 48, 40, 58, 255 };

    void InitialiserCartes();
};