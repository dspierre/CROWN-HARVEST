//
// Created by pmboulnois on 24/11/2026.
//

#pragma once

#include <string>
#include <vector>
#include "raylib.h"

// --- ENUMS ---
enum class TypeBatiment { SCIERIE, CARRIERE, FERME, MAISON };
enum class TypeRessource { AUCUNE, BOIS, NOURRITURE, PIERRE };
enum class EtatPaysan { LIBRE, VERS_BATIMENT, RECOLTE, RETOUR_STOCK };
enum class Saison { PRINTEMPS, ETE, AUTOMNE, HIVER };
enum class Peuple { ELFES, NAINS, HOMMES, CHAOS };

// --- STRUCTURES ---
struct GestionRessources {
    double orTotal = 200.0;
    double boisTotal = 150.0;
    double pierreTotal = 100.0;
    double manaTotal = 50.0;

    int populationMax = 5;
    int paysansTotaux = 3;
    int paysansDisponibles = 3;

    // Stock réel vs capacité/flux et consommation
    double nourritureStock = 50.0;
    int nourritureProduite = 0;
    int nourritureConsommee = 0;
    bool estEnFamine = false;
};

struct BatimentProduction {
    int id = 0;
    TypeBatiment type = TypeBatiment::SCIERIE;
    int paysansAssignes = 0;
    int paysansMax = 3;
    double productionBase = 1.0;
    double bonusParPaysan = 1.5;
    Vector2 position{0.0f, 0.0f};
};

struct Paysan {
    int id = 0;
    EtatPaysan etat = EtatPaysan::LIBRE;
    int batimentCibleId = -1; // -1 = aucune cible
    TypeRessource ressourcePortee = TypeRessource::AUCUNE;
    double quantitePortee = 0.0;
    double capaciteMax = 10.0;
    double timerAction = 0.0;
};

struct Unite {
    double degatsBase = 20.0;
    double vitesseBase = 5.0;
    double multFamine = 1.0;
    double bonusDegats = 0.0;
    double bonusVitesse = 0.0;
};

// --- OUTILS INTERNES ---
void JouerSon(const std::string& nomFichier);
TypeRessource RessourceDuBatiment(TypeBatiment type);
BatimentProduction* TrouverBatimentParId(std::vector<BatimentProduction>& batiments, int id);
double ObtenirMultSaison(Saison saison);

// --- CONTRÔLE INDIVIDUEL D'UN PAYSAN ---
void LibererPaysan(Paysan& paysan,
                   std::vector<BatimentProduction>& batiments,
                   GestionRessources& ressources);

bool AssignerPaysanCible(Paysan& paysan,
                         BatimentProduction& cible,
                         std::vector<BatimentProduction>& batiments,
                         GestionRessources& ressources);

void DetruireBatiment(BatimentProduction& batiment,
                      std::vector<Paysan>& paysans,
                      GestionRessources& ressources);

// --- BOUCLE INDIVIDUELLE DES PAYSANS (RECOLTE + TRANSPORT) ---
void MettreAJourPaysans(std::vector<Paysan>& paysans,
                       std::vector<BatimentProduction>& batiments,
                       GestionRessources& ressources,
                       Saison saisonActuelle,
                       Peuple peuple,
                       double deltaTime);

// --- FAMINE, CONSOMMATION DYNAMIQUE ET STATS D'UNITÉ ---
void AppliquerMalusFamineArmee(std::vector<Unite>& listeSoldats, double multFamineCible);
double CalculerDegatsEffectifs(const Unite& unite);
double CalculerVitesseEffective(const Unite& unite);

void MettreAJourFamineEtConsommation(const std::vector<BatimentProduction>& listeBatiments,
                                     std::vector<Unite>& listeSoldats,
                                     GestionRessources& ressources,
                                     Saison saisonActuelle,
                                     Peuple peuple,
                                     double deltaTime,
                                     int nombreHeros = 1);