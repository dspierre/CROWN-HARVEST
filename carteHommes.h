// Campagne.h
// Données et logique de la campagne de Valmorin, sans aucune dépendance graphique.
// Utilisable telle quelle depuis la fenêtre de la carte comme depuis une fenêtre de bataille.
#pragma once

#include <algorithm>
#include <array>
#include <fstream>
#include <set>
#include <string>
#include <vector>

struct ZoneCliquable {
    int id;            // numéro de bataille
    int etape;         // 1 à 8
    std::string nom;
    float x;           // repère 0..1000 sur la largeur de la carte
    float y;           // repère 0..1000 sur la hauteur de la carte
    float rayon;       // dans le même repère
};

inline const std::vector<ZoneCliquable> carteHommes = {
    // ÉTAPE 1 : Le Fief d'Origine (1)
    { 1, 1, "Fief de Cap-Brume", 331.0f, 805.0f, 25.0f },
    // ÉTAPE 2 : Les Baronnies (3)
    { 2, 2, "Baronnie du Val-Vert", 286.0f, 732.0f, 25.0f },
    { 3, 2, "Baronnie de Pierrefeu", 286.0f, 646.0f, 25.0f },
    { 4, 2, "Baronnie de Clairval", 336.0f, 646.0f, 25.0f },
    // ÉTAPE 3 : Les Vicomtés (4)
    { 5, 3, "Vicomté du Gué", 306.0f, 526.0f, 25.0f },
    { 6, 3, "Vicomté de Ferrière", 338.0f, 434.0f, 25.0f },
    { 7, 3, "Vicomté de Sylvain", 275.0f, 405.0f, 25.0f },
    { 8, 3, "Vicomté de Rochefort", 325.0f, 256.0f, 25.0f },
    // ÉTAPE 4 : Les Comtés (3)
    { 9, 4, "Comté de Montfauve", 556.0f, 232.0f, 25.0f },
    { 10, 4, "Comté de Lorange", 716.0f, 360.0f, 25.0f },
    { 11, 4, "Comté de Brumeval", 716.0f, 616.0f, 25.0f },
    // ÉTAPE 5 : Les Marquisats / Marches (4)
    { 12, 5, "Marche de l'Ouest", 228.0f, 456.0f, 25.0f },
    { 13, 5, "Marche du Nord", 462.0f, 174.0f, 25.0f },
    { 14, 5, "Marche de l'Est", 772.0f, 560.0f, 25.0f },
    { 15, 5, "Marche des Cimes", 550.0f, 825.0f, 25.0f },
    // ÉTAPE 6 : Les Duchés (4)
    { 16, 6, "Duché de Morvaline", 376.0f, 725.0f, 25.0f },
    { 17, 6, "Duché de Hautecombe", 396.0f, 326.0f, 25.0f },
    { 18, 6, "Duché d'Ostrevaux", 630.0f, 276.0f, 25.0f },
    { 19, 6, "Duché de Clémence", 630.0f, 725.0f, 25.0f },
    // ÉTAPE 7 : La Principauté Royale (4)
    { 20, 7, "Citadelle Sainte-Alix", 430.0f, 502.0f, 25.0f },
    { 21, 7, "Citadelle Montroyal", 500.0f, 366.0f, 25.0f },
    { 22, 7, "Citadelle Belrive", 572.0f, 502.0f, 25.0f },
    { 23, 7, "Citadelle Roche-Garde", 500.0f, 636.0f, 25.0f },
    // ÉTAPE 8 : La Capitale Royale (Batailles 24 et 25)
    { 24, 8, "Valmorin (Capitale Royale)", 500.0f, 500.0f, 35.0f }
};

inline constexpr int ID_CAPITALE = 24;
inline constexpr int BATAILLE_FINALE = 25;
inline constexpr int TOTAL_BATAILLES = 25;

struct InfoEtape {
    const char* age;
    const char* titre;
    const char* objectif;
};

inline const std::array<InfoEtape, 9> etapes = {{
    { "", "", "" },
    { "Fief", "Châtelain", "Relever les palissades et rassembler les premiers habitants." },
    { "Baronnie", "Baron", "Bâtir une tour de guet et lever une milice." },
    { "Vicomté", "Vicomte", "Sécuriser les routes et lever l'impôt de la vicomté." },
    { "Comté", "Comte", "Réunir les vassaux et tenir le tribunal du comté." },
    { "Marquisat", "Marquis", "Fortifier la frontière et repousser les raids venus de la mer." },
    { "Duché", "Duc", "Convoquer l'ost ducal et mater les seigneurs rebelles." },
    { "Principauté", "Prince", "Prendre la citadelle qui garde l'accès à la capitale." },
    { "Capitale", "Roi de Valmorin", "Faire tomber la capitale royale et recevoir la couronne." }
}};

enum class Statut { Verrouille, Ouvert, Termine };

class Campagne {
public:
    std::set<int> gagnees;  // numéros des batailles gagnées

    [[nodiscard]] static int derniereBataille(const ZoneCliquable& z) {
        return z.id == ID_CAPITALE ? BATAILLE_FINALE : z.id;
    }

    [[nodiscard]] bool terminee(const ZoneCliquable& z) const {
        return gagnees.count(derniereBataille(z)) > 0;
    }

    [[nodiscard]] Statut statut(const ZoneCliquable& z) const {
        if (terminee(z)) {
            return Statut::Termine;
        }
        if (z.etape <= 1) {
            return Statut::Ouvert;
        }
        for (const auto& autre : carteHommes) {
            if (autre.etape == z.etape - 1 && terminee(autre)) {
                return Statut::Ouvert;
            }
        }
        return Statut::Verrouille;
    }

    // Bataille à livrer maintenant sur cette zone (24 puis 25 pour la capitale).
    [[nodiscard]] int prochaineBataille(const ZoneCliquable& z) const {
        if (z.id == ID_CAPITALE && gagnees.count(ID_CAPITALE) > 0) {
            return BATAILLE_FINALE;
        }
        return z.id;
    }

    [[nodiscard]] int zonesOuvertes() const {
        int n = 0;
        for (const auto& z : carteHommes) {
            if (statut(z) == Statut::Ouvert) {
                ++n;
            }
        }
        return n;
    }

    // Plus haute étape où au moins une zone est conquise.
    [[nodiscard]] int rang() const {
        int r = 0;
        for (const auto& z : carteHommes) {
            if (terminee(z)) {
                r = std::max(r, z.etape);
            }
        }
        return r;
    }

    bool sauver(const std::string& chemin = "campagne.sav") const {
        std::ofstream f(chemin);
        if (!f) {
            return false;
        }
        for (int id : gagnees) {
            f << id << "\n";
        }
        return static_cast<bool>(f);
    }

    bool charger(const std::string& chemin = "campagne.sav") {
        std::ifstream f(chemin);
        if (!f) {
            return false;
        }
        gagnees.clear();
        int id = 0;
        while (f >> id) {
            if (id >= 1 && id <= TOTAL_BATAILLES) {
                gagnees.insert(id);
            }
        }
        return true;
    }
};