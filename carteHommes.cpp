#include "CarteHommes.h"
#include "raylib.h"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {
constexpr Color COL_RETOUR_FILL  = { 38, 54, 74, 255 };
constexpr Color COL_RETOUR_HOVER = { 54, 76, 104, 255 };
constexpr Color COL_RETOUR_LINE  = { 122, 148, 182, 255 };
constexpr Color COL_RETOUR_TEXT  = { 244, 248, 252, 255 };

std::string resoudreCheminAsset(const char* cheminRelatif) {
    if (!cheminRelatif || cheminRelatif[0] == '\0') return "";
    const std::string prefixes[] = {
        "",
        "../",
        "../../",
        "../../../",
        "C:/Users/pmboulnois/CLionProjects/untitled2/"
    };
    for (const auto& p : prefixes) {
        const std::string candidat = p + cheminRelatif;
        if (FileExists(candidat.c_str())) {
            return candidat;
        }
    }
    return "";
}

Texture2D chargerTextureAsset(const char* cheminRelatif, bool bilineaire = true) {
    const std::string cheminTrouve = resoudreCheminAsset(cheminRelatif);
    if (cheminTrouve.empty()) {
        std::cerr << "[Asset] Image introuvable : " << cheminRelatif
                  << " (cwd: " << GetWorkingDirectory() << ")\n";
        return Texture2D{ 0 };
    }
    const Texture2D tex = LoadTexture(cheminTrouve.c_str());
    if (tex.id != 0 && bilineaire) {
        SetTextureFilter(tex, TEXTURE_FILTER_BILINEAR);
    }
    return tex;
}

Font chargerPoliceAsset(const char* cheminRelatif, int tailleBase = 32, bool* chargeePerso = nullptr) {
    if (chargeePerso) *chargeePerso = false;
    const std::string cheminTrouve = resoudreCheminAsset(cheminRelatif);
    if (!cheminTrouve.empty()) {
        const Font f = LoadFontEx(cheminTrouve.c_str(), tailleBase, nullptr, 0);
        if (f.texture.id != 0) {
            SetTextureFilter(f.texture, TEXTURE_FILTER_BILINEAR);
            if (chargeePerso) *chargeePerso = true;
            return f;
        }
    }
    std::cerr << "[Asset] Police introuvable ou invalide : " << cheminRelatif << "\n";
    return GetFontDefault();
}

struct EntreeBataille {
    int numero;
    int zoneId;
    int etape;
    std::string titre;
    std::string lieu;
};

std::vector<EntreeBataille> construireRegistreBatailles() {
    std::vector<EntreeBataille> liste;
    for (const auto& z : ::carteHommes) {
        if (z.id == ::ID_CAPITALE) {
            liste.emplace_back(EntreeBataille{ 24, z.id, z.etape, "Assaut des remparts exterieurs", z.nom });
            liste.emplace_back(EntreeBataille{ 25, z.id, z.etape, "Prise du palais royal", z.nom });
        } else {
            std::string titre = "Bataille de ";
            titre += z.nom;
            liste.emplace_back(EntreeBataille{ z.id, z.id, z.etape, std::move(titre), z.nom });
        }
    }
    std::sort(liste.begin(), liste.end(), [](const EntreeBataille& a, const EntreeBataille& b) {
        return a.numero < b.numero;
    });
    return liste;
}

class CampagneHommes {
public:
    std::set<int> gagnees;

    [[nodiscard]] static int derniereBataille(const ::ZoneCliquable& z) {
        return z.id == ::ID_CAPITALE ? ::BATAILLE_FINALE : z.id;
    }
    [[nodiscard]] bool terminee(const ::ZoneCliquable& z) const {
        return gagnees.count(derniereBataille(z)) > 0;
    }
    [[nodiscard]] ::Statut statut(const ::ZoneCliquable& z) const {
        if (terminee(z)) return ::Statut::Termine;
        if (z.etape <= 1) return ::Statut::Ouvert;
        for (const auto& autre : ::carteHommes) {
            if (autre.etape == z.etape - 1 && terminee(autre)) return ::Statut::Ouvert;
        }
        return ::Statut::Verrouille;
    }
    [[nodiscard]] int prochaineBataille(const ::ZoneCliquable& z) const {
        if (z.id == ::ID_CAPITALE && gagnees.count(::ID_CAPITALE) > 0) return ::BATAILLE_FINALE;
        return z.id;
    }
    [[nodiscard]] ::Statut statutBataille(int numBataille, const ::ZoneCliquable& zone) const {
        if (gagnees.count(numBataille) > 0) return ::Statut::Termine;
        const ::Statut sz = statut(zone);
        if (sz == ::Statut::Verrouille) return ::Statut::Verrouille;
        if (zone.id == ::ID_CAPITALE && numBataille == ::BATAILLE_FINALE && gagnees.count(::ID_CAPITALE) == 0) {
            return ::Statut::Verrouille;
        }
        return ::Statut::Ouvert;
    }
    [[nodiscard]] int rang() const {
        int r = 0;
        for (const auto& z : ::carteHommes) {
            if (terminee(z)) r = std::max(r, z.etape);
        }
        return r;
    }
    bool sauver(const std::string& chemin = "campagne_hommes.sav") const {
        std::ofstream f(chemin);
        if (!f) return false;
        for (int id : gagnees) f << id << "\n";
        return static_cast<bool>(f);
    }
    bool charger(const std::string& chemin = "campagne_hommes.sav") {
        std::ifstream f(chemin);
        if (!f) return false;
        gagnees.clear();
        int id = 0;
        while (f >> id) {
            if (id >= 1 && id <= ::TOTAL_BATAILLES) gagnees.insert(id);
        }
        return true;
    }
};

Font chargerPoliceLocale(bool& policePerso) {
    const char* chemins[] = {
        "asset/Fonts/MedievalSharp.ttf",
        "assets/font.ttf",
        "C:/Windows/Fonts/georgia.ttf",
        "C:/Windows/Fonts/times.ttf",
        "/System/Library/Fonts/Supplemental/Georgia.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSerif.ttf",
        "/usr/share/fonts/TTF/DejaVuSerif.ttf"
    };
    for (const char* c : chemins) {
        if (!resoudreCheminAsset(c).empty()) {
            return chargerPoliceAsset(c, 32, &policePerso);
        }
    }
    policePerso = false;
    return GetFontDefault();
}

Texture2D chargerTextureCarte(bool& carteChargee) {
    const Texture2D tex = chargerTextureAsset("asset/carte/img.png", true);
    carteChargee = (tex.id != 0);
    return tex;
}

float mesurerTexte(const Font& police, const std::string& s, float taille) {
    return MeasureTextEx(police, s.c_str(), taille, 1.0f).x;
}

Vector2 mesurerBoite(const Font& police, const std::string& s, float taille) {
    return MeasureTextEx(police, s.c_str(), taille, 1.0f);
}

void dessinerTexte(const Font& police, const std::string& s, float taille, Color couleur, float x, float y) {
    DrawTextEx(police, s.c_str(), { x, y }, taille, 1.0f, couleur);
}

std::string envelopper(const Font& police, const std::string& s, float taille, float largeur) {
    std::istringstream in(s);
    std::string mot;
    std::string ligne;
    std::string resultat;
    while (in >> mot) {
        std::string essai;
        if (ligne.empty()) {
            essai = mot;
        } else {
            essai = ligne;
            essai += " ";
            essai += mot;
        }
        if (!ligne.empty() && mesurerTexte(police, essai, taille) > largeur) {
            resultat += ligne;
            resultat += "\n";
            ligne = mot;
        } else {
            ligne = std::move(essai);
        }
    }
    resultat += ligne;
    return resultat;
}

float bloc(const Font& police, const std::string& s, float taille, Color c, float x, float y, float largeur, float espace) {
    const std::string emb = envelopper(police, s, taille, largeur);
    dessinerTexte(police, emb, taille, c, x, y);
    const Vector2 dim = mesurerBoite(police, emb, taille);
    return y + dim.y + espace;
}

void dessinerCoche(Vector2 c, float r) {
    constexpr float s2 = 0.7071f;
    const Vector2 p1 = { c.x - r * 0.35f, c.y + r * 0.05f };
    const Vector2 p2 = { p1.x + r * 0.35f * s2, p1.y + r * 0.35f * s2 };
    const Vector2 p3 = { p2.x + r * 0.75f * s2, p2.y - r * 0.75f * s2 };
    DrawLineEx(p1, p2, 3.0f, WHITE);
    DrawLineEx(p2, p3, 3.0f, WHITE);
}

void dessinerCadenas(Vector2 c) {
    constexpr Color brunFonce = { 78, 58, 40, 255 };
    DrawRing({ c.x, c.y - 4.0f }, 2.5f, 4.5f, 180.0f, 360.0f, 20, brunFonce);
    DrawRectangleRec({ c.x - 6.0f, c.y - 1.0f, 12.0f, 9.0f }, brunFonce);
}

void dessinerCarteSecours(Rectangle zone, const Font& police) {
    constexpr Color merClair = { 186, 208, 214, 255 };
    constexpr Color parchemin = { 238, 226, 198, 255 };
    constexpr Color grille = { 175, 155, 122, 95 };
    constexpr Color bordure = { 112, 82, 50, 255 };
    DrawRectangleRec(zone, merClair);
    const Rectangle terre = { zone.x + 16.0f, zone.y + 16.0f, zone.width - 32.0f, zone.height - 32.0f };
    DrawRectangleRounded(terre, 0.04f, 8, parchemin);
    DrawRectangleRoundedLinesEx(terre, 0.04f, 8, 2.0f, bordure);
    for (int i = 1; i < 8; ++i) {
        const float gx = zone.x + (zone.width / 8.0f) * static_cast<float>(i);
        DrawLineEx({ gx, zone.y + 16.0f }, { gx, zone.y + zone.height - 16.0f }, 1.0f, grille);
    }
    for (int j = 1; j < 5; ++j) {
        const float gy = zone.y + (zone.height / 5.0f) * static_cast<float>(j);
        DrawLineEx({ zone.x + 16.0f, gy }, { zone.x + zone.width - 16.0f, gy }, 1.0f, grille);
    }
    dessinerTexte(police, "ROYAUME DE VALMORIN", 20.0f, { 125, 96, 64, 160 }, zone.x + 28.0f, zone.y + 24.0f);
    dessinerTexte(police, "Image absente : placez votre fichier dans asset/carte/img.png",
                  13.0f, { 112, 92, 72, 255 }, zone.x + 28.0f, zone.y + 52.0f);
}

std::string libelleStatut(::Statut s) {
    switch (s) {
        case ::Statut::Termine: return "Conquis";
        case ::Statut::Ouvert: return "Disponible";
        default: return "Verrouille";
    }
}

bool pointDansRect(Vector2 p, Rectangle r) {
    return CheckCollisionPointRec(p, r);
}

}  // namespace

int ExecuterCarteHommes() {
    const auto largeurEcran = static_cast<float>(GetScreenWidth());
    const auto hauteurEcran = static_cast<float>(GetScreenHeight());
    const float largeurCarte = largeurEcran * (940.0f / 1280.0f);
    constexpr float hauteurBarre = 58.0f;
    const float xPanneau = largeurCarte;
    const float largeurPanneau = largeurEcran - largeurCarte;

    bool policePerso = false;
    const Font police = chargerPoliceLocale(policePerso);

    bool carteChargee = false;
    const Texture2D texCarte = chargerTextureCarte(carteChargee);

    const float espaceDispoHauteur = std::max(100.0f, hauteurEcran - hauteurBarre);
    const float ratioImage = carteChargee && texCarte.height > 0
        ? static_cast<float>(texCarte.width) / static_cast<float>(texCarte.height)
        : (16.0f / 9.0f);

    float largeurAffichee = largeurCarte;
    float hauteurAffichee = largeurAffichee / ratioImage;
    if (hauteurAffichee > espaceDispoHauteur) {
        hauteurAffichee = espaceDispoHauteur;
        largeurAffichee = hauteurAffichee * ratioImage;
    }
    const float offsetCarteX = (largeurCarte - largeurAffichee) * 0.5f;
    const float offsetCarteY = hauteurBarre + (espaceDispoHauteur - hauteurAffichee) * 0.5f;

    auto versEcran = [&](const ::ZoneCliquable& z) -> Vector2 {
        return {
            offsetCarteX + (z.x / 1000.0f) * largeurAffichee,
            offsetCarteY + (z.y / 1000.0f) * hauteurAffichee
        };
    };
    auto rayonEcran = [&](const ::ZoneCliquable& z) -> float {
        return std::max(11.0f, (z.rayon / 1000.0f) * largeurAffichee + 3.0f);
    };

    CampagneHommes camp;
    camp.charger();
    const std::vector<EntreeBataille> registreBatailles = construireRegistreBatailles();

    int selection = 1;
    int etapeSurlignee = 0;
    bool vueCarteBatailles = false;
    int batailleLancee = 0;

    Rectangle boutonAction = { 0, 0, 0, 0 };
    Rectangle boutonRetour = { 0, 0, 0, 0 };
    Rectangle boutonRejouer = { 0, 0, 0, 0 };
    Rectangle boutonReset = { 0, 0, 0, 0 };
    const Rectangle boutonVueBatailles = { largeurCarte - 196.0f, hauteurBarre + 14.0f, 182.0f, 34.0f };
    std::vector<std::pair<Rectangle, int>> cartesBataillesCliquables;

    bool actionActive = false;
    bool rejouerVisible = false;

    auto zoneParId = [&](int id) -> const ::ZoneCliquable& {
        for (const auto& z : ::carteHommes) {
            if (z.id == id) return z;
        }
        return ::carteHommes.front();
    };

    while (!WindowShouldClose() && batailleLancee == 0) {
        const Vector2 souris = GetMousePosition();

        if (IsKeyPressed(KEY_TAB)) {
            vueCarteBatailles = !vueCarteBatailles;
        }

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            const ::ZoneCliquable& sel = zoneParId(selection);

            if (pointDansRect(souris, boutonReset)) {
                camp.gagnees.clear();
                camp.sauver();
                selection = 1;
                etapeSurlignee = 0;
            } else if (pointDansRect(souris, boutonVueBatailles)) {
                vueCarteBatailles = !vueCarteBatailles;
            } else if (vueCarteBatailles) {
                for (const auto& item : cartesBataillesCliquables) {
                    if (pointDansRect(souris, item.first)) {
                        selection = item.second;
                        etapeSurlignee = zoneParId(selection).etape;
                        vueCarteBatailles = false;
                        break;
                    }
                }
            } else if (actionActive && pointDansRect(souris, boutonAction)) {
                batailleLancee = camp.prochaineBataille(sel);
            } else if (pointDansRect(souris, boutonRetour)) {
                batailleLancee = -1;
                break;
            } else if (rejouerVisible && pointDansRect(souris, boutonRejouer)) {
                camp.gagnees.erase(sel.id);
                if (sel.id == ::ID_CAPITALE) camp.gagnees.erase(::BATAILLE_FINALE);
                camp.sauver();
            } else if (souris.y < hauteurBarre && souris.x < largeurCarte) {
                const int t = static_cast<int>(souris.x / (largeurCarte / 8.0f)) + 1;
                etapeSurlignee = (etapeSurlignee == t) ? 0 : t;
            } else {
                for (const auto& z : ::carteHommes) {
                    const Vector2 p = versEcran(z);
                    const float dx = souris.x - p.x;
                    const float dy = souris.y - p.y;
                    if (std::sqrt(dx * dx + dy * dy) <= rayonEcran(z) + 4.0f) {
                        selection = z.id;
                        break;
                    }
                }
            }
        }

        const auto t = static_cast<float>(GetTime());

        constexpr Color fondBarre = { 222, 206, 174, 255 };
        constexpr Color panneau = { 244, 236, 218, 255 };
        constexpr Color carteFond = { 235, 223, 196, 255 };
        constexpr Color encre = { 44, 31, 20, 255 };
        constexpr Color discret = { 112, 92, 72, 255 };
        constexpr Color or_ = { 196, 138, 28, 255 };
        constexpr Color orClair = { 248, 224, 156, 255 };
        constexpr Color vert = { 46, 128, 68, 255 };
        constexpr Color cramoisi = { 164, 36, 46, 255 };
        constexpr Color bordure = { 168, 144, 110, 255 };

        BeginDrawing();
        ClearBackground(fondBarre);

        const Rectangle dstCarte = { offsetCarteX, offsetCarteY, largeurAffichee, hauteurAffichee };
        if (carteChargee) {
            const Rectangle srcCarte = {
                0.0f, 0.0f, static_cast<float>(texCarte.width), static_cast<float>(texCarte.height)
            };
            DrawTexturePro(texCarte, srcCarte, dstCarte, { 0.0f, 0.0f }, 0.0f, WHITE);
        } else {
            dessinerCarteSecours(dstCarte, police);
        }

        const float largeurCase = largeurCarte / 8.0f;
        for (int e = 1; e <= 8; ++e) {
            int total = 0;
            int faites = 0;
            for (const auto& z : ::carteHommes) {
                if (z.etape == e) {
                    ++total;
                    if (camp.terminee(z)) ++faites;
                }
            }
            const auto eFloat = static_cast<float>(e - 1);
            const Rectangle r = { eFloat * largeurCase + 3.0f, 4.0f, largeurCase - 6.0f, hauteurBarre - 8.0f };
            DrawRectangleRec(r, (etapeSurlignee == e) ? orClair : panneau);
            const Color coulBord = (etapeSurlignee == e) ? cramoisi : (faites == total ? vert : bordure);
            DrawRectangleLinesEx(r, (etapeSurlignee == e) ? 2.0f : 1.2f, coulBord);

            std::string enteteEtape = std::to_string(e);
            enteteEtape += ". ";
            enteteEtape += ::etapes[e].age;
            dessinerTexte(police, enteteEtape, 13.0f, encre, eFloat * largeurCase + 10.0f, 8.0f);

            std::string scoreEtape = std::to_string(faites);
            scoreEtape += " / ";
            scoreEtape += std::to_string(total);
            dessinerTexte(police, scoreEtape, 15.0f,
                          faites == total ? vert : discret, eFloat * largeurCase + 10.0f, 28.0f);
        }

        const ::ZoneCliquable* survolee = nullptr;
        if (!vueCarteBatailles) {
            for (const auto& z : ::carteHommes) {
                const Vector2 p = versEcran(z);
                const float r = rayonEcran(z);
                const ::Statut s = camp.statut(z);

                if (s == ::Statut::Ouvert) {
                    const float k = std::fmod(t, 1.8f) / 1.8f;
                    const auto alpha = static_cast<unsigned char>(210.0f * (1.0f - k));
                    DrawCircleLinesV(p, r + 3.0f + k * 12.0f, { 196, 120, 20, alpha });
                    DrawCircleLinesV(p, r, or_);
                } else if (s == ::Statut::Termine) {
                    DrawCircleV(p, r, { 46, 128, 68, 215 });
                    DrawCircleLinesV(p, r, WHITE);
                    dessinerCoche(p, r);
                } else {
                    DrawCircleLinesV(p, r, { 112, 92, 72, 130 });
                }

                if (etapeSurlignee == z.etape) {
                    DrawCircleLinesV(p, r + 5.0f, or_);
                }
                if (z.id == selection) {
                    DrawCircleLinesV(p, r + 7.0f, cramoisi);
                    DrawCircleLinesV(p, r + 8.5f, cramoisi);
                }

                const float dx = souris.x - p.x;
                const float dy = souris.y - p.y;
                if (std::sqrt(dx * dx + dy * dy) <= r + 4.0f) survolee = &z;
            }
        }

        if (survolee && !vueCarteBatailles) {
            const Vector2 p = versEcran(*survolee);
            const Vector2 b = mesurerBoite(police, survolee->nom, 14.0f);
            const float w = b.x + 18.0f;
            const float h = b.y + 12.0f;
            const float ex = std::min(std::max(p.x - w / 2.0f, 6.0f), largeurCarte - w - 6.0f);
            const float ey = std::max(hauteurBarre + 6.0f, p.y - rayonEcran(*survolee) - h - 8.0f);
            DrawRectangleRec({ ex, ey, w, h }, { 48, 34, 22, 240 });
            DrawRectangleLinesEx({ ex, ey, w, h }, 1.2f, orClair);
            dessinerTexte(police, survolee->nom, 14.0f, { 252, 245, 230, 255 }, ex + 9.0f, ey + 6.0f);
        }

        if (camp.gagnees.count(::BATAILLE_FINALE) && !vueCarteBatailles) {
            DrawRectangleRec({ 0.0f, hauteurBarre, largeurCarte, 44.0f }, { 248, 236, 200, 240 });
            DrawLineEx({ 0.0f, hauteurBarre + 44.0f }, { largeurCarte, hauteurBarre + 44.0f }, 2.0f, or_);
            const std::string msgVictoire = "Valmorin est a vous. Le royaume est reuni.";
            const float tw = mesurerTexte(police, msgVictoire, 20.0f);
            dessinerTexte(police, msgVictoire, 20.0f, cramoisi, (largeurCarte - tw) / 2.0f, hauteurBarre + 12.0f);
        }

        DrawRectangleRec(boutonVueBatailles, vueCarteBatailles ? cramoisi : panneau);
        DrawRectangleLinesEx(boutonVueBatailles, 1.5f, vueCarteBatailles ? cramoisi : bordure);
        const std::string lblVue = vueCarteBatailles ? "Retour carte royale" : "Carte des batailles";
        const float lwVue = mesurerTexte(police, lblVue, 13.0f);
        dessinerTexte(police, lblVue, 13.0f, vueCarteBatailles ? WHITE : encre,
                      boutonVueBatailles.x + (boutonVueBatailles.width - lwVue) / 2.0f,
                      boutonVueBatailles.y + 10.0f);

        cartesBataillesCliquables.clear();
        if (vueCarteBatailles) {
            DrawRectangleRec({ 0.0f, hauteurBarre, largeurCarte, hauteurEcran - hauteurBarre },
                             { 236, 224, 198, 250 });

            dessinerTexte(police, "CARTE DES 25 BATAILLES - VALMORIN", 20.0f, cramoisi, 24.0f, hauteurBarre + 16.0f);
            dessinerTexte(police, "Cliquez sur une bataille pour cibler la zone correspondante (Tab pour basculer)",
                          13.0f, discret, 24.0f, hauteurBarre + 42.0f);

            constexpr float grilleX = 24.0f;
            const float grilleY = hauteurBarre + 72.0f;
            const float grilleL = largeurCarte - 48.0f;
            constexpr int cols = 5;
            constexpr float gapX = 12.0f;
            constexpr float gapY = 10.0f;
            const float carteW = (grilleL - gapX * static_cast<float>(cols - 1)) / static_cast<float>(cols);
            constexpr float carteH = 94.0f;

            for (size_t i = 0; i < registreBatailles.size(); ++i) {
                const EntreeBataille& eb = registreBatailles[i];
                const ::ZoneCliquable& zAssociee = zoneParId(eb.zoneId);
                const ::Statut sb = camp.statutBataille(eb.numero, zAssociee);

                const int col = static_cast<int>(i) % cols;
                const int lig = static_cast<int>(i) / cols;
                const float cx = grilleX + static_cast<float>(col) * (carteW + gapX);
                const float cy = grilleY + static_cast<float>(lig) * (carteH + gapY);

                const Rectangle rectCarte = { cx, cy, carteW, carteH };
                cartesBataillesCliquables.emplace_back(rectCarte, eb.zoneId);

                Color bordureCarte = sb == ::Statut::Termine ? vert : (sb == ::Statut::Ouvert ? or_ : bordure);
                if (eb.zoneId == selection) bordureCarte = cramoisi;

                DrawRectangleRec(rectCarte, sb == ::Statut::Verrouille ? carteFond : panneau);
                DrawRectangleLinesEx(rectCarte, eb.zoneId == selection ? 2.5f : 1.3f, bordureCarte);

                const Color cBadge = sb == ::Statut::Termine ? vert : (sb == ::Statut::Ouvert ? or_ : discret);
                std::string badgeTxt = "BATAILLE #";
                badgeTxt += std::to_string(eb.numero);
                badgeTxt += " - Et. ";
                badgeTxt += std::to_string(eb.etape);
                dessinerTexte(police, badgeTxt, 12.0f, cBadge, cx + 10.0f, cy + 8.0f);

                const std::string nomCourt = envelopper(police, eb.lieu, 14.0f, carteW - 20.0f);
                dessinerTexte(police, nomCourt, 14.0f, sb == ::Statut::Verrouille ? discret : encre, cx + 10.0f, cy + 28.0f);

                const std::string etatTxt = sb == ::Statut::Termine ? "Gagnee"
                    : (sb == ::Statut::Ouvert ? "A livrer" : "Verrouillee");
                dessinerTexte(police, etatTxt, 12.0f, cBadge, cx + 10.0f, cy + carteH - 22.0f);
            }
        }

        DrawRectangleRec({ xPanneau, 0.0f, largeurPanneau, hauteurEcran }, panneau);
        DrawLineEx({ xPanneau, 0.0f }, { xPanneau, hauteurEcran }, 2.0f, bordure);

        const float px = xPanneau + 22.0f;
        const float pl = largeurPanneau - 44.0f;
        float y = 18.0f;
        const int rang = camp.rang();

        std::string compteurTxt = "BATAILLES  ";
        compteurTxt += std::to_string(camp.gagnees.size());
        compteurTxt += " / ";
        compteurTxt += std::to_string(::TOTAL_BATAILLES);
        dessinerTexte(police, compteurTxt, 13.0f, discret, px, y);
        y += 22.0f;

        std::string rangTxt = "Rang : ";
        rangTxt += (rang ? ::etapes[rang].titre : "Sans titre");
        dessinerTexte(police, rangTxt, 18.0f, encre, px, y);
        y += 34.0f;

        DrawLineEx({ px, y }, { px + pl, y }, 1.0f, bordure);
        y += 14.0f;

        const ::ZoneCliquable& z = zoneParId(selection);
        const ::Statut s = camp.statut(z);
        const ::InfoEtape& info = ::etapes[z.etape];
        const Color cs = s == ::Statut::Termine ? vert : (s == ::Statut::Ouvert ? or_ : discret);

        std::string ligneEtape = "ETAPE ";
        ligneEtape += std::to_string(z.etape);
        ligneEtape += " - ";
        ligneEtape += info.age;
        ligneEtape += " - ";
        ligneEtape += libelleStatut(s);
        dessinerTexte(police, ligneEtape, 13.0f, cs, px, y);
        y += 24.0f;
        y = bloc(police, z.nom, 24.0f, cramoisi, px, y, pl, 14.0f);

        std::string bataille;
        if (z.id == ::ID_CAPITALE) {
            bataille = "Batailles 24 et 25";
            if (camp.gagnees.count(24) > 0 && s != ::Statut::Termine) {
                bataille += " (la 24 est gagnee)";
            }
        } else {
            bataille = "Bataille n ";
            bataille += std::to_string(z.id);
        }
        dessinerTexte(police, "BATAILLE", 12.0f, discret, px, y);
        y += 18.0f;
        y = bloc(police, bataille, 17.0f, encre, px, y, pl, 12.0f);

        dessinerTexte(police, "OBJECTIF", 12.0f, discret, px, y);
        y += 18.0f;
        y = bloc(police, info.objectif, 17.0f, encre, px, y, pl, 12.0f);

        dessinerTexte(police, "RECOMPENSE", 12.0f, discret, px, y);
        y += 18.0f;
        std::string recompense = "Titre de ";
        recompense += info.titre;
        if (z.etape < 8) {
            recompense += ", et acces a l'etape ";
            recompense += std::to_string(z.etape + 1);
            recompense += " (";
            recompense += ::etapes[z.etape + 1].age;
            recompense += ").";
        } else {
            recompense += ". La campagne est terminee.";
        }
        y = bloc(police, recompense, 17.0f, encre, px, y, pl, 12.0f);

        if (s == ::Statut::Verrouille) {
            dessinerTexte(police, "POUR DEBLOQUER", 12.0f, discret, px, y);
            y += 18.0f;
            std::string deblocTxt = "Conquerir un point de l'etape ";
            deblocTxt += std::to_string(z.etape - 1);
            deblocTxt += " (";
            deblocTxt += ::etapes[z.etape - 1].age;
            deblocTxt += ").";
            y = bloc(police, deblocTxt, 17.0f, encre, px, y, pl, 12.0f);
        }

        actionActive = (s == ::Statut::Ouvert);
        std::string libelleAction;
        if (s == ::Statut::Termine) {
            libelleAction = "Point conquis";
        } else if (s == ::Statut::Verrouille) {
            libelleAction = "Verrouille";
        } else if (z.id == ::ID_CAPITALE) {
            libelleAction = "Livrer la bataille ";
            libelleAction += std::to_string(camp.prochaineBataille(z));
        } else {
            libelleAction = "Conquerir ce point";
        }
        boutonAction = { px, y, pl, 44.0f };
        DrawRectangleRec(boutonAction, actionActive ? cramoisi : Color{ 216, 202, 176, 255 });
        DrawRectangleLinesEx(boutonAction, 1.5f, actionActive ? cramoisi : bordure);
        const float lwAct = mesurerTexte(police, libelleAction, 15.0f);
        dessinerTexte(police, libelleAction, 15.0f, actionActive ? WHITE : discret,
                      px + (pl - lwAct) / 2.0f, y + 14.0f);
        y += 54.0f;
        // Bouton Retour : même style que le bouton principal, couleur ardoise/acier
        boutonRetour = { px, y, pl, 44.0f };
        const bool hoverRetour = pointDansRect(souris, boutonRetour);
        DrawRectangleRec(boutonRetour, hoverRetour ? COL_RETOUR_HOVER : COL_RETOUR_FILL);
        DrawRectangleLinesEx(boutonRetour, 1.5f, hoverRetour ? or_ : COL_RETOUR_LINE);
        const std::string lblRetour = "RETOUR";
        const float lwRetour = mesurerTexte(police, lblRetour, 15.0f);
        dessinerTexte(police, lblRetour, 15.0f, COL_RETOUR_TEXT,
                      px + (pl - lwRetour) / 2.0f, y + 14.0f);
        y += 54.0f;
        rejouerVisible = (s == ::Statut::Termine);
        if (rejouerVisible) {
            boutonRejouer = { px, y, pl, 36.0f };
            DrawRectangleRec(boutonRejouer, carteFond);
            DrawRectangleLinesEx(boutonRejouer, 1.2f, bordure);
            const std::string lblRej = "Rejouer ce point";
            const float lwRej = mesurerTexte(police, lblRej, 14.0f);
            dessinerTexte(police, lblRej, 14.0f, encre, px + (pl - lwRej) / 2.0f, y + 11.0f);
            y += 46.0f;
        }
        boutonReset = { px, hauteurEcran - 52.0f, pl, 34.0f };
        DrawRectangleRec(boutonReset, carteFond);
        DrawRectangleLinesEx(boutonReset, 1.2f, bordure);
        const std::string lblReset = "Nouvelle campagne";
        const float lwReset = mesurerTexte(police, lblReset, 14.0f);
        dessinerTexte(police, lblReset, 14.0f, discret, px + (pl - lwReset) / 2.0f, hauteurEcran - 42.0f);
        EndDrawing();
    }
    if (carteChargee && texCarte.id != 0) {
        UnloadTexture(texCarte);
    }
    if (policePerso && police.texture.id != GetFontDefault().texture.id) {
        UnloadFont(police);
    }
    return batailleLancee;
}