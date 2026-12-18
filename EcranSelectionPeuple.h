//
// Created by pmboulnois on 25/11/2026.
//

#pragma once

#include <SFML/Graphics.hpp>
#include <array>
#include <memory>
#include <string>
#include <vector>

namespace SelectionPeuple {

// Les 4 peuples jouables de Couronne & Moisson
enum class Peuple {
    HOMMES = 0,
    ELFES  = 1,
    NAINS  = 2,
    CHAOS  = 3
};

} // namespace SelectionPeuple

struct FicheInfosPeuple {
    std::string raccourci;
    std::string tagColonne;
    std::string titreColonne;
    std::string sousTitreColonne;
    std::string titreFiche;
    std::string bonusMalus;
    std::string uniteElite;
    std::string specialite;
    std::string departRessources;
    sf::Color couleurPrincipale;
    sf::Color couleurSecondaire;
    sf::Color couleurFondCarte;
};

struct CartePeupleUI {
    SelectionPeuple::Peuple type = SelectionPeuple::Peuple::HOMMES;
    sf::FloatRect hitboxBase;
    sf::FloatRect zonePortrait;
    float echelleActuelle = 1.0f;
    float echelleCible    = 1.0f;
    float pulsation       = 0.0f;

    sf::Texture textureImage;
    std::unique_ptr<sf::Sprite> spriteImage;
    bool imageChargee = false;

    std::unique_ptr<sf::Text> texteRaccourci;
    std::unique_ptr<sf::Text> texteTitre;
    std::unique_ptr<sf::Text> texteSousTitre;
    std::unique_ptr<sf::Text> texteTag;
};

class EcranSelectionPeuple {
public:
    EcranSelectionPeuple();

    // Initialise la mise en page, charge une police et tente de charger les images des peuples
    bool Initialiser(float largeurEcran = 1920.0f, float hauteurEcran = 1080.0f);

    // Met à jour les animations, raccourcis clavier et clics souris
    // Retourne VRAI lorsque le joueur valide avec "LANCER LA PARTIE" (ou Entrée)
    bool MettreAJour(sf::Vector2f positionSouris, bool clicGaucheJustePresse, float deltaTime);

    // Dessine l'interface complète (cadres, images/blasons, fiche du bas, bouton)
    void Dessiner(sf::RenderWindow& fenetre) const;

    // Récupère le peuple choisi
    SelectionPeuple::Peuple GetPeupleSelectionne() const { return m_peupleSelectionne; }

private:
    void InitialiserDonneesTextuelles();
    void ChargerImagesPeuples();
    void ConstruireGeometrie();
    void MettreAJourTextesFiche();
    void SelectionnerPeuple(SelectionPeuple::Peuple nouveauPeuple);
    void DessinerArrierePlan(sf::RenderWindow& fenetre) const;
    void DessinerCadreOrne(sf::RenderWindow& fenetre, const sf::FloatRect& zone, sf::Color fond, sf::Color bord, float epaisseur, bool avecCoins) const;
    void DessinerPortraitOuBlason(sf::RenderWindow& fenetre, int indexPeuple, const CartePeupleUI& carte, float cx, float cy, float taille, float temps, bool actif) const;
    static float Lerp(float debut, float fin, float facteur);

private:
    SelectionPeuple::Peuple m_peupleSelectionne = SelectionPeuple::Peuple::HOMMES;
    float m_largeurEcran = 1920.0f;
    float m_hauteurEcran = 1080.0f;
    float m_tempsGlobal  = 0.0f;

    sf::Font m_police;
    bool m_policeChargee = false;

    // Anti-rebond touches clavier & état du clic
    bool m_gauchePrecedent = false;
    bool m_droitePrecedent = false;
    bool m_entreePrecedent = false;
    std::array<bool, 4> m_touchesChiffresPrecedentes{ false, false, false, false };
    bool m_clicGaucheMaintenu = false;

    // Zones principales (haut, milieu, bas, bouton)
    sf::FloatRect m_zoneBandeauHaut;
    sf::FloatRect m_zoneColonnes;
    sf::FloatRect m_zoneFicheBas;
    sf::FloatRect m_hitboxBoutonLancer;
    float m_echelleBoutonLancer = 1.0f;
    bool  m_survolBouton        = false;

    std::vector<CartePeupleUI> m_cartes;
    std::array<FicheInfosPeuple, 4> m_fichesInfos;

    // Textes mis en cache
    std::unique_ptr<sf::Text> m_texteTitrePrincipal;
    std::unique_ptr<sf::Text> m_texteSousTitrePrincipal;
    std::unique_ptr<sf::Text> m_texteEnTeteFiche;
    std::unique_ptr<sf::Text> m_texteBonus;
    std::unique_ptr<sf::Text> m_texteUnite;
    std::unique_ptr<sf::Text> m_texteSpecialite;
    std::unique_ptr<sf::Text> m_texteDepart;
    std::unique_ptr<sf::Text> m_texteBoutonLancer;
};