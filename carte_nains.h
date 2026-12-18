//
// Created by pmboulnois on 25/11/2026.
//
#pragma once
#include <algorithm>
#include <fstream>
#include <set>
#include <string>
#include <vector>
namespace CampagneNainsData {
inline constexpr float LARGEUR_CARTE = 1000.0f;
inline constexpr float HAUTEUR_CARTE = 1560.0f;
inline constexpr int TOTAL_BATAILLES = 25;
struct InfoEtape {
    int numero;
    const char* romain;
    const char* nom;
    const char* nomCourt;
    float y0;
    int profondeur;
    unsigned char c1[3];   // couleur haute du dégradé
    unsigned char c2[3];   // couleur basse du dégradé
    unsigned char rune[3]; // couleur des runes gravées
    const char* objectif;
    const char* grade;
    int depth;
};

inline const InfoEtape ETAPES[9] = {
    { 0, "", "", "", 0.0f, 0, {0,0,0}, {0,0,0}, {0,0,0}, "", "" },
    { 1, "I", "La Porte de Surface", "Porte de Surface", 150.0f, 0,
      {0x5a, 0x60, 0x6b}, {0x40, 0x45, 0x4e}, {0xcf, 0xd6, 0xe6},
      "Repousser les pillards qui assiègent l'entrée extérieure de la montagne.",
      "Contremaître" },
    { 2, "II", "Les Galeries Supérieures", "Galeries Supérieures", 300.0f, 300,
      {0x6e, 0x55, 0x43}, {0x4a, 0x37, 0x2a}, {0xe2, 0xb3, 0x7a},
      "Sécuriser les 3 galeries d'extraction pour relancer la production de pierre.",
      "Maître-Artisan" },
    { 3, "III", "Les Vieilles Forges", "Vieilles Forges", 470.0f, 700,
      {0x70, 0x3c, 0x2d}, {0x45, 0x20, 0x1a}, {0xff, 0x9a, 0x5a},
      "Reconquérir les 4 quartiers des forges envahis pour rallumer les hauts-fourneaux.",
      "Thane" },
    { 4, "IV", "Les Bastions des Clans", "Bastions des Clans", 660.0f, 1100,
      {0x4c, 0x5b, 0x69}, {0x2f, 0x3a, 0x45}, {0xa9, 0xc4, 0xdc},
      "Libérer les 3 bastions des clans alliés isolés par les éboulements et les sièges.",
      "Gardien des Runes" },
    { 5, "V", "Les Gouffres Runiques", "Gouffres Runiques", 830.0f, 1450,
      {0x3c, 0x33, 0x66}, {0x23, 0x1d, 0x40}, {0xa8, 0x97, 0xff},
      "Défendre les 4 ponts des abîmes contre les créatures magiques des profondeurs.",
      "Seigneur de Clan" },
    { 6, "VI", "Les Cités-Forteresses", "Cités-Forteresses", 1030.0f, 1850,
      {0x3a, 0x5c, 0x5d}, {0x23, 0x3a, 0x3c}, {0x8f, 0xd0, 0xcc},
      "Reprendre les 4 grandes cités souterraines tombées aux mains des envahisseurs.",
      "Intendant du Trône" },
    { 7, "VII", "La Salle des Ancêtres", "Salle des Ancêtres", 1230.0f, 2300,
      {0x5c, 0x4e, 0x31}, {0x3a, 0x2f, 0x1c}, {0xf0, 0xcf, 0x7a},
      "Purifier les 4 sanctuaires royaux qui protègent l'accès au cœur du royaume.",
      "Intendant du Trône (Héritier)" },
    { 8, "VIII", "La Grande Forge Éternelle", "Grande Forge Éternelle", 1390.0f, 2650,
      {0x7c, 0x36, 0x12}, {0x3d, 0x14, 0x06}, {0xff, 0xb3, 0x47},
      "Briser le Siège de l'Enclume (bataille 24), puis terrasser le Dragon, le Colosse des Profondeurs (bataille 25).",
      "Haut-Roi sous la Montagne" }
};

inline constexpr const char* GRADE_DEPART = "Apprenti-Mineur";

struct NoeudBataille {
    int id;
    int stage;
    const char* nom;
    float x;
    float y;
};

inline const std::vector<NoeudBataille> NOEUDS = {
    { 1, 1, "Porte de Surface", 500.0f, 240.0f },
    { 2, 2, "Galerie de Fer-Noir", 250.0f, 385.0f },
    { 3, 2, "Galerie du Granit Rouge", 500.0f, 372.0f },
    { 4, 2, "Galerie des Veines d'Argent", 750.0f, 385.0f },
    { 5, 3, "Quartier du Soufflet", 190.0f, 570.0f },
    { 6, 3, "Quartier de la Braise", 390.0f, 556.0f },
    { 7, 3, "Quartier du Grand Marteau", 610.0f, 556.0f },
    { 8, 3, "Quartier de la Cendre", 810.0f, 570.0f },
    { 9, 4, "Bastion Pierre-Fendue", 250.0f, 750.0f },
    { 10, 4, "Bastion Barbe-de-Givre", 500.0f, 736.0f },
    { 11, 4, "Bastion Dent-d'Or", 750.0f, 750.0f },
    { 12, 5, "Pont des Murmures", 190.0f, 940.0f },
    { 13, 5, "Pont de Rune-Brisée", 390.0f, 924.0f },
    { 14, 5, "Pont du Vertige", 610.0f, 940.0f },
    { 15, 5, "Pont d'Argent-Noir", 810.0f, 924.0f },
    { 16, 6, "Cité de Grunhal", 190.0f, 1140.0f },
    { 17, 6, "Cité de Thorbek", 390.0f, 1124.0f },
    { 18, 6, "Cité d'Azgarn", 610.0f, 1140.0f },
    { 19, 6, "Cité de Vorin-Kel", 810.0f, 1124.0f },
    { 20, 7, "Sanctuaire du Premier Marteau", 190.0f, 1320.0f },
    { 21, 7, "Sanctuaire du Serment Gravé", 390.0f, 1306.0f },
    { 22, 7, "Sanctuaire de la Barbe Blanche", 610.0f, 1320.0f },
    { 23, 7, "Sanctuaire de l'Aïeul de Pierre", 810.0f, 1306.0f },
    { 24, 8, "Siège de l'Enclume", 380.0f, 1475.0f },
    { 25, 8, "Le Colosse des Profondeurs", 620.0f, 1505.0f }
};

enum class Statut { Verrouille, Ouvert, Termine };

class CampagneNains {
public:
    std::set<int> gagnees;

    static const NoeudBataille& parId(int id) {
        for (const auto& n : NOEUDS) {
            if (n.id == id) return n;
        }
        return NOEUDS.front();
    }

    static std::vector<NoeudBataille> noeudsEtape(int etape) {
        std::vector<NoeudBataille> res;
        for (const auto& n : NOEUDS) {
            if (n.stage == etape) res.push_back(n);
        }
        return res;
    }

    [[nodiscard]] bool etapeTerminee(int etape) const {
        for (const auto& n : NOEUDS) {
            if (n.stage == etape && gagnees.count(n.id) == 0) return false;
        }
        return true;
    }

    [[nodiscard]] Statut statut(const NoeudBataille& n) const {
        if (gagnees.count(n.id) > 0) return Statut::Termine;
        if (n.id == 25) return gagnees.count(24) > 0 ? Statut::Ouvert : Statut::Verrouille;
        if (n.stage == 1 || etapeTerminee(n.stage - 1)) return Statut::Ouvert;
        return Statut::Verrouille;
    }

    [[nodiscard]] std::string gradeActuel() const {
        std::string g = GRADE_DEPART;
        for (int s = 1; s <= 8; ++s) {
            if (etapeTerminee(s)) g = ETAPES[s].grade;
        }
        return g;
    }

    static std::string gradeAvant(int etape) {
        return etape == 1 ? GRADE_DEPART : ETAPES[etape - 1].grade;
    }

    [[nodiscard]] int bataillesGagneesEtape(int etape) const {
        int c = 0;
        for (const auto& n : NOEUDS) {
            if (n.stage == etape && gagnees.count(n.id) > 0) ++c;
        }
        return c;
    }

    void sauver(const std::string& chemin = "campagne_nains.sav") const {
        std::ofstream f(chemin);
        for (int id : gagnees) f << id << "\n";
    }

    void charger(const std::string& chemin = "campagne_nains.sav") {
        gagnees.clear();
        std::ifstream f(chemin);
        int id;
        while (f >> id) {
            if (id >= 1 && id <= TOTAL_BATAILLES) gagnees.insert(id);
        }
    }
};

}  // namespace CampagneNainsData

// Ouvre l'écran de campagne des Nains.
// Si le joueur clique sur "Livrer la bataille", retourne l'ID de la bataille (1..25) dans batailleChoisie.
// Retourne 0 si le joueur ferme la fenêtre sans lancer de bataille.

