//
// Created by pmboulnois on 25/11/2026.
//
// "La Forêt-Monde des Elfes" : données et logique de la campagne, sans dépendance graphique.
// Repère de la carte : 1920 x 1080 (16:9), origine en haut à gauche.
#pragma once

#include <algorithm>
#include <fstream>
#include <set>
#include <string>
#include <utility>
#include <vector>

inline constexpr float LARGEUR_CARTE_ELFES = 1920.0f;
inline constexpr float HAUTEUR_CARTE_ELFES = 1080.0f;

struct ZoneCliquable {
    int id;            // numéro de bataille (1 à 25)
    int etape;         // 1 à 8, c'est aussi le numéro du badge
    std::string nom;
    float x, y;        // repère 1920 x 1080
    float rayon;       // rayon de la zone cliquable et de l'icône
};

inline const std::vector<ZoneCliquable> carteElfes = {
    // ÉTAPE 1 : LA LISIÈRE BRISÉE (1)
    { 1, 1, "Lisière Brisée", 500.0f, 940.0f, 40.0f },
    // ÉTAPE 2 : LES SENTIERS OUBLIÉS (3)
    { 2, 2, "Sentier des Mousses", 220.0f, 705.0f, 40.0f },
    { 3, 2, "Gué d'Argent", 250.0f, 395.0f, 40.0f },
    { 4, 2, "Croisée des Fougères", 600.0f, 200.0f, 40.0f },
    // ÉTAPE 3 : LES BOSQUETS SACRÉS (4)
    { 5, 3, "Bosquet de l'Aube", 1020.0f, 150.0f, 40.0f },
    { 6, 3, "Clairière des Sources", 1385.0f, 245.0f, 40.0f },
    { 7, 3, "Vallon des Murmures", 1610.0f, 415.0f, 40.0f },
    { 8, 3, "Bois Étoilé", 1640.0f, 640.0f, 40.0f },
    // ÉTAPE 4 : LA HAUTE CANOPÉE (3)
    { 9, 4, "Nid-d'Aigle Sylvestre", 1400.0f, 800.0f, 40.0f },
    { 10, 4, "Citadelle des Feuilles", 1110.0f, 900.0f, 40.0f },
    { 11, 4, "Bastion du Vent", 790.0f, 905.0f, 40.0f },
    // ÉTAPE 5 : LES CERCLES DE PIERRE (4)
    { 12, 5, "Cercle de Lune", 545.0f, 640.0f, 40.0f },
    { 13, 5, "Pierre-Étoile", 505.0f, 400.0f, 40.0f },
    { 14, 5, "Autel des Saisons", 1415.0f, 395.0f, 40.0f },
    { 15, 5, "Sanctuaire Runique", 1385.0f, 595.0f, 40.0f },
    // ÉTAPE 6 : LES PROVINCES DES GÉANTS (4)
    { 16, 6, "Cité de Loth-Ael", 730.0f, 345.0f, 40.0f },
    { 17, 6, "Cité de Sylvandar", 1190.0f, 345.0f, 40.0f },
    { 18, 6, "Cité d'Elenwe", 1190.0f, 735.0f, 40.0f },
    { 19, 6, "Cité de Thrandor", 745.0f, 715.0f, 40.0f },
    // ÉTAPE 7 : LES RACINES ÉTERNELLES (4)
    { 20, 7, "Racine Nord", 960.0f, 330.0f, 40.0f },
    { 21, 7, "Racine Sud", 960.0f, 750.0f, 40.0f },
    { 22, 7, "Racine Est", 1230.0f, 540.0f, 40.0f },
    { 23, 7, "Racine Ouest", 690.0f, 540.0f, 40.0f },
    // ÉTAPE 8 : L'ARBRE-MONDE (batailles 24 et 25)
    { 24, 8, "Cœur de l'Arbre-Monde", 960.0f, 545.0f, 56.0f }
};

inline constexpr int ID_ARBRE_MONDE = 24;
inline constexpr int BATAILLE_FINALE = 25;
inline constexpr int TOTAL_BATAILLES = 25;

struct Etiquette {
    int id;
    float x, y, w, h;
    const char* ligne1;
    const char* ligne2;
};

inline const std::vector<Etiquette> etiquettesElfes = {
    { 1, 392.0f, 1002.0f, 216.0f, 44.0f, "Lisière Brisée", nullptr },
    { 2, 282.4f, 704.3f, 281.0f, 44.0f, "Sentier des Mousses", nullptr },
    { 3, 155.0f, 289.0f, 190.0f, 44.0f, "Gué d'Argent", nullptr },
    { 4, 243.7f, 156.0f, 294.0f, 44.0f, "Croisée des Fougères", nullptr },
    { 5, 892.5f, 44.0f, 255.0f, 44.0f, "Bosquet de l'Aube", nullptr },
    { 6, 1231.5f, 139.0f, 307.0f, 44.0f, "Clairière des Sources", nullptr },
    { 7, 1510.0f, 202.5f, 281.0f, 44.0f, "Vallon des Murmures", nullptr },
    { 8, 1702.0f, 618.0f, 177.0f, 44.0f, "Bois Étoilé", nullptr },
    { 9, 1246.5f, 862.0f, 307.0f, 44.0f, "Nid-d'Aigle Sylvestre", nullptr },
    { 10, 950.0f, 962.0f, 320.0f, 44.0f, "Citadelle des Feuilles", nullptr },
    { 11, 675.5f, 967.0f, 229.0f, 44.0f, "Bastion du Vent", nullptr },
    { 12, 267.0f, 618.0f, 216.0f, 44.0f, "Cercle de Lune", nullptr },
    { 13, 276.4f, 470.3f, 203.0f, 44.0f, "Pierre-Étoile", nullptr },
    { 14, 1533.6f, 263.4f, 255.0f, 44.0f, "Autel des Saisons", nullptr },
    { 15, 1465.3f, 765.9f, 268.0f, 44.0f, "Sanctuaire Runique", nullptr },
    { 16, 654.9f, 107.1f, 242.0f, 44.0f, "Cité de Loth-Ael", nullptr },
    { 17, 1062.5f, 239.0f, 255.0f, 44.0f, "Cité de Sylvandar", nullptr },
    { 18, 1066.7f, 610.7f, 203.0f, 44.0f, "Cité d'Elenwe", nullptr },
    { 19, 395.9f, 767.1f, 242.0f, 44.0f, "Cité de Thrandor", nullptr },
    { 20, 871.5f, 224.0f, 177.0f, 44.0f, "Racine Nord", nullptr },
    { 21, 878.0f, 812.0f, 164.0f, 44.0f, "Racine Sud", nullptr },
    { 22, 1014.8f, 458.7f, 164.0f, 44.0f, "Racine Est", nullptr },
    { 23, 291.9f, 549.9f, 190.0f, 44.0f, "Racine Ouest", nullptr },
    { 24, 717.8f, 405.8f, 203.0f, 74.0f, "Cœur de", "l'Arbre-Monde" }
};

struct Sentier {
    int de, vers;
    float c1x, c1y, c2x, c2y;
};

inline const std::vector<Sentier> sentiersElfes = {
    { 1, 2, 452.6f, 808.8f, 285.4f, 814.7f },
    { 2, 3, 170.2f, 596.9f, 275.9f, 500.8f },
    { 3, 4, 399.6f, 391.8f, 464.1f, 227.7f },
    { 4, 5, 732.7f, 133.9f, 884.9f, 196.3f },
    { 5, 6, 1127.9f, 229.7f, 1272.1f, 184.6f },
    { 6, 7, 1495.4f, 253.2f, 1514.0f, 387.6f },
    { 7, 8, 1570.3f, 495.9f, 1659.8f, 561.8f },
    { 8, 9, 1599.6f, 751.0f, 1455.9f, 712.3f },
    { 9, 10, 1284.7f, 776.3f, 1217.4f, 901.0f },
    { 10, 11, 1005.2f, 951.6f, 895.1f, 873.4f },
    { 11, 12, 657.8f, 865.1f, 656.7f, 698.9f },
    { 9, 15, 1434.9f, 729.4f, 1366.0f, 664.4f },
    { 12, 13, 482.5f, 569.0f, 547.8f, 474.3f },
    { 15, 14, 1444.3f, 536.4f, 1375.4f, 456.5f },
    { 13, 16, 588.7f, 420.7f, 650.1f, 339.8f },
    { 14, 17, 1332.1f, 417.5f, 1269.5f, 338.1f },
    { 15, 18, 1291.5f, 600.6f, 1271.8f, 713.2f },
    { 12, 19, 628.6f, 617.9f, 668.5f, 718.3f },
    { 16, 20, 808.5f, 380.0f, 882.5f, 311.0f },
    { 17, 22, 1164.0f, 417.4f, 1240.3f, 470.8f },
    { 18, 21, 1111.5f, 700.0f, 1037.5f, 769.0f },
    { 19, 23, 765.0f, 645.3f, 685.3f, 604.9f }
};

inline const std::vector<std::pair<int, int>> racinesElfes = { { 20, 24 }, { 21, 24 }, { 22, 24 }, { 23, 24 } };

struct PointF { float x, y; };
inline const std::vector<std::vector<PointF>> rivieresElfes = {
    { { 805.0f, 40.0f }, { 790.0f, 120.0f }, { 870.0f, 190.0f }, { 850.0f, 270.0f }, { 835.0f, 340.0f }, { 895.0f, 380.0f }, { 872.0f, 462.0f } },
    { { 1860.0f, 470.0f }, { 1780.0f, 520.0f }, { 1710.0f, 520.0f }, { 1650.0f, 515.0f }, { 1560.0f, 505.0f }, { 1500.0f, 500.0f }, { 1420.0f, 485.0f }, { 1360.0f, 495.0f }, { 1300.0f, 470.0f }, { 1215.0f, 465.0f }, { 1180.0f, 462.0f }, { 1135.0f, 470.0f }, { 1100.0f, 478.0f } },
    { { 70.0f, 470.0f }, { 130.0f, 505.0f }, { 200.0f, 525.0f }, { 270.0f, 520.0f }, { 310.0f, 518.0f }, { 330.0f, 522.0f }, { 345.0f, 526.0f } }
};

struct Lac { float x, y, rx, ry; };
inline constexpr Lac LAC_SACRE = { 960.0f, 540.0f, 215.0f, 130.0f };
inline constexpr Lac BASSIN = { 360.0f, 530.0f, 46.0f, 26.0f };

struct Rect { float x, y, w, h; };
inline constexpr Rect RECT_TITRE = { 28.0f, 24.0f, 612.0f, 106.0f };
inline constexpr Rect RECT_LEGENDE = { 28.0f, 822.0f, 300.0f, 230.0f };
inline constexpr Rect RECT_BOUSSOLE = { 1690.0f, 870.0f, 202.0f, 190.0f };

// ------------------------------------------------------------------ étapes et rangs

struct InfoEtape {
    const char* nom;
    const char* rang;
    const char* objectif;
};

inline const InfoEtape etapesElfes[9] = {
    { "", "", "" },
    { "La Lisière Brisée", "Veilleur", "Reprendre l'avant-poste de la lisière et rouvrir l'entrée de la forêt." },
    { "Les Sentiers Oubliés", "Pisteur", "Rétablir les 3 postes de garde reliés par les sentiers oubliés." },
    { "Les Bosquets Sacrés", "Gardien", "Libérer les 4 clairières anciennes des bosquets sacrés." },
    { "La Haute Canopée", "Maître-Archer", "Reprendre les 3 citadelles suspendues dans les arbres géants." },
    { "Les Cercles de Pierre", "Tisseur", "Rallumer les 4 cercles de menhirs runiques et leur magie bleue et verte." },
    { "Les Provinces des Géants", "Seigneur des Ramures", "Délivrer les 4 grandes cités arboricoles qui entourent le cœur." },
    { "Les Racines Éternelles", "Voix de la Nature", "Tenir les 4 ponts de racines géantes qui protègent le centre." },
    { "L'Arbre-Monde", "Haut-Monarque", "Atteindre le cœur de l'Arbre-Monde et livrer la bataille finale (batailles 24 et 25)." }
};

// ------------------------------------------------------------------ campagne

enum class Statut { Verrouille, Ouvert, Termine };

class CampagneElfes {
public:
    std::set<int> gagnees;

    static const ZoneCliquable& zone(int id) {
        for (const auto& z : carteElfes) {
            if (z.id == id) return z;
        }
        return carteElfes.front();
    }

    static const ZoneCliquable& parId(int id) {
        return zone(id);
    }

    static int derniereBataille(const ZoneCliquable& z) {
        return z.id == ID_ARBRE_MONDE ? BATAILLE_FINALE : z.id;
    }

    [[nodiscard]] bool terminee(const ZoneCliquable& z) const {
        return gagnees.count(derniereBataille(z)) > 0;
    }

    [[nodiscard]] bool etapeTerminee(int etape) const {
        if (etape < 1 || etape > 8) return false;
        for (const auto& z : carteElfes) {
            if (z.etape == etape && !terminee(z)) return false;
        }
        return true;
    }

    [[nodiscard]] Statut statut(const ZoneCliquable& z) const {
        if (terminee(z)) return Statut::Termine;
        if (z.etape <= 1) return Statut::Ouvert;
        for (const auto& autre : carteElfes) {
            if (autre.etape == z.etape - 1 && terminee(autre)) return Statut::Ouvert;
        }
        return Statut::Verrouille;
    }

    [[nodiscard]] int prochaineBataille(const ZoneCliquable& z) const {
        if (z.id == ID_ARBRE_MONDE && gagnees.count(ID_ARBRE_MONDE) > 0) return BATAILLE_FINALE;
        return z.id;
    }

    [[nodiscard]] int rang() const {
        int r = 0;
        for (int e = 1; e <= 8; ++e) {
            if (etapeTerminee(e)) r = e;
            else break;
        }
        return r;
    }

    [[nodiscard]] int zonesRestantes(int etape) const {
        if (etape < 1 || etape > 8) return 0;
        int n = 0;
        for (const auto& z : carteElfes) {
            if (z.etape == etape && !terminee(z)) ++n;
        }
        return n;
    }

    bool sauver(const std::string& chemin = "campagne_elfes.sav") const {
        std::ofstream f(chemin);
        if (!f) return false;
        for (int id : gagnees) f << id << "\n";
        return static_cast<bool>(f);
    }

    bool charger(const std::string& chemin = "campagne_elfes.sav") {
        std::ifstream f(chemin);
        if (!f) return false;
        gagnees.clear();
        int id = 0;
        while (f >> id) {
            if (id >= 1 && id <= TOTAL_BATAILLES) gagnees.insert(id);
        }
        return true;
    }
};

int ExecuterCarteElfes();