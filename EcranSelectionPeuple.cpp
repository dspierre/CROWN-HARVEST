//
// Created by pmboulnois on 25/11/2026.
//

#include "EcranSelectionPeuple.h"
#include <algorithm>
#include <cmath>
#include <iostream>

namespace {
constexpr float PI = 3.14159265358979323846f;
const sf::Color COULEUR_OR_VIF(238, 194, 96);
const sf::Color COULEUR_OR_MOYEN(176, 134, 56);
const sf::Color COULEUR_FOND_NOCTURNE(13, 11, 17);
const sf::Color COULEUR_PANNEAU_SOMBRE(24, 21, 30);
const sf::Color COULEUR_TEXTE_CLAIR(246, 240, 226);
const sf::Color COULEUR_TEXTE_DOUX(178, 171, 158);
const sf::Color COULEUR_RESSOURCE_DEPART(135, 228, 160);

// Noms de fichiers possibles pour chaque peuple (adapte ou place tes images dans ../asset/...)
const std::array<std::array<std::string, 6>, 4> CANDIDATS_IMAGES_PEUPLES = {{
    {
        "../asset/peuples/hommes.png",
        "../asset/UI/Carte_Peuple_Hommes.png",
        "../asset/portraits/hommes.png",
        "asset/peuples/hommes.png",
        "asset/UI/Carte_Peuple_Hommes.png",
        "asset/portraits/hommes.png"
    },
    {
        "../asset/peuples/elfes.png",
        "../asset/UI/Carte_Peuple_Elfes.png",
        "../asset/portraits/elfes.png",
        "asset/peuples/elfes.png",
        "asset/UI/Carte_Peuple_Elfes.png",
        "asset/portraits/elfes.png"
    },
    {
        "../asset/peuples/nains.png",
        "../asset/UI/Carte_Peuple_Nains.png",
        "../asset/portraits/nains.png",
        "asset/peuples/nains.png",
        "asset/UI/Carte_Peuple_Nains.png",
        "asset/portraits/nains.png"
    },
    {
        "../asset/peuples/chaos.png",
        "../asset/UI/Carte_Peuple_Chaos.png",
        "../asset/portraits/chaos.png",
        "asset/peuples/chaos.png",
        "asset/UI/Carte_Peuple_Chaos.png",
        "asset/portraits/chaos.png"
    }
}};
} // namespace

EcranSelectionPeuple::EcranSelectionPeuple() = default;

float EcranSelectionPeuple::Lerp(float debut, float fin, float facteur) {
    if (facteur > 1.0f) facteur = 1.0f;
    if (facteur < 0.0f) facteur = 0.0f;
    return debut + facteur * (fin - debut);
}

void EcranSelectionPeuple::InitialiserDonneesTextuelles() {
    m_fichesInfos[0] = {
        "1",
        "\"Equilibre\"",
        "[HOMMES]",
        "Banniere Royale",
        "FICHE DETAILLEE : LES HOMMES — L'Alliance Royale",
        "Bonus / Malus : +20% Nourriture (Fermes) | -15% Cout en Or des batiments",
        "Unite d'Elite : Chevalier — Cavalerie rapide d'interception",
        "Specialite : 36 Technologies & Sorts Royaux exclusifs",
        "Depart : +50 Or supplementaires",
        sf::Color(92, 160, 248),
        sf::Color(245, 210, 120),
        sf::Color(24, 34, 52)
    };
    m_fichesInfos[1] = {
        "2",
        "\"Magie/Arc\"",
        "[ELFES]",
        "Banniere Sylvestre",
        "FICHE DETAILLEE : LES ELFES — Gardiens Sylvestres",
        "Bonus / Malus : +25% Bois & +30% Mana | Malus : -20% PV Batiments",
        "Unite d'Elite : Cavalier Cerf — Eclaireur monte ultra-rapide",
        "Specialite : 36 Technologies & Sorts Sylvestres exclusifs",
        "Depart : +60 Bois supplementaires",
        sf::Color(86, 216, 136),
        sf::Color(192, 248, 212),
        sf::Color(20, 40, 33)
    };
    m_fichesInfos[2] = {
        "3",
        "\"Defense\"",
        "[NAINS]",
        "Banniere des Monts",
        "FICHE DETAILLEE : LES NAINS — Clans de la Montagne",
        "Bonus / Malus : +35% Pierre & +30% Tours | Malus : Pas de cavalerie",
        "Unite d'Elite : Brise-Fer — Fantassin lourd a la hache (bloque 3 ennemis)",
        "Specialite : 36 Technologies & Sorts Runiques exclusifs",
        "Depart : +70 Pierre supplementaires",
        sf::Color(238, 158, 66),
        sf::Color(255, 220, 150),
        sf::Color(42, 31, 22)
    };
    m_fichesInfos[3] = {
        "4",
        "\"Agressif\"",
        "[CHAOS]",
        "Banniere Infernale",
        "FICHE DETAILLEE : LA HORDE DU CHAOS — Legions Sombres",
        "Bonus / Malus : +30% Degats & +5 Or par ennemi tue | Malus : -30% Fermes",
        "Unite d'Elite : Cavalier de l'Apocalypse — Charge destructrice de zone",
        "Specialite : 36 Technologies & Sorts Infernaux exclusifs",
        "Depart : +40 Or supplementaires",
        sf::Color(234, 82, 96),
        sf::Color(255, 170, 140),
        sf::Color(45, 20, 27)
    };
}

void EcranSelectionPeuple::ChargerImagesPeuples() {
    for (size_t i = 0; i < m_cartes.size(); ++i) {
        m_cartes[i].imageChargee = false;
        m_cartes[i].spriteImage.reset();

        for (const std::string& chemin : CANDIDATS_IMAGES_PEUPLES[i]) {
            if (m_cartes[i].textureImage.loadFromFile(chemin)) {
                const sf::Vector2u sz = m_cartes[i].textureImage.getSize();
                if (sz.x > 0 && sz.y > 0) {
                    m_cartes[i].spriteImage = std::make_unique<sf::Sprite>(m_cartes[i].textureImage);
                    m_cartes[i].spriteImage->setOrigin(
                        static_cast<float>(sz.x) * 0.5f,
                        static_cast<float>(sz.y) * 0.5f
                    );
                    m_cartes[i].imageChargee = true;
                    break;
                }
            }
        }
    }
}

void EcranSelectionPeuple::SelectionnerPeuple(SelectionPeuple::Peuple nouveauPeuple) {
    if (m_peupleSelectionne != nouveauPeuple) {
        m_peupleSelectionne = nouveauPeuple;
        MettreAJourTextesFiche();
    }
}

void EcranSelectionPeuple::ConstruireGeometrie() {
    const float margeExtX = m_largeurEcran * 0.035f;
    const float margeExtY = m_hauteurEcran * 0.03f;
    const float largUtil  = m_largeurEcran - (2.0f * margeExtX);
    const float hautUtil  = m_hauteurEcran - (2.0f * margeExtY);

    const float hautHaut  = hautUtil * 0.15f;
    const float espaceV   = hautUtil * 0.022f;
    const float hautBas   = hautUtil * 0.35f;
    const float hautMil   = hautUtil - hautHaut - hautBas - (2.0f * espaceV);

    m_zoneBandeauHaut = sf::FloatRect(margeExtX, margeExtY, largUtil, hautHaut);
    m_zoneColonnes    = sf::FloatRect(margeExtX, margeExtY + hautHaut + espaceV, largUtil, hautMil);
    m_zoneFicheBas    = sf::FloatRect(margeExtX, margeExtY + hautHaut + hautMil + (2.0f * espaceV), largUtil, hautBas);

    m_cartes.resize(4);
    const float espacementCols = largUtil * 0.018f;
    const float largCol = (largUtil - (3.0f * espacementCols)) / 4.0f;

    for (int i = 0; i < 4; ++i) {
        m_cartes[i].type = static_cast<SelectionPeuple::Peuple>(i);
        m_cartes[i].hitboxBase = sf::FloatRect(
            m_zoneColonnes.left + (static_cast<float>(i) * (largCol + espacementCols)),
            m_zoneColonnes.top,
            largCol,
            m_zoneColonnes.height
        );

        const float portW = largCol * 0.64f;
        const float portH = m_zoneColonnes.height * 0.42f;
        const float portX = m_cartes[i].hitboxBase.left + (largCol - portW) * 0.5f;
        const float portY = m_cartes[i].hitboxBase.top + m_zoneColonnes.height * 0.30f;
        m_cartes[i].zonePortrait = sf::FloatRect(portX, portY, portW, portH);

        const bool sel = (m_peupleSelectionne == m_cartes[i].type);
        m_cartes[i].echelleActuelle = sel ? 1.025f : 1.0f;
        m_cartes[i].echelleCible    = m_cartes[i].echelleActuelle;
        m_cartes[i].pulsation       = sel ? 1.0f : 0.0f;
    }

    const float btnLarg = std::min(350.0f, largUtil * 0.24f);
    const float btnHaut = std::min(62.0f, hautBas * 0.22f);
    const float btnX = m_zoneFicheBas.left + m_zoneFicheBas.width - btnLarg - (largUtil * 0.025f);
    const float btnY = m_zoneFicheBas.top + m_zoneFicheBas.height - btnHaut - (hautBas * 0.10f);
    m_hitboxBoutonLancer = sf::FloatRect(btnX, btnY, btnLarg, btnHaut);

    if (!m_policeChargee) {
        return;
    }

    m_texteTitrePrincipal = std::make_unique<sf::Text>();
    m_texteTitrePrincipal->setFont(m_police);
    m_texteTitrePrincipal->setString("CHOISISSEZ VOTRE PEUPLE");
    m_texteTitrePrincipal->setCharacterSize(38);
    m_texteTitrePrincipal->setFillColor(COULEUR_OR_VIF);
    m_texteTitrePrincipal->setOutlineColor(sf::Color(10, 8, 12));
    m_texteTitrePrincipal->setOutlineThickness(2.0f);
    const sf::FloatRect bTitre = m_texteTitrePrincipal->getLocalBounds();
    m_texteTitrePrincipal->setOrigin(bTitre.left + bTitre.width / 2.0f, bTitre.top + bTitre.height / 2.0f);
    m_texteTitrePrincipal->setPosition(
        m_zoneBandeauHaut.left + m_zoneBandeauHaut.width / 2.0f,
        m_zoneBandeauHaut.top + m_zoneBandeauHaut.height * 0.37f
    );

    m_texteSousTitrePrincipal = std::make_unique<sf::Text>();
    m_texteSousTitrePrincipal->setFont(m_police);
    m_texteSousTitrePrincipal->setString("Clic ou touches [1-4] / [<- ->] pour choisir  •  [Entree] ou bouton pour lancer");
    m_texteSousTitrePrincipal->setCharacterSize(18);
    m_texteSousTitrePrincipal->setFillColor(COULEUR_TEXTE_DOUX);
    const sf::FloatRect bSous = m_texteSousTitrePrincipal->getLocalBounds();
    m_texteSousTitrePrincipal->setOrigin(bSous.left + bSous.width / 2.0f, bSous.top + bSous.height / 2.0f);
    m_texteSousTitrePrincipal->setPosition(
        m_zoneBandeauHaut.left + m_zoneBandeauHaut.width / 2.0f,
        m_zoneBandeauHaut.top + m_zoneBandeauHaut.height * 0.74f
    );

    for (size_t i = 0; i < m_cartes.size(); ++i) {
        const auto& info = m_fichesInfos[i];

        auto creerCentre = [&](const std::string& str, unsigned int taille, sf::Color col) {
            auto txt = std::make_unique<sf::Text>();
            txt->setFont(m_police);
            txt->setString(str);
            txt->setCharacterSize(taille);
            txt->setFillColor(col);
            const sf::FloatRect b = txt->getLocalBounds();
            txt->setOrigin(b.left + b.width / 2.0f, b.top + b.height / 2.0f);
            return txt;
        };

        m_cartes[i].texteRaccourci = creerCentre(info.raccourci, 16, COULEUR_TEXTE_DOUX);
        m_cartes[i].texteTitre     = creerCentre(info.titreColonne, 25, COULEUR_TEXTE_CLAIR);
        m_cartes[i].texteSousTitre = creerCentre(info.sousTitreColonne, 18, COULEUR_TEXTE_DOUX);
        m_cartes[i].texteTag       = creerCentre(info.tagColonne, 22, COULEUR_TEXTE_CLAIR);
    }

    const float gaucheFiche = m_zoneFicheBas.left + (largUtil * 0.032f);
    const float hautFiche   = m_zoneFicheBas.top;

    m_texteEnTeteFiche = std::make_unique<sf::Text>();
    m_texteEnTeteFiche->setFont(m_police);
    m_texteEnTeteFiche->setCharacterSize(26);
    m_texteEnTeteFiche->setPosition(gaucheFiche, hautFiche + (hautBas * 0.09f));

    m_texteBonus = std::make_unique<sf::Text>();
    m_texteBonus->setFont(m_police);
    m_texteBonus->setCharacterSize(20);
    m_texteBonus->setFillColor(COULEUR_TEXTE_CLAIR);
    m_texteBonus->setPosition(gaucheFiche + 14.0f, hautFiche + (hautBas * 0.30f));

    m_texteUnite = std::make_unique<sf::Text>();
    m_texteUnite->setFont(m_police);
    m_texteUnite->setCharacterSize(20);
    m_texteUnite->setFillColor(COULEUR_TEXTE_CLAIR);
    m_texteUnite->setPosition(gaucheFiche + 14.0f, hautFiche + (hautBas * 0.48f));

    m_texteSpecialite = std::make_unique<sf::Text>();
    m_texteSpecialite->setFont(m_police);
    m_texteSpecialite->setCharacterSize(20);
    m_texteSpecialite->setFillColor(COULEUR_TEXTE_CLAIR);
    m_texteSpecialite->setPosition(gaucheFiche + 14.0f, hautFiche + (hautBas * 0.66f));

    m_texteDepart = std::make_unique<sf::Text>();
    m_texteDepart->setFont(m_police);
    m_texteDepart->setCharacterSize(20);
    m_texteDepart->setFillColor(COULEUR_RESSOURCE_DEPART);
    m_texteDepart->setPosition(gaucheFiche + 14.0f, hautFiche + (hautBas * 0.83f));

    m_texteBoutonLancer = std::make_unique<sf::Text>();
    m_texteBoutonLancer->setFont(m_police);
    m_texteBoutonLancer->setString("LANCER LA PARTIE");
    m_texteBoutonLancer->setCharacterSize(22);
    m_texteBoutonLancer->setFillColor(COULEUR_TEXTE_CLAIR);
}

bool EcranSelectionPeuple::Initialiser(float largeurEcran, float hauteurEcran) {
    m_largeurEcran = largeurEcran > 0.0f ? largeurEcran : 1920.0f;
    m_hauteurEcran = hauteurEcran > 0.0f ? hauteurEcran : 1080.0f;

    m_policeChargee =
        m_police.loadFromFile("../asset/Fonts/MedievalSharp.ttf") ||
        m_police.loadFromFile("asset/Fonts/MedievalSharp.ttf") ||
        m_police.loadFromFile("C:/Windows/Fonts/georgia.ttf") ||
        m_police.loadFromFile("C:/Windows/Fonts/arial.ttf") ||
        m_police.loadFromFile("C:/Windows/Fonts/segoeui.ttf") ||
        m_police.loadFromFile("C:/Windows/Fonts/calibri.ttf");

    if (!m_policeChargee) {
        std::cerr << "[Avertissement] Aucune police chargee, affichage des cadres et images sans texte." << std::endl;
    }

    InitialiserDonneesTextuelles();
    ConstruireGeometrie();
    ChargerImagesPeuples();
    MettreAJourTextesFiche();
    return true;
}

void EcranSelectionPeuple::MettreAJourTextesFiche() {
    if (!m_policeChargee) {
        return;
    }
    const int index = static_cast<int>(m_peupleSelectionne);
    const auto& info = m_fichesInfos[index];

    if (m_texteEnTeteFiche) {
        m_texteEnTeteFiche->setString(info.titreFiche);
        m_texteEnTeteFiche->setFillColor(info.couleurSecondaire);
    }
    if (m_texteBonus) {
        m_texteBonus->setString("•  " + info.bonusMalus);
    }
    if (m_texteUnite) {
        m_texteUnite->setString("•  " + info.uniteElite);
    }
    if (m_texteSpecialite) {
        m_texteSpecialite->setString("•  " + info.specialite);
    }
    if (m_texteDepart) {
        m_texteDepart->setString("•  " + info.departRessources);
    }
}
bool EcranSelectionPeuple::MettreAJour(sf::Vector2f positionSouris, bool clicGaucheJustePresse, float deltaTime) {
    const float dt = std::min(deltaTime, 0.1f);
    m_tempsGlobal += dt;
    const float vitesseAnim = 13.0f * dt;
    m_clicGaucheMaintenu = sf::Mouse::isButtonPressed(sf::Mouse::Left);
    const bool gaucheActuel = sf::Keyboard::isKeyPressed(sf::Keyboard::Left);
    const bool droiteActuel = sf::Keyboard::isKeyPressed(sf::Keyboard::Right);
    const bool entreeActuel = sf::Keyboard::isKeyPressed(sf::Keyboard::Return) ||
                              sf::Keyboard::isKeyPressed(sf::Keyboard::Enter) ||
                              sf::Keyboard::isKeyPressed(sf::Keyboard::Space);

    const std::array<sf::Keyboard::Key, 4> touchesPeuples = {
        sf::Keyboard::Num1, sf::Keyboard::Num2, sf::Keyboard::Num3, sf::Keyboard::Num4
    };
    const std::array<sf::Keyboard::Key, 4> touchesPave = {
        sf::Keyboard::Numpad1, sf::Keyboard::Numpad2, sf::Keyboard::Numpad3, sf::Keyboard::Numpad4
    };

    int idxCourant = static_cast<int>(m_peupleSelectionne);
    if (gaucheActuel && !m_gauchePrecedent) {
        idxCourant = (idxCourant + 3) % 4;
        SelectionnerPeuple(static_cast<SelectionPeuple::Peuple>(idxCourant));
    }
    if (droiteActuel && !m_droitePrecedent) {
        idxCourant = (idxCourant + 1) % 4;
        SelectionnerPeuple(static_cast<SelectionPeuple::Peuple>(idxCourant));
    }

    for (int i = 0; i < 4; ++i) {
        const bool press = sf::Keyboard::isKeyPressed(touchesPeuples[i]) ||
                           sf::Keyboard::isKeyPressed(touchesPave[i]);
        if (press && !m_touchesChiffresPrecedentes[i]) {
            SelectionnerPeuple(static_cast<SelectionPeuple::Peuple>(i));
        }
        m_touchesChiffresPrecedentes[i] = press;
    }
    const bool validationClavier = entreeActuel && !m_entreePrecedent;
    m_gauchePrecedent = gaucheActuel;
    m_droitePrecedent = droiteActuel;
    m_entreePrecedent = entreeActuel;
    for (auto& carte : m_cartes) {
        const bool survol = carte.hitboxBase.contains(positionSouris);
        const bool selectionnee = (m_peupleSelectionne == carte.type);
        if (survol) {
            carte.echelleCible = (m_clicGaucheMaintenu && selectionnee) ? 1.015f : 1.035f;
            if (clicGaucheJustePresse && !selectionnee) {
                SelectionnerPeuple(carte.type);
            }
        } else {
            carte.echelleCible = selectionnee ? 1.022f : 1.0f;
        }
        carte.echelleActuelle = Lerp(carte.echelleActuelle, carte.echelleCible, vitesseAnim);
        carte.pulsation       = Lerp(carte.pulsation, selectionnee ? 1.0f : 0.0f, vitesseAnim);
    }
    m_survolBouton = m_hitboxBoutonLancer.contains(positionSouris);
    const float cibleBtn = m_survolBouton ? (m_clicGaucheMaintenu ? 0.985f : 1.045f) : 1.0f;
    m_echelleBoutonLancer = Lerp(m_echelleBoutonLancer, cibleBtn, vitesseAnim);
    return validationClavier || (m_survolBouton && clicGaucheJustePresse);
}
void EcranSelectionPeuple::DessinerArrierePlan(sf::RenderWindow& fenetre) const {
    fenetre.clear(COULEUR_FOND_NOCTURNE);
    constexpr float pasGrille = 64.0f;
    sf::RectangleShape ligneV({ 1.0f, m_hauteurEcran });
    ligneV.setFillColor(sf::Color(238, 194, 96, 10));
    for (float x = pasGrille; x < m_largeurEcran; x += pasGrille) {
        ligneV.setPosition(x, 0.0f);
        fenetre.draw(ligneV);
    }
    sf::RectangleShape ligneH({ m_largeurEcran, 1.0f });
    ligneH.setFillColor(sf::Color(238, 194, 96, 10));
    for (float y = pasGrille; y < m_hauteurEcran; y += pasGrille) {
        ligneH.setPosition(0.0f, y);
        fenetre.draw(ligneH);
    }
}
void EcranSelectionPeuple::DessinerCadreOrne(sf::RenderWindow& fenetre, const sf::FloatRect& zone, sf::Color fond, sf::Color bord, float epaisseur, bool avecCoins) const {
    sf::RectangleShape rect({ zone.width, zone.height });
    rect.setPosition(zone.left, zone.top);
    rect.setFillColor(fond);
    rect.setOutlineColor(bord);
    rect.setOutlineThickness(epaisseur);
    fenetre.draw(rect);

    if (zone.width > 24.0f && zone.height > 24.0f) {
        sf::RectangleShape filetInt({ zone.width - 12.0f, zone.height - 12.0f });
        filetInt.setPosition(zone.left + 6.0f, zone.top + 6.0f);
        filetInt.setFillColor(sf::Color::Transparent);
        filetInt.setOutlineColor(sf::Color(bord.r, bord.g, bord.b, 55));
        filetInt.setOutlineThickness(1.0f);
        fenetre.draw(filetInt);
    }
    if (!avecCoins) {
        return;
    }
    const float len = 14.0f;
    const float ep  = 2.5f;
    auto coin = [&](float x, float y, float sx, float sy) {
        sf::RectangleShape h({ len, ep });
        h.setPosition(sx > 0.0f ? x : x - len, sy > 0.0f ? y : y - ep);
        h.setFillColor(COULEUR_OR_VIF);
        fenetre.draw(h);
        sf::RectangleShape v({ ep, len });
        v.setPosition(sx > 0.0f ? x : x - ep, sy > 0.0f ? y : y - len);
        v.setFillColor(COULEUR_OR_VIF);
        fenetre.draw(v);
    };
    coin(zone.left + 4.0f, zone.top + 4.0f, 1.0f, 1.0f);
    coin(zone.left + zone.width - 4.0f, zone.top + 4.0f, -1.0f, 1.0f);
    coin(zone.left + 4.0f, zone.top + zone.height - 4.0f, 1.0f, -1.0f);
    coin(zone.left + zone.width - 4.0f, zone.top + zone.height - 4.0f, -1.0f, -1.0f);
}
void EcranSelectionPeuple::DessinerPortraitOuBlason(
    sf::RenderWindow& fenetre,
    int indexPeuple,
    const CartePeupleUI& carte,
    float cx,
    float cy,
    float taille,
    float temps,
    bool actif
) const {
    const auto& info = m_fichesInfos[indexPeuple];
    const float flottement = actif ? std::sin(temps * 3.0f) * 3.0f : 0.0f;
    const float yCentre = cy + flottement;
    // Cadre de portrait commun
    const float cadreW = std::max(120.0f, carte.zonePortrait.width * carte.echelleActuelle);
    const float cadreH = std::max(120.0f, carte.zonePortrait.height * carte.echelleActuelle);
    sf::RectangleShape cadrePort({ cadreW, cadreH });
    cadrePort.setOrigin(cadreW * 0.5f, cadreH * 0.5f);
    cadrePort.setPosition(cx, yCentre);
    cadrePort.setFillColor(sf::Color(16, 14, 21, 220));
    cadrePort.setOutlineColor(actif ? info.couleurSecondaire : sf::Color(115, 105, 125));
    cadrePort.setOutlineThickness(actif ? 2.5f : 1.5f);
    fenetre.draw(cadrePort);

    if (carte.imageChargee && carte.spriteImage) {
        const sf::Vector2u sz = carte.textureImage.getSize();
        if (sz.x > 0 && sz.y > 0) {
            const float ratioX = (cadreW - 8.0f) / static_cast<float>(sz.x);
            const float ratioY = (cadreH - 8.0f) / static_cast<float>(sz.y);
            const float scale  = std::min(ratioX, ratioY);
            carte.spriteImage->setScale(scale, scale);
            carte.spriteImage->setPosition(cx, yCentre);
            fenetre.draw(*carte.spriteImage);
            return;
        }
    }

    // Repli : blason géométrique si aucune image n'est chargée pour ce peuple
    const float rayon = taille * 0.44f;
    sf::CircleShape aura(rayon * 1.18f);
    aura.setOrigin(aura.getRadius(), aura.getRadius());
    aura.setPosition(cx, yCentre);
    aura.setFillColor(sf::Color(info.couleurPrincipale.r, info.couleurPrincipale.g, info.couleurPrincipale.b, actif ? 58 : 24));
    aura.setOutlineColor(sf::Color(info.couleurPrincipale.r, info.couleurPrincipale.g, info.couleurPrincipale.b, actif ? 185 : 85));
    aura.setOutlineThickness(2.0f);
    fenetre.draw(aura);
    sf::CircleShape ecu(rayon, 6);
    ecu.setOrigin(ecu.getRadius(), ecu.getRadius());
    ecu.setPosition(cx, yCentre);
    ecu.setFillColor(sf::Color(info.couleurPrincipale.r, info.couleurPrincipale.g, info.couleurPrincipale.b, actif ? 110 : 65));
    ecu.setOutlineColor(actif ? info.couleurSecondaire : sf::Color(150, 142, 130));
    ecu.setOutlineThickness(actif ? 3.0f : 2.0f);
    fenetre.draw(ecu);
    if (indexPeuple == 0) {
        sf::RectangleShape barreV({ rayon * 0.24f, rayon * 1.25f });
        barreV.setOrigin(barreV.getSize().x / 2.0f, barreV.getSize().y / 2.0f);
        barreV.setPosition(cx, yCentre);
        barreV.setFillColor(info.couleurSecondaire);

        sf::RectangleShape barreH({ rayon * 1.15f, rayon * 0.24f });
        barreH.setOrigin(barreH.getSize().x / 2.0f, barreH.getSize().y / 2.0f);
        barreH.setPosition(cx, yCentre - rayon * 0.08f);
        barreH.setFillColor(info.couleurSecondaire);

        fenetre.draw(barreV);
        fenetre.draw(barreH);
    } else if (indexPeuple == 1) {
        sf::ConvexShape etoile(8);
        const float rExt = rayon * 0.78f;
        const float rInt = rayon * 0.24f;
        const float rot = actif ? (0.14f * std::sin(temps * 2.2f)) : 0.0f;
        for (int k = 0; k < 8; ++k) {
            const float angle = (static_cast<float>(k) * PI / 4.0f) + rot;
            const float r = (k % 2 == 0) ? rExt : rInt;
            etoile.setPoint(k, { cx + std::cos(angle) * r, yCentre + std::sin(angle) * r });
        }
        etoile.setFillColor(info.couleurSecondaire);
        fenetre.draw(etoile);
    } else if (indexPeuple == 2) {
        sf::RectangleShape tete({ rayon * 1.15f, rayon * 0.36f });
        tete.setOrigin(tete.getSize().x / 2.0f, tete.getSize().y / 2.0f);
        tete.setPosition(cx, yCentre - rayon * 0.24f);
        tete.setFillColor(info.couleurSecondaire);
        sf::RectangleShape manche({ rayon * 0.24f, rayon * 1.15f });
        manche.setOrigin(manche.getSize().x / 2.0f, manche.getSize().y / 2.0f);
        manche.setPosition(cx, yCentre + rayon * 0.14f);
        manche.setFillColor(COULEUR_TEXTE_CLAIR);
        fenetre.draw(manche);
        fenetre.draw(tete);
    } else {
        sf::ConvexShape losange(4);
        losange.setPoint(0, { cx, yCentre - rayon * 0.84f });
        losange.setPoint(1, { cx + rayon * 0.72f, yCentre });
        losange.setPoint(2, { cx, yCentre + rayon * 0.84f });
        losange.setPoint(3, { cx - rayon * 0.72f, yCentre });
        losange.setFillColor(sf::Color(155, 24, 38, 230));
        losange.setOutlineColor(info.couleurSecondaire);
        losange.setOutlineThickness(2.0f);
        fenetre.draw(losange);
        sf::CircleShape coeur(rayon * 0.24f);
        coeur.setOrigin(coeur.getRadius(), coeur.getRadius());
        coeur.setPosition(cx, yCentre);
        coeur.setFillColor(info.couleurSecondaire);
        fenetre.draw(coeur);
    }
}
void EcranSelectionPeuple::Dessiner(sf::RenderWindow& fenetre) const {
    DessinerArrierePlan(fenetre);
    // 1. Bandeau supérieur : CHOISISSEZ VOTRE PEUPLE
    DessinerCadreOrne(fenetre, m_zoneBandeauHaut, COULEUR_PANNEAU_SOMBRE, COULEUR_OR_MOYEN, 2.5f, true);
    if (m_texteTitrePrincipal) fenetre.draw(*m_texteTitrePrincipal);
    if (m_texteSousTitrePrincipal) fenetre.draw(*m_texteSousTitrePrincipal);
    // 2. 4 colonnes : [HOMMES], [ELFES], [NAINS], [CHAOS]
    for (size_t i = 0; i < m_cartes.size(); ++i) {
        const auto& carte = m_cartes[i];
        const auto& info  = m_fichesInfos[i];
        const bool selectionnee = (m_peupleSelectionne == carte.type);
        const float cx   = carte.hitboxBase.left + carte.hitboxBase.width / 2.0f;
        const float cy   = carte.hitboxBase.top + carte.hitboxBase.height / 2.0f;
        const float larg = carte.hitboxBase.width * carte.echelleActuelle;
        const float haut = carte.hitboxBase.height * carte.echelleActuelle;
        if (carte.pulsation > 0.01f) {
            const float pulse = 0.5f + 0.5f * std::sin(m_tempsGlobal * 4.5f);
            const float expand = (6.0f + 4.0f * pulse) * carte.pulsation;
            sf::RectangleShape halo({ larg + expand * 2.0f, haut + expand * 2.0f });
            halo.setOrigin(halo.getSize().x / 2.0f, halo.getSize().y / 2.0f);
            halo.setPosition(cx, cy);
            halo.setFillColor(sf::Color::Transparent);
            const auto alpha = static_cast<sf::Uint8>((95.0f + 75.0f * pulse) * carte.pulsation);
            halo.setOutlineColor(sf::Color(245, 205, 105, alpha));
            halo.setOutlineThickness(2.5f);
            fenetre.draw(halo);
        }
        const sf::FloatRect zoneCarte(cx - larg / 2.0f, cy - haut / 2.0f, larg, haut);
        DessinerCadreOrne(
            fenetre,
            zoneCarte,
            selectionnee ? info.couleurFondCarte : COULEUR_PANNEAU_SOMBRE,
            selectionnee ? info.couleurSecondaire : sf::Color(82, 74, 92),
            selectionnee ? 3.5f : 2.0f,
            selectionnee
        );
        const float hautBandeCol = haut * 0.16f;
        sf::RectangleShape bandeCol({ larg - 4.0f, hautBandeCol });
        bandeCol.setOrigin(bandeCol.getSize().x / 2.0f, 0.0f);
        bandeCol.setPosition(cx, cy - haut / 2.0f + 2.0f);
        bandeCol.setFillColor(sf::Color(info.couleurPrincipale.r, info.couleurPrincipale.g, info.couleurPrincipale.b, selectionnee ? 125 : 55));
        fenetre.draw(bandeCol);
        const float tailleBlason = std::min(larg * 0.42f, haut * 0.28f);
        DessinerPortraitOuBlason(fenetre, static_cast<int>(i), carte, cx, cy + haut * 0.03f, tailleBlason, m_tempsGlobal, selectionnee);
        if (m_policeChargee) {
            if (carte.texteRaccourci) {
                carte.texteRaccourci->setFillColor(selectionnee ? info.couleurSecondaire : COULEUR_TEXTE_DOUX);
                carte.texteRaccourci->setPosition(cx - larg * 0.42f, cy - haut / 2.0f + hautBandeCol * 0.52f);
                fenetre.draw(*carte.texteRaccourci);
            }
            if (carte.texteTitre) {
                carte.texteTitre->setFillColor(selectionnee ? info.couleurSecondaire : COULEUR_TEXTE_CLAIR);
                carte.texteTitre->setPosition(cx, cy - haut / 2.0f + hautBandeCol * 0.52f);
                fenetre.draw(*carte.texteTitre);
            }
            if (carte.texteSousTitre) {
                carte.texteSousTitre->setPosition(cx, cy - haut * 0.22f);
                fenetre.draw(*carte.texteSousTitre);
            }
            if (carte.texteTag) {
                carte.texteTag->setFillColor(selectionnee ? info.couleurPrincipale : COULEUR_TEXTE_CLAIR);
                carte.texteTag->setPosition(cx, cy + haut * 0.34f);
                fenetre.draw(*carte.texteTag);
            }
        }
    }
    // 3. Panneau du bas : Fiche détaillée
    DessinerCadreOrne(fenetre, m_zoneFicheBas, COULEUR_PANNEAU_SOMBRE, COULEUR_OR_MOYEN, 2.5f, true);
    const int idxSel = static_cast<int>(m_peupleSelectionne);
    sf::RectangleShape barreAccent({ 7.0f, m_zoneFicheBas.height - 24.0f });
    barreAccent.setPosition(m_zoneFicheBas.left + 14.0f, m_zoneFicheBas.top + 12.0f);
    barreAccent.setFillColor(m_fichesInfos[idxSel].couleurPrincipale);
    fenetre.draw(barreAccent);
    if (m_texteEnTeteFiche) fenetre.draw(*m_texteEnTeteFiche);
    if (m_texteBonus)       fenetre.draw(*m_texteBonus);
    if (m_texteUnite)       fenetre.draw(*m_texteUnite);
    if (m_texteSpecialite)  fenetre.draw(*m_texteSpecialite);
    if (m_texteDepart)      fenetre.draw(*m_texteDepart);

    // 4. Bouton LANCER LA PARTIE en bas à droite
    const float btnCx = m_hitboxBoutonLancer.left + m_hitboxBoutonLancer.width / 2.0f;
    const float btnCy = m_hitboxBoutonLancer.top + m_hitboxBoutonLancer.height / 2.0f;
    const float btnW  = m_hitboxBoutonLancer.width * m_echelleBoutonLancer;
    const float btnH  = m_hitboxBoutonLancer.height * m_echelleBoutonLancer;
    sf::RectangleShape ombreBtn({ btnW, btnH });
    ombreBtn.setOrigin(btnW / 2.0f, btnH / 2.0f);
    ombreBtn.setPosition(btnCx + 3.0f, btnCy + 4.0f);
    ombreBtn.setFillColor(sf::Color(0, 0, 0, 120));
    fenetre.draw(ombreBtn);
    sf::RectangleShape btnRect({ btnW, btnH });
    btnRect.setOrigin(btnW / 2.0f, btnH / 2.0f);
    btnRect.setPosition(btnCx, btnCy);
    btnRect.setFillColor(m_survolBouton ? sf::Color(168, 52, 40) : sf::Color(118, 36, 30));
    sf::Color COULEUR_OR_SOMBRE;
    btnRect.setOutlineColor(m_survolBouton ? COULEUR_OR_VIF : COULEUR_OR_SOMBRE);
    btnRect.setOutlineThickness(m_survolBouton ? 3.0f : 2.0f);
    fenetre.draw(btnRect);
    if (m_texteBoutonLancer) {
        m_texteBoutonLancer->setFillColor(m_survolBouton ? COULEUR_OR_VIF : COULEUR_TEXTE_CLAIR);
        const sf::FloatRect bBtn = m_texteBoutonLancer->getLocalBounds();
        m_texteBoutonLancer->setOrigin(bBtn.left + bBtn.width / 2.0f, bBtn.top + bBtn.height / 2.0f);
        m_texteBoutonLancer->setPosition(btnCx, btnCy);
        fenetre.draw(*m_texteBoutonLancer);
    }
}