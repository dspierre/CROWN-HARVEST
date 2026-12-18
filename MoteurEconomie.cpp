#include "MoteurEconomie.h"
#include <algorithm>
#include <cmath>
#include <iostream>
// --- OUTILS INTERNES ---
void JouerSon(const std::string& nomFichier) {
    std::cout << "  [Audio] Lecture de " << nomFichier << "\n";
}
TypeRessource RessourceDuBatiment(TypeBatiment type) {
    switch (type) {
        case TypeBatiment::SCIERIE:  return TypeRessource::BOIS;
        case TypeBatiment::FERME:    return TypeRessource::NOURRITURE;
        case TypeBatiment::CARRIERE: return TypeRessource::PIERRE;
        case TypeBatiment::MAISON:   return TypeRessource::AUCUNE;
    }
    return TypeRessource::AUCUNE;
}
BatimentProduction* TrouverBatimentParId(std::vector<BatimentProduction>& batiments, int id) {
    for (auto& b : batiments) {
        if (b.id == id) {
            return &b;
        }
    }
    return nullptr;
}
double ObtenirMultSaison(Saison saison) {
    switch (saison) {
        case Saison::PRINTEMPS: return 1.00;
        case Saison::ETE:       return 1.10;
        case Saison::AUTOMNE:   return 1.20;
        case Saison::HIVER:     return 0.60;
    }
    return 1.00;
}
// --- CONTRÔLE INDIVIDUEL D'UN PAYSAN ---
void LibererPaysan(Paysan& paysan,
                   std::vector<BatimentProduction>& batiments,
                   GestionRessources& ressources) {
    if (paysan.etat == EtatPaysan::LIBRE && paysan.batimentCibleId == -1) {
        return;
    }
    if (paysan.batimentCibleId != -1) {
        BatimentProduction* ancienBat = TrouverBatimentParId(batiments, paysan.batimentCibleId);
        if (ancienBat != nullptr && ancienBat->paysansAssignes > 0) {
            ancienBat->paysansAssignes -= 1;
        }
    }

    paysan.batimentCibleId = -1;
    paysan.ressourcePortee = TypeRessource::AUCUNE;
    paysan.quantitePortee = 0.0;
    paysan.timerAction = 0.0;
    paysan.etat = EtatPaysan::LIBRE;
    ressources.paysansDisponibles += 1;
    JouerSon("Clic_Retirer.wav");
}

bool AssignerPaysanCible(Paysan& paysan,
                         BatimentProduction& cible,
                         std::vector<BatimentProduction>& batiments,
                         GestionRessources& ressources) {
    if (cible.type == TypeBatiment::MAISON) {
        return false;
    }
    if (paysan.batimentCibleId == cible.id && paysan.etat != EtatPaysan::LIBRE) {
        return true;
    }
    if (cible.paysansAssignes >= cible.paysansMax) {
        return false;
    }
    if (paysan.etat != EtatPaysan::LIBRE) {
        LibererPaysan(paysan, batiments, ressources);
    }
    if (ressources.paysansDisponibles <= 0) {
        return false;
    }

    cible.paysansAssignes += 1;
    ressources.paysansDisponibles -= 1;
    paysan.batimentCibleId = cible.id;
    paysan.ressourcePortee = RessourceDuBatiment(cible.type);
    paysan.quantitePortee = 0.0;
    paysan.timerAction = 0.0;
    paysan.etat = EtatPaysan::VERS_BATIMENT;
    JouerSon("Clic_Assigner.wav");
    return true;
}

void DetruireBatiment(BatimentProduction& batiment,
                      std::vector<Paysan>& paysans,
                      GestionRessources& ressources) {
    for (auto& p : paysans) {
        if (p.batimentCibleId == batiment.id) {
            p.batimentCibleId = -1;
            p.ressourcePortee = TypeRessource::AUCUNE;
            p.quantitePortee = 0.0;
            p.timerAction = 0.0;
            p.etat = EtatPaysan::LIBRE;
            ressources.paysansDisponibles += 1;
        }
    }
    batiment.paysansAssignes = 0;

    if (batiment.type == TypeBatiment::MAISON) {
        ressources.populationMax -= 5;
    }
}

// --- BOUCLE INDIVIDUELLE DES PAYSANS (RECOLTE + TRANSPORT) ---
void MettreAJourPaysans(std::vector<Paysan>& paysans,
                       std::vector<BatimentProduction>& batiments,
                       GestionRessources& ressources,
                       Saison saisonActuelle,
                       Peuple peuple,
                       double deltaTime) {
    const double multSaison = ObtenirMultSaison(saisonActuelle);

    for (auto& paysan : paysans) {
        if (paysan.etat == EtatPaysan::LIBRE) {
            ressources.orTotal += 0.5 * deltaTime;
            continue;
        }

        BatimentProduction* cible = TrouverBatimentParId(batiments, paysan.batimentCibleId);
        if (cible == nullptr) {
            paysan.etat = EtatPaysan::LIBRE;
            paysan.batimentCibleId = -1;
            ressources.paysansDisponibles += 1;
            continue;
        }

        paysan.timerAction += deltaTime;

        if (paysan.etat == EtatPaysan::VERS_BATIMENT) {
            if (paysan.timerAction >= 1.0) {
                paysan.timerAction -= 1.0;
                paysan.etat = EtatPaysan::RECOLTE;
            }
        } else if (paysan.etat == EtatPaysan::RECOLTE) {
            const int nbAssignes = std::max(1, cible->paysansAssignes);
            double vitesseRecolte = (cible->productionBase + (cible->bonusParPaysan / nbAssignes)) * multSaison;

            if (cible->type == TypeBatiment::SCIERIE && peuple == Peuple::ELFES) {
                vitesseRecolte *= 1.25;
            } else if (cible->type == TypeBatiment::CARRIERE && peuple == Peuple::NAINS) {
                vitesseRecolte *= 1.35;
            } else if (cible->type == TypeBatiment::FERME) {
                if (peuple == Peuple::HOMMES) vitesseRecolte *= 1.20;
                if (peuple == Peuple::CHAOS)  vitesseRecolte *= 0.70;
            }

            paysan.quantitePortee += vitesseRecolte * deltaTime;

            if (paysan.quantitePortee >= paysan.capaciteMax) {
                paysan.quantitePortee = paysan.capaciteMax;
                paysan.timerAction = 0.0;
                paysan.etat = EtatPaysan::RETOUR_STOCK;
            }
        } else if (paysan.etat == EtatPaysan::RETOUR_STOCK) {
            if (paysan.timerAction >= 1.0) {
                paysan.timerAction -= 1.0;

                if (paysan.ressourcePortee == TypeRessource::BOIS) {
                    ressources.boisTotal += paysan.quantitePortee;
                } else if (paysan.ressourcePortee == TypeRessource::NOURRITURE) {
                    ressources.nourritureStock += paysan.quantitePortee;
                } else if (paysan.ressourcePortee == TypeRessource::PIERRE) {
                    ressources.pierreTotal += paysan.quantitePortee;
                }

                paysan.quantitePortee = 0.0;
                paysan.etat = EtatPaysan::RECOLTE;
            }
        }
    }
}

// --- FAMINE, CONSOMMATION DYNAMIQUE ET STATS D'UNITÉ ---
void AppliquerMalusFamineArmee(std::vector<Unite>& listeSoldats, double multFamineCible) {
    for (auto& unite : listeSoldats) {
        unite.multFamine = multFamineCible;
    }
}

double CalculerDegatsEffectifs(const Unite& unite) {
    double multAutres = std::max(0.1, 1.0 + unite.bonusDegats);
    return unite.degatsBase * unite.multFamine * multAutres;
}

double CalculerVitesseEffective(const Unite& unite) {
    double multAutres = std::max(0.1, 1.0 + unite.bonusVitesse);
    return unite.vitesseBase * unite.multFamine * multAutres;
}

void MettreAJourFamineEtConsommation(const std::vector<BatimentProduction>& listeBatiments,
                                     std::vector<Unite>& listeSoldats,
                                     GestionRessources& ressources,
                                     Saison saisonActuelle,
                                     Peuple peuple,
                                     double deltaTime,
                                     int nombreHeros) {
    double totalNourriture = 0.0;
    const double multSaison = ObtenirMultSaison(saisonActuelle);

    for (const auto& batiment : listeBatiments) {
        if (batiment.type == TypeBatiment::FERME) {
            double prodFerme = (4.0 + (batiment.paysansAssignes * 4.0)) * multSaison;
            if (peuple == Peuple::HOMMES) prodFerme *= 1.20;
            if (peuple == Peuple::CHAOS)  prodFerme *= 0.70;
            totalNourriture += prodFerme;
        }
    }
    ressources.nourritureProduite = static_cast<int>(std::llround(totalNourriture));

    ressources.nourritureConsommee =
        ressources.paysansTotaux + static_cast<int>(listeSoldats.size()) + (nombreHeros * 3);

    ressources.nourritureStock -= ressources.nourritureConsommee * deltaTime;

    if (ressources.nourritureStock <= 0.0) {
        ressources.nourritureStock = 0.0;
        ressources.estEnFamine = true;
        AppliquerMalusFamineArmee(listeSoldats, 0.60);
    } else {
        ressources.estEnFamine = false;
        AppliquerMalusFamineArmee(listeSoldats, 1.00);
    }
}