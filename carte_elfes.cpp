//
// Created by pmboulnois on 25/11/2026.
//
// La Foret-Monde des Elfes : carte de campagne 2D vue de dessus (Raylib).
#include "Carte_Elfes.h"
#include "raylib.h"
#include "rlgl.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

namespace {
using V2 = Vector2;

constexpr float LARGEUR = 1920.0f;
constexpr float HAUTEUR_CARTE = 1080.0f;
constexpr float HAUTEUR_BARRE = 120.0f;
constexpr float HAUTEUR = HAUTEUR_CARTE + HAUTEUR_BARRE;
constexpr float PI_F = 3.14159265f;

// ------------------------------------------------------------------ palette
constexpr Color PARCHEMIN        = { 233, 226, 190, 255 };
constexpr Color OR_COUL          = { 214, 170, 52, 255 };
constexpr Color OR_CLAIR         = { 255, 232, 150, 255 };
constexpr Color OR_SOMBRE        = { 150, 112, 30, 255 };
constexpr Color EMERAUDE         = { 24, 78, 60, 255 };
constexpr Color EMERAUDE_SOMBRE  = { 16, 52, 42, 255 };
constexpr Color ENCRE            = { 28, 66, 50, 255 };
constexpr Color CRAMOISI         = { 150, 36, 52, 255 };
constexpr Color VERT_OK          = { 70, 170, 100, 255 };

// Couleurs dédiées au bouton Retour (ardoise / acier, distinctes du reste)
constexpr Color COL_RETOUR_FILL  = { 38, 54, 74, 255 };
constexpr Color COL_RETOUR_HOVER = { 54, 76, 104, 255 };
constexpr Color COL_RETOUR_LINE  = { 122, 148, 182, 255 };
constexpr Color COL_RETOUR_TEXT  = { 244, 248, 252, 255 };

// ------------------------------------------------------------------ outils geometriques
V2 addV2(V2 a, V2 b) { return { a.x + b.x, a.y + b.y }; }
V2 subV2(V2 a, V2 b) { return { a.x - b.x, a.y - b.y }; }
V2 mulV2(V2 a, float s) { return { a.x * s, a.y * s }; }
float dist(V2 a, V2 b) { return std::hypot(a.x - b.x, a.y - b.y); }

V2 bez(V2 a, V2 b, V2 c, V2 d, float t) {
    const float u = 1.0f - t;
    const float u2 = u * u;
    const float t2 = t * t;
    return {
        a.x * (u2 * u) + b.x * (3.0f * u2 * t) + c.x * (3.0f * u * t2) + d.x * (t2 * t),
        a.y * (u2 * u) + b.y * (3.0f * u2 * t) + c.y * (3.0f * u * t2) + d.y * (t2 * t)
    };
}

std::vector<V2> echantillonner(V2 a, V2 b, V2 c, V2 d, float pas = 8.0f) {
    const int n = std::max(10, static_cast<int>(dist(a, d) * 1.15f / pas));
    std::vector<V2> pts;
    pts.reserve(static_cast<size_t>(n) + 1);
    for (int i = 0; i <= n; ++i) {
        pts.push_back(bez(a, b, c, d, static_cast<float>(i) / static_cast<float>(n)));
    }
    return pts;
}

unsigned char clampU8(float v) {
    return static_cast<unsigned char>(std::max(0.0f, std::min(255.0f, v)));
}

Color melange(Color a, Color b, float t) {
    t = std::max(0.0f, std::min(1.0f, t));
    return {
        clampU8(static_cast<float>(a.r) + static_cast<float>(b.r - a.r) * t),
        clampU8(static_cast<float>(a.g) + static_cast<float>(b.g - a.g) * t),
        clampU8(static_cast<float>(a.b) + static_cast<float>(b.b - a.b) * t),
        clampU8(static_cast<float>(a.a) + static_cast<float>(b.a - a.a) * t)
    };
}

Color avecAlpha(Color c, int a) {
    c.a = clampU8(static_cast<float>(a));
    return c;
}

// ------------------------------------------------------------------ primitives de dessin
void disque(V2 c, float r, Color fill, Color contour = BLANK, float epaisseur = 0.0f) {
    DrawCircleV(c, r, fill);
    if (contour.a > 0 && epaisseur > 0.0f) {
        DrawRing(c, std::max(0.0f, r - epaisseur * 0.5f), r + epaisseur * 0.5f, 0.0f, 360.0f, 36, contour);
    }
}

void anneau(V2 c, float r, float epaisseur, Color col) {
    DrawRing(c, std::max(0.0f, r - epaisseur * 0.5f), r + epaisseur * 0.5f, 0.0f, 360.0f, 48, col);
}

void rectangle(float x, float y, float w, float h, Color fill, Color contour = BLANK, float epaisseur = 0.0f) {
    const Rectangle r = { x, y, w, h };
    DrawRectangleRec(r, fill);
    if (contour.a > 0 && epaisseur > 0.0f) {
        DrawRectangleLinesEx(r, epaisseur, contour);
    }
}

void polygone(const std::vector<V2>& pts, Color fill) {
    if (pts.size() < 3) return;
    for (size_t i = 1; i + 1 < pts.size(); ++i) {
        DrawTriangle(pts[0], pts[i + 1], pts[i], fill);
    }
}

void ligneEpaisse(const std::vector<V2>& pts, float w, Color col) {
    if (pts.size() < 2) return;
    for (size_t i = 0; i + 1 < pts.size(); ++i) {
        DrawLineEx(pts[i], pts[i + 1], w, col);
    }
    DrawCircleV(pts.front(), w * 0.5f, col);
    DrawCircleV(pts.back(), w * 0.5f, col);
}

void segment(V2 a, V2 b, float w, Color col) {
    DrawLineEx(a, b, w, col);
}

void degrade(V2 c, float rx, float ry, Color centre, Color bord, bool additif = false) {
    constexpr int N = 48;
    if (additif) rlSetBlendMode(RL_BLEND_ADDITIVE);
    rlBegin(RL_TRIANGLES);
    for (int i = 0; i < N; ++i) {
        const float a1 = 2.0f * PI_F * static_cast<float>(i) / static_cast<float>(N);
        const float a2 = 2.0f * PI_F * static_cast<float>(i + 1) / static_cast<float>(N);
        const V2 p1 = { c.x + std::cos(a1) * rx, c.y + std::sin(a1) * ry };
        const V2 p2 = { c.x + std::cos(a2) * rx, c.y + std::sin(a2) * ry };
        rlColor4ub(centre.r, centre.g, centre.b, centre.a);
        rlVertex2f(c.x, c.y);
        rlColor4ub(bord.r, bord.g, bord.b, bord.a);
        rlVertex2f(p1.x, p1.y);
        rlColor4ub(bord.r, bord.g, bord.b, bord.a);
        rlVertex2f(p2.x, p2.y);
    }
    rlEnd();
    if (additif) rlSetBlendMode(RL_BLEND_ALPHA);
}

// ------------------------------------------------------------------ resolution assets & texte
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
        if (FileExists(candidat.c_str())) return candidat;
    }
    return "";
}

Font chargerPoliceLocale(bool& policePerso) {
    policePerso = false;
    const char* chemins[] = {
        "asset/Fonts/MedievalSharp.ttf",
        "assets/font.ttf",
        "C:/Windows/Fonts/georgiab.ttf",
        "C:/Windows/Fonts/georgia.ttf",
        "C:/Windows/Fonts/times.ttf",
        "/System/Library/Fonts/Supplemental/Georgia.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSerif-Bold.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSerif.ttf",
        "/usr/share/fonts/TTF/DejaVuSerif.ttf"
    };
    for (const char* c : chemins) {
        const std::string trouve = resoudreCheminAsset(c);
        if (!trouve.empty()) {
            const Font f = LoadFontEx(trouve.c_str(), 40, nullptr, 0);
            if (f.texture.id != 0) {
                SetTextureFilter(f.texture, TEXTURE_FILTER_BILINEAR);
                policePerso = true;
                return f;
            }
        }
    }
    return GetFontDefault();
}

Vector2 mesurerTexte(const Font& police, const std::string& s, float taille) {
    return MeasureTextEx(police, s.c_str(), taille, 1.0f);
}

void texte(const Font& police, const std::string& s, float taille, Color col, float x, float y, float maxW = 0.0f) {
    const Vector2 dim = mesurerTexte(police, s, taille);
    const float k = (maxW > 0.0f && dim.x > maxW && dim.x > 0.0f) ? (maxW / dim.x) : 1.0f;
    DrawTextEx(police, s.c_str(), { x, y }, taille * k, 1.0f, col);
}

void texteCentre(const Font& police, const std::string& s, float taille, Color col, float cx, float cy, float maxW = 0.0f) {
    const Vector2 dim = mesurerTexte(police, s, taille);
    const float k = (maxW > 0.0f && dim.x > maxW && dim.x > 0.0f) ? (maxW / dim.x) : 1.0f;
    const float t = taille * k;
    const Vector2 dScaled = mesurerTexte(police, s, t);
    DrawTextEx(police, s.c_str(), { cx - dScaled.x * 0.5f, cy - dScaled.y * 0.5f }, t, 1.0f, col);
}

std::string envelopper(const Font& police, const std::string& s, float taille, float largeur) {
    std::istringstream in(s);
    std::string mot, ligne, res;
    while (in >> mot) {
        const std::string essai = ligne.empty() ? mot : (ligne + " " + mot);
        if (!ligne.empty() && mesurerTexte(police, essai, taille).x > largeur) {
            res += ligne + "\n";
            ligne = mot;
        } else {
            ligne = essai;
        }
    }
    res += ligne;
    return res;
}

// ------------------------------------------------------------------ icones des lieux
void iconeAvantPoste(V2 c) {
    polygone({ { c.x - 19.0f, c.y + 14.0f }, { c.x + 19.0f, c.y + 14.0f }, { c.x, c.y - 12.0f } }, { 150, 110, 60, 255 });
    polygone({ { c.x - 6.0f, c.y + 14.0f }, { c.x + 6.0f, c.y + 14.0f }, { c.x, c.y + 1.0f } }, { 60, 40, 25, 255 });
    segment({ c.x, c.y - 12.0f }, { c.x, c.y - 28.0f }, 2.5f, { 90, 62, 35, 255 });
    polygone({ { c.x, c.y - 28.0f }, { c.x + 14.0f, c.y - 23.0f }, { c.x, c.y - 18.0f } }, CRAMOISI);
}

void iconePosteGarde(V2 c) {
    rectangle(c.x - 10.0f, c.y + 8.0f, 3.0f, 18.0f, { 100, 70, 40, 255 });
    rectangle(c.x + 7.0f, c.y + 8.0f, 3.0f, 18.0f, { 100, 70, 40, 255 });
    rectangle(c.x - 11.0f, c.y - 8.0f, 22.0f, 17.0f, { 170, 125, 70, 255 }, { 90, 60, 30, 255 }, 1.5f);
    rectangle(c.x - 3.0f, c.y - 3.0f, 6.0f, 7.0f, { 40, 30, 20, 255 });
    polygone({ { c.x - 16.0f, c.y - 8.0f }, { c.x + 16.0f, c.y - 8.0f }, { c.x, c.y - 26.0f } }, { 50, 130, 80, 255 });
}

void iconeClairiere(V2 c) {
    degrade({ c.x, c.y + 14.0f }, 22.0f, 9.0f, { 150, 235, 235, 255 }, { 60, 150, 170, 255 });
    for (int k = -1; k <= 1; k += 2) {
        const V2 p = { c.x + static_cast<float>(k) * 15.0f, c.y - 4.0f };
        rectangle(p.x - 2.5f, p.y + 4.0f, 5.0f, 14.0f, { 100, 70, 40, 255 });
        disque({ p.x, p.y - 2.0f }, 12.0f, { 60, 150, 90, 255 });
        disque({ p.x - 3.0f, p.y - 6.0f }, 6.0f, { 130, 205, 120, 255 });
    }
    disque({ c.x - 4.0f, c.y + 2.0f }, 2.5f, { 255, 220, 90, 255 });
    disque({ c.x + 5.0f, c.y + 5.0f }, 2.5f, { 255, 150, 190, 255 });
}

void iconeCitadelleSuspendue(V2 c) {
    rectangle(c.x - 5.0f, c.y - 2.0f, 10.0f, 30.0f, { 100, 70, 40, 255 });
    disque({ c.x, c.y - 14.0f }, 17.0f, { 55, 145, 85, 255 });
    disque({ c.x - 4.0f, c.y - 19.0f }, 8.0f, { 130, 205, 120, 255 });
    rectangle(c.x - 22.0f, c.y + 2.0f, 44.0f, 6.0f, OR_COUL, OR_SOMBRE, 1.0f);
    rectangle(c.x - 7.0f, c.y - 22.0f, 14.0f, 16.0f, { 245, 235, 200, 255 }, OR_SOMBRE, 1.0f);
    polygone({ { c.x - 10.0f, c.y - 22.0f }, { c.x + 10.0f, c.y - 22.0f }, { c.x, c.y - 33.0f } }, OR_COUL);
}

void iconeMenhirs(V2 c) {
    degrade(c, 30.0f, 30.0f, { 70, 170, 255, 130 }, { 70, 220, 160, 0 }, true);
    for (int idx = 0; idx < 6; ++idx) {
        const float a = 2.0f * PI_F * static_cast<float>(idx) / 6.0f - PI_F * 0.5f;
        const V2 p = { c.x + std::cos(a) * 20.0f, c.y + std::sin(a) * 15.0f };
        polygone({ { p.x - 4.0f, p.y + 7.0f }, { p.x + 4.0f, p.y + 7.0f }, { p.x + 3.0f, p.y - 7.0f }, { p.x - 3.0f, p.y - 9.0f } }, { 150, 165, 195, 255 });
        segment({ p.x, p.y - 5.0f }, { p.x, p.y + 4.0f }, 1.5f, { 120, 235, 255, 255 });
    }
    disque(c, 3.5f, { 190, 250, 255, 255 });
}

void iconeCiteArboricole(V2 c) {
    rectangle(c.x - 4.0f, c.y + 4.0f, 8.0f, 22.0f, { 100, 70, 40, 255 });
    disque({ c.x, c.y - 6.0f }, 21.0f, { 48, 140, 95, 255 });
    disque({ c.x - 6.0f, c.y - 12.0f }, 10.0f, { 120, 205, 130, 255 });
    rectangle(c.x - 14.0f, c.y - 3.0f, 8.0f, 7.0f, { 245, 235, 200, 255 }, OR_SOMBRE, 1.0f);
    rectangle(c.x + 6.0f, c.y - 8.0f, 8.0f, 7.0f, { 245, 235, 200, 255 }, OR_SOMBRE, 1.0f);
    rectangle(c.x - 3.0f, c.y - 17.0f, 7.0f, 6.0f, { 245, 235, 200, 255 }, OR_SOMBRE, 1.0f);
    for (int idx = 0; idx < 4; ++idx) {
        disque({ c.x - 12.0f + static_cast<float>(idx) * 8.0f, c.y + 8.0f + static_cast<float>(idx % 2) * 3.0f }, 1.8f, { 255, 225, 110, 255 });
    }
}

void iconePontRacines(V2 c) {
    degrade({ c.x, c.y + 14.0f }, 28.0f, 8.0f, { 130, 230, 225, 255 }, { 50, 140, 160, 255 });
    std::vector<V2> arc;
    arc.reserve(17);
    for (int idx = 0; idx <= 16; ++idx) {
        const float a = PI_F * static_cast<float>(idx) / 16.0f;
        arc.push_back({ c.x - std::cos(a) * 25.0f, c.y + 12.0f - std::sin(a) * 22.0f });
    }
    ligneEpaisse(arc, 10.0f, { 90, 60, 30, 255 });
    ligneEpaisse(arc, 6.0f, { 160, 115, 55, 255 });
    ligneEpaisse(arc, 1.5f, { 240, 200, 110, 255 });
}

void dessinerIcone(int etape, V2 c) {
    switch (etape) {
        case 1: iconeAvantPoste(c); break;
        case 2: iconePosteGarde(c); break;
        case 3: iconeClairiere(c); break;
        case 4: iconeCitadelleSuspendue(c); break;
        case 5: iconeMenhirs(c); break;
        case 6: iconeCiteArboricole(c); break;
        case 7: iconePontRacines(c); break;
        default: break;
    }
}

void symboleRang(const Font& police, int rang, V2 c, float r) {
    const Color k = ENCRE;
    const float u = r / 12.0f;
    switch (rang) {
        case 1: {
            std::vector<V2> h, b;
            for (int idx = 0; idx <= 10; ++idx) {
                const float x = -8.0f + 1.6f * static_cast<float>(idx);
                const float y = 4.5f * (1.0f - (x / 8.0f) * (x / 8.0f));
                h.push_back({ c.x + x * u, c.y - y * u });
                b.push_back({ c.x + x * u, c.y + y * u });
            }
            ligneEpaisse(h, 1.8f * u, k);
            ligneEpaisse(b, 1.8f * u, k);
            disque(c, 2.6f * u, k);
            break;
        }
        case 2:
            segment({ c.x - 6.0f * u, c.y + 7.0f * u }, { c.x + 4.0f * u, c.y - 3.0f * u }, 2.0f * u, k);
            polygone({ { c.x + 8.0f * u, c.y - 8.0f * u }, { c.x + 1.0f * u, c.y - 6.0f * u }, { c.x + 6.0f * u, c.y - 1.0f * u } }, k);
            break;
        case 3:
            polygone({ { c.x - 7.0f * u, c.y - 7.0f * u }, { c.x + 7.0f * u, c.y - 7.0f * u }, { c.x + 7.0f * u, c.y + 1.0f * u }, { c.x, c.y + 8.0f * u }, { c.x - 7.0f * u, c.y + 1.0f * u } }, k);
            break;
        case 4: {
            std::vector<V2> arc;
            for (int idx = 0; idx <= 12; ++idx) {
                const float a = -PI_F * 0.5f + PI_F * static_cast<float>(idx) / 12.0f;
                arc.push_back({ c.x - 4.0f * u + std::cos(a) * 6.0f * u, c.y + std::sin(a) * 8.0f * u });
            }
            ligneEpaisse(arc, 1.8f * u, k);
            segment({ c.x - 4.0f * u, c.y - 8.0f * u }, { c.x - 4.0f * u, c.y + 8.0f * u }, 1.0f * u, k);
            segment({ c.x - 4.0f * u, c.y }, { c.x + 8.0f * u, c.y }, 1.4f * u, k);
            break;
        }
        case 5:
            for (int idx = 0; idx < 3; ++idx) {
                const float a = PI_F * static_cast<float>(idx) / 3.0f + 0.3f;
                segment({ c.x - std::cos(a) * 8.0f * u, c.y - std::sin(a) * 8.0f * u }, { c.x + std::cos(a) * 8.0f * u, c.y + std::sin(a) * 8.0f * u }, 1.6f * u, k);
            }
            disque(c, 2.0f * u, k);
            break;
        case 6:
            segment({ c.x, c.y + 8.0f * u }, { c.x, c.y - 2.0f * u }, 2.0f * u, k);
            segment({ c.x, c.y - 2.0f * u }, { c.x - 6.0f * u, c.y - 8.0f * u }, 1.8f * u, k);
            segment({ c.x, c.y - 2.0f * u }, { c.x + 6.0f * u, c.y - 8.0f * u }, 1.8f * u, k);
            segment({ c.x - 3.0f * u, c.y - 5.0f * u }, { c.x - 8.0f * u, c.y - 4.0f * u }, 1.4f * u, k);
            segment({ c.x + 3.0f * u, c.y - 5.0f * u }, { c.x + 8.0f * u, c.y - 4.0f * u }, 1.4f * u, k);
            break;
        case 7:
            disque({ c.x - 4.0f * u, c.y }, 1.8f * u, k);
            for (int idx = 1; idx <= 2; ++idx) {
                std::vector<V2> arc;
                for (int j = 0; j <= 8; ++j) {
                    const float a = -0.9f + 1.8f * static_cast<float>(j) / 8.0f;
                    arc.push_back({ c.x - 4.0f * u + std::cos(a) * 4.5f * static_cast<float>(idx) * u, c.y + std::sin(a) * 4.5f * static_cast<float>(idx) * u });
                }
                ligneEpaisse(arc, 1.4f * u, k);
            }
            break;
        case 8:
            polygone({ { c.x - 8.0f * u, c.y + 6.0f * u }, { c.x - 8.0f * u, c.y - 5.0f * u }, { c.x - 4.0f * u, c.y }, { c.x, c.y - 7.0f * u }, { c.x + 4.0f * u, c.y }, { c.x + 8.0f * u, c.y - 5.0f * u }, { c.x + 8.0f * u, c.y + 6.0f * u } }, k);
            break;
        default: break;
    }
    (void)police;
}

void medaillon(const Font& police, V2 c, float r, int numero, bool actif = true) {
    disque(c, r + 2.0f, OR_SOMBRE);
    disque(c, r, actif ? Color{ 250, 224, 130, 255 } : Color{ 170, 160, 120, 255 });
    anneau(c, r - 3.0f, 1.2f, avecAlpha(OR_SOMBRE, 200));
    texteCentre(police, std::to_string(numero), r * 1.15f, ENCRE, c.x, c.y);
}

// ------------------------------------------------------------------ decor statique
V2 centreForet() { return { 960.0f, 540.0f }; }
constexpr float RX_FORET = 905.0f;
constexpr float RY_FORET = 505.0f;

float bruitForet(float a) {
    return 1.0f + 0.035f * std::sin(3.0f * a + 1.0f) + 0.025f * std::sin(5.0f * a + 2.0f) + 0.018f * std::sin(9.0f * a);
}

bool dansForet(V2 p, float k = 1.0f) {
    const float dx = p.x - 960.0f;
    const float dy = p.y - 540.0f;
    const float a = std::atan2(dy, dx);
    const float r = std::hypot(dx / RX_FORET, dy / RY_FORET);
    return r < bruitForet(a) * k;
}

void foretPolygone(float echelle, Color col) {
    constexpr int N = 200;
    const V2 c = centreForet();
    for (int idx = 0; idx < N; ++idx) {
        const float a1 = 2.0f * PI_F * static_cast<float>(idx) / static_cast<float>(N);
        const float a2 = 2.0f * PI_F * static_cast<float>(idx + 1) / static_cast<float>(N);
        const float r1 = bruitForet(a1) * echelle;
        const float r2 = bruitForet(a2) * echelle;
        const V2 p1 = { 960.0f + std::cos(a1) * RX_FORET * r1, 540.0f + std::sin(a1) * RY_FORET * r1 };
        const V2 p2 = { 960.0f + std::cos(a2) * RX_FORET * r2, 540.0f + std::sin(a2) * RY_FORET * r2 };
        DrawTriangle(c, p2, p1, col);
    }
}

bool pointDansRect(V2 p, const Rect& r, float m) {
    return p.x > r.x - m && p.x < r.x + r.w + m && p.y > r.y - m && p.y < r.y + r.h + m;
}

bool pointDansRec(V2 p, Rectangle r) {
    return CheckCollisionPointRec(p, r);
}

struct Geometrie {
    std::vector<std::vector<V2>> sentiers;
    std::vector<std::vector<V2>> racines;
    std::vector<std::vector<V2>> rivieres;
};

Geometrie calculerGeometrie() {
    Geometrie g;
    for (const auto& s : sentiersElfes) {
        const auto& a = CampagneElfes::zone(s.de);
        const auto& b = CampagneElfes::zone(s.vers);
        g.sentiers.push_back(echantillonner({ a.x, a.y }, { s.c1x, s.c1y }, { s.c2x, s.c2y }, { b.x, b.y }));
    }
    for (const auto& r : racinesElfes) {
        const auto& a = CampagneElfes::zone(r.first);
        const auto& b = CampagneElfes::zone(r.second);
        const V2 pa = { a.x, a.y }, pb = { b.x, b.y };
        auto pts = echantillonner(pa, addV2(pa, mulV2(subV2(pb, pa), 0.4f)), addV2(pa, mulV2(subV2(pb, pa), 0.75f)), pb);
        std::vector<V2> coupe;
        for (const auto& p : pts) {
            if (dist(p, pb) > 62.0f) coupe.push_back(p);
        }
        coupe.push_back(addV2(pb, mulV2(subV2(pa, pb), 62.0f / dist(pa, pb))));
        g.racines.push_back(coupe);
    }
    for (const auto& r : rivieresElfes) {
        std::vector<V2> pts;
        for (size_t idx = 0; idx + 3 < r.size(); idx += 3) {
            auto seg = echantillonner({ r[idx].x, r[idx].y }, { r[idx + 1].x, r[idx + 1].y }, { r[idx + 2].x, r[idx + 2].y }, { r[idx + 3].x, r[idx + 3].y });
            pts.insert(pts.end(), seg.begin(), seg.end());
        }
        g.rivieres.push_back(pts);
    }
    return g;
}

void construireFond(RenderTexture2D& rt, const Geometrie& geo, const Font& police) {
    BeginTextureMode(rt);
    ClearBackground(PARCHEMIN);
    std::random_device rd;
    std::mt19937 rng(rd());
    auto alea = [&](float a, float b) { return std::uniform_real_distribution<float>(a, b)(rng); };
    for (int idx = 0; idx < 2600; ++idx) {
        disque({ alea(0.0f, 1920.0f), alea(0.0f, 1080.0f) }, alea(0.6f, 1.8f), { 150, 130, 70, clampU8(alea(8.0f, 26.0f)) });
    }
    for (int idx = 0; idx < 70; ++idx) {
        disque({ alea(0.0f, 1920.0f), alea(0.0f, 1080.0f) }, alea(14.0f, 40.0f), { 120, 170, 110, clampU8(alea(10.0f, 22.0f)) });
    }
    foretPolygone(1.035f, { 70, 130, 90, 60 });
    constexpr Color anneaux[7] = {
        { 20, 92, 72, 255 }, { 28, 112, 80, 255 }, { 40, 136, 92, 255 },
        { 62, 160, 100, 255 }, { 98, 184, 108, 255 }, { 150, 200, 110, 255 }, { 205, 206, 110, 255 }
    };
    constexpr float echelles[7] = { 1.0f, 0.86f, 0.72f, 0.58f, 0.44f, 0.30f, 0.17f };
    for (int idx = 0; idx < 7; ++idx) foretPolygone(echelles[idx], anneaux[idx]);
    std::vector<V2> obst;
    for (const auto& s : geo.sentiers) obst.insert(obst.end(), s.begin(), s.end());
    for (const auto& s : geo.racines) obst.insert(obst.end(), s.begin(), s.end());
    std::vector<V2> eau;
    for (const auto& s : geo.rivieres) eau.insert(eau.end(), s.begin(), s.end());
    for (const auto& r : geo.rivieres) {
        ligneEpaisse(r, 26.0f, { 20, 100, 110, 150 });
        ligneEpaisse(r, 18.0f, { 70, 190, 200, 255 });
        ligneEpaisse(r, 11.0f, { 140, 235, 235, 255 });
        std::vector<V2> reflet;
        for (size_t idx = 0; idx < r.size(); idx += 2) reflet.push_back({ r[idx].x + 2.0f, r[idx].y - 2.0f });
        ligneEpaisse(reflet, 2.0f, { 255, 255, 255, 170 });
    }
    degrade({ BASSIN.x, BASSIN.y }, BASSIN.rx + 8.0f, BASSIN.ry + 8.0f, { 170, 240, 240, 255 }, { 40, 140, 150, 255 });
    degrade({ LAC_SACRE.x, LAC_SACRE.y }, LAC_SACRE.rx + 14.0f, LAC_SACRE.ry + 14.0f, { 40, 120, 130, 160 }, { 20, 90, 100, 0 });
    degrade({ LAC_SACRE.x, LAC_SACRE.y }, LAC_SACRE.rx, LAC_SACRE.ry, { 255, 238, 170, 255 }, { 60, 170, 185, 255 });
    for (int idx = 1; idx <= 4; ++idx) {
        const float k = 1.0f - static_cast<float>(idx) * 0.17f;
        DrawEllipseLines(static_cast<int>(LAC_SACRE.x), static_cast<int>(LAC_SACRE.y),
                         LAC_SACRE.rx * k, LAC_SACRE.ry * k, { 255, 255, 255, 90 });
    }
    int plantes = 0;
    for (int essai = 0; essai < 9000 && plantes < 2100; ++essai) {
        const V2 p = { alea(40.0f, 1880.0f), alea(30.0f, 1050.0f) };
        if (!dansForet(p, 0.985f)) continue;
        bool ok = true;
        for (const auto& z : carteElfes) {
            if (dist(p, { z.x, z.y }) < z.rayon + 40.0f) { ok = false; break; }
        }
        if (!ok) continue;
        for (const auto& e : etiquettesElfes) {
            if (p.x > e.x - 14.0f && p.x < e.x + e.w + 14.0f && p.y > e.y - 14.0f && p.y < e.y + e.h + 14.0f) { ok = false; break; }
        }
        if (!ok) continue;
        if (pointDansRect(p, RECT_TITRE, 18.0f) || pointDansRect(p, RECT_LEGENDE, 18.0f) || pointDansRect(p, RECT_BOUSSOLE, 8.0f)) continue;
        const float ex = (p.x - LAC_SACRE.x) / (LAC_SACRE.rx + 40.0f);
        const float ey = (p.y - LAC_SACRE.y) / (LAC_SACRE.ry + 40.0f);
        if (ex * ex + ey * ey < 1.0f) continue;
        for (const auto& q : obst) {
            if (dist(p, q) < 30.0f) { ok = false; break; }
        }
        if (!ok) continue;
        for (const auto& q : eau) {
            if (dist(p, q) < 36.0f) { ok = false; break; }
        }
        if (!ok) continue;
        const float d = std::min(1.0f, std::hypot((p.x - 960.0f) / RX_FORET, (p.y - 540.0f) / RY_FORET));
        Color base = d > 0.66f
            ? melange({ 18, 86, 66, 255 }, { 36, 128, 88, 255 }, (1.0f - d) / 0.34f * 0.6f + 0.2f)
            : melange({ 44, 140, 94, 255 }, { 176, 206, 106, 255 }, (0.66f - d) / 0.66f);
        const int v = static_cast<int>(alea(-10.0f, 10.0f));
        base = {
            clampU8(static_cast<float>(base.r + v)),
            clampU8(static_cast<float>(base.g + v)),
            clampU8(static_cast<float>(base.b + v)),
            255
        };
        const float r = alea(12.0f, 24.0f);
        disque({ p.x + 2.5f, p.y + 3.0f }, r, { 8, 40, 30, 70 });
        disque(p, r, base, avecAlpha(melange(base, BLACK, 0.35f), 160), 1.2f);
        disque({ p.x - r * 0.28f, p.y - r * 0.3f }, r * 0.5f, melange(base, { 255, 250, 200, 255 }, 0.38f));
        ++plantes;
    }
    for (const auto& z : carteElfes) {
        const float r = z.rayon + 20.0f;
        degrade({ z.x, z.y }, r + 14.0f, r + 14.0f, { 235, 245, 190, 220 }, { 235, 245, 190, 0 });
        degrade({ z.x, z.y }, r, r, { 205, 232, 150, 255 }, { 120, 190, 110, 230 });
    }
    {
        const V2 c = { 960.0f, 535.0f };
        degrade(c, 330.0f, 270.0f, { 255, 205, 90, 150 }, { 255, 205, 90, 0 }, true);
        rlSetBlendMode(RL_BLEND_ADDITIVE);
        rlBegin(RL_TRIANGLES);
        for (int idx = 0; idx < 18; ++idx) {
            const float a = 2.0f * PI_F * static_cast<float>(idx) / 18.0f + 0.15f;
            constexpr float w = 0.05f;
            rlColor4ub(255, 225, 140, 55);
            rlVertex2f(c.x, c.y);
            rlColor4ub(255, 225, 140, 0);
            rlVertex2f(c.x + std::cos(a - w) * 620.0f, c.y + std::sin(a - w) * 620.0f);
            rlVertex2f(c.x + std::cos(a + w) * 620.0f, c.y + std::sin(a + w) * 620.0f);
        }
        rlEnd();
        rlSetBlendMode(RL_BLEND_ALPHA);
        disque({ c.x + 6.0f, c.y + 14.0f }, 112.0f, { 40, 70, 40, 90 });
        std::mt19937 r2(rd());
        auto a2 = [&](float a, float b) { return std::uniform_real_distribution<float>(a, b)(r2); };
        for (int idx = 0; idx < 90; ++idx) {
            const float ang = a2(0.0f, 2.0f * PI_F);
            const float rad = std::sqrt(a2(0.0f, 1.0f)) * 96.0f;
            const V2 p = { c.x + std::cos(ang) * rad, c.y + std::sin(ang) * rad * 0.92f };
            const float rr = a2(16.0f, 30.0f);
            const Color base = melange({ 206, 160, 40, 255 }, { 255, 226, 120, 255 }, a2(0.0f, 1.0f));
            disque(p, rr, base, { 150, 110, 25, 150 }, 1.0f);
            disque({ p.x - rr * 0.25f, p.y - rr * 0.3f }, rr * 0.5f, melange(base, WHITE, 0.45f));
        }
        for (int idx = 0; idx < 40; ++idx) {
            const float ang = a2(0.0f, 2.0f * PI_F);
            const float rad = a2(30.0f, 130.0f);
            disque({ c.x + std::cos(ang) * rad, c.y + std::sin(ang) * rad }, a2(1.5f, 3.0f), { 255, 250, 200, 230 });
        }
    }
    rectangle(12.0f, 12.0f, 1896.0f, 1056.0f, BLANK, OR_COUL, 7.0f);
    rectangle(28.0f, 28.0f, 1864.0f, 1024.0f, BLANK, avecAlpha(OR_SOMBRE, 220), 2.0f);
    const V2 coins[4] = { { 20.0f, 20.0f }, { 1900.0f, 20.0f }, { 20.0f, 1060.0f }, { 1900.0f, 1060.0f } };
    for (const auto& k : coins) {
        polygone({ { k.x, k.y - 18.0f }, { k.x + 18.0f, k.y }, { k.x, k.y + 18.0f }, { k.x - 18.0f, k.y } }, OR_COUL);
        disque(k, 6.0f, EMERAUDE);
    }
    {
        rectangle(RECT_TITRE.x, RECT_TITRE.y, RECT_TITRE.w, RECT_TITRE.h, EMERAUDE, OR_COUL, 4.0f);
        rectangle(RECT_TITRE.x + 8.0f, RECT_TITRE.y + 8.0f, RECT_TITRE.w - 16.0f, RECT_TITRE.h - 16.0f, BLANK, avecAlpha(OR_COUL, 140), 1.5f);
        texteCentre(police, "La Forêt-Monde des Elfes", 36.0f, OR_CLAIR, RECT_TITRE.x + RECT_TITRE.w * 0.5f, RECT_TITRE.y + 42.0f, RECT_TITRE.w - 50.0f);
        texteCentre(police, "Carte de campagne, de la Lisière jusqu'à l'Arbre-Monde", 18.0f, { 220, 235, 200, 255 }, RECT_TITRE.x + RECT_TITRE.w * 0.5f, RECT_TITRE.y + 78.0f, RECT_TITRE.w - 50.0f);
    }
    {
        rectangle(RECT_LEGENDE.x, RECT_LEGENDE.y, RECT_LEGENDE.w, RECT_LEGENDE.h, { 244, 238, 208, 245 }, OR_COUL, 4.0f);
        texteCentre(police, "LÉGENDE · RANGS ELFIQUES", 17.0f, ENCRE, RECT_LEGENDE.x + RECT_LEGENDE.w * 0.5f, RECT_LEGENDE.y + 20.0f, RECT_LEGENDE.w - 24.0f);
        segment({ RECT_LEGENDE.x + 18.0f, RECT_LEGENDE.y + 38.0f }, { RECT_LEGENDE.x + RECT_LEGENDE.w - 18.0f, RECT_LEGENDE.y + 38.0f }, 1.5f, avecAlpha(OR_SOMBRE, 200));
        for (int idx = 1; idx <= 8; ++idx) {
            const float y = RECT_LEGENDE.y + 38.0f + 22.5f * static_cast<float>(idx);
            const V2 c = { RECT_LEGENDE.x + 42.0f, y };
            disque(c, 10.5f, OR_COUL, OR_SOMBRE, 1.5f);
            symboleRang(police, idx, c, 10.5f);
            texte(police, std::to_string(idx), 16.0f, ENCRE, RECT_LEGENDE.x + 18.0f, y - 8.0f);
            texte(police, etapesElfes[idx].rang, 18.0f, ENCRE, RECT_LEGENDE.x + 64.0f, y - 9.0f, RECT_LEGENDE.w - 80.0f);
        }
    }
    {
        const V2 c = { RECT_BOUSSOLE.x + RECT_BOUSSOLE.w * 0.5f, RECT_BOUSSOLE.y + RECT_BOUSSOLE.h * 0.5f + 4.0f };
        degrade(c, 84.0f, 84.0f, { 244, 238, 208, 230 }, { 244, 238, 208, 0 });
        anneau(c, 62.0f, 3.0f, OR_SOMBRE);
        anneau(c, 52.0f, 1.5f, avecAlpha(OR_SOMBRE, 180));
        for (int idx = 0; idx < 4; ++idx) {
            const float a = static_cast<float>(idx) * PI_F * 0.5f - PI_F * 0.5f;
            const V2 d = { std::cos(a), std::sin(a) };
            const V2 n = { -d.y, d.x };
            polygone({ addV2(c, mulV2(d, 74.0f)), addV2(c, mulV2(n, 9.0f)), subV2(c, mulV2(n, 9.0f)) }, idx == 0 ? CRAMOISI : EMERAUDE);
            polygone({ subV2(c, mulV2(d, 62.0f)), addV2(c, mulV2(n, 9.0f)), subV2(c, mulV2(n, 9.0f)) }, { 70, 110, 85, 255 });
            const float b = a + PI_F * 0.25f;
            const V2 e = { std::cos(b), std::sin(b) };
            const V2 m = { -e.y, e.x };
            polygone({ addV2(c, mulV2(e, 48.0f)), addV2(c, mulV2(m, 6.0f)), subV2(c, mulV2(m, 6.0f)) }, OR_COUL);
        }
        disque(c, 6.0f, OR_CLAIR, OR_SOMBRE, 1.5f);
        texteCentre(police, "N", 20.0f, ENCRE, c.x, c.y - 90.0f);
    }
    EndTextureMode();
}
}  // namespace
int ExecuterCarteElfes() {
    bool policePerso = false;
    const Font police = chargerPoliceLocale(policePerso);
    const Geometrie geo = calculerGeometrie();
    RenderTexture2D rtFond = LoadRenderTexture(static_cast<int>(LARGEUR), static_cast<int>(HAUTEUR_CARTE));
    construireFond(rtFond, geo, police);

    CampagneElfes camp;
    camp.charger();

    int selection = 1;
    int batailleLancee = 0;

    while (!WindowShouldClose() && batailleLancee == 0) {
        const float sw = static_cast<float>(GetScreenWidth());
        const float sh = static_cast<float>(GetScreenHeight());
        const float scale = std::min(sw / LARGEUR, sh / HAUTEUR);
        const float ox = (sw - LARGEUR * scale) * 0.5f;
        const float oy = (sh - HAUTEUR * scale) * 0.5f;

        const V2 sourisEcran = GetMousePosition();
        const V2 souris = { (sourisEcran.x - ox) / scale, (sourisEcran.y - oy) / scale };

        const Rectangle recActionEcran = {
            ox + 1240.0f * scale,
            oy + 18.0f * scale,
            340.0f * scale,
            42.0f * scale
        };
        const Rectangle recRetourEcran = {
            ox + 1240.0f * scale,
            oy + 66.0f * scale,
            340.0f * scale,
            42.0f * scale
        };
        const Rectangle recResetEcran = {
            ox + 1600.0f * scale,
            oy + 34.0f * scale,
            290.0f * scale,
            52.0f * scale
        };

        const ZoneCliquable& zSel = CampagneElfes::zone(selection);
        const bool actionDispo = (camp.statut(zSel) == Statut::Ouvert);

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (pointDansRec(sourisEcran, recRetourEcran)) {
                batailleLancee = -1;
                break;
            } else if (actionDispo && pointDansRec(sourisEcran, recActionEcran)) {
                batailleLancee = camp.prochaineBataille(zSel);
            } else if (pointDansRec(sourisEcran, recResetEcran)) {
                camp.gagnees.clear();
                camp.sauver();
                selection = 1;
            } else {
                for (const auto& z : carteElfes) {
                    if (dist(souris, { z.x, z.y }) <= z.rayon + 8.0f) {
                        selection = z.id;
                        break;
                    }
                }
            }
        }

        const float temps = static_cast<float>(GetTime());

        BeginDrawing();
        ClearBackground(EMERAUDE_SOMBRE);

        // Barre superieure de progression et boutons
        rectangle(ox, oy, LARGEUR * scale, HAUTEUR_BARRE * scale, EMERAUDE, OR_COUL, 2.0f);

        const size_t nbEtapes = sizeof(etapesElfes) / sizeof(etapesElfes[0]);
        const size_t idxEtape = (zSel.etape >= 0 && static_cast<size_t>(zSel.etape) < nbEtapes)
            ? static_cast<size_t>(zSel.etape)
            : 0;
        const InfoEtape& infoSel = etapesElfes[idxEtape];

        const int rangActuel = camp.rang();
        const char* nomRang = (rangActuel > 0 && static_cast<size_t>(rangActuel) < nbEtapes)
            ? etapesElfes[static_cast<size_t>(rangActuel)].rang
            : "Novice";

        texte(police, "La Forêt-Monde des Elfes — Rang : " + std::string(nomRang),
              26.0f * scale, OR_CLAIR, ox + 24.0f * scale, oy + 20.0f * scale, 1180.0f * scale);
        texte(police, "Zone sélectionnée : " + zSel.nom + " (" + infoSel.nom + ")",
              20.0f * scale, PARCHEMIN, ox + 24.0f * scale, oy + 62.0f * scale, 1180.0f * scale);

        // Bouton principal d'action
        const std::string libAction = actionDispo
            ? ("Livrer la bataille " + std::to_string(camp.prochaineBataille(zSel)))
            : (camp.statut(zSel) == Statut::Termine ? "Zone conquise" : "Zone verrouillée");
        DrawRectangleRec(recActionEcran, actionDispo ? CRAMOISI : Color{ 44, 96, 78, 255 });
        DrawRectangleLinesEx(recActionEcran, 1.5f * scale, actionDispo ? OR_CLAIR : avecAlpha(OR_COUL, 140));
        texteCentre(police, libAction, 18.0f * scale, actionDispo ? WHITE : PARCHEMIN,
                    recActionEcran.x + recActionEcran.width * 0.5f,
                    recActionEcran.y + recActionEcran.height * 0.5f,
                    recActionEcran.width - 16.0f * scale);

        // Bouton RETOUR
        const bool hoverRetour = pointDansRec(sourisEcran, recRetourEcran);
        DrawRectangleRec(recRetourEcran, hoverRetour ? COL_RETOUR_HOVER : COL_RETOUR_FILL);
        DrawRectangleLinesEx(recRetourEcran, 1.5f * scale, hoverRetour ? OR_CLAIR : COL_RETOUR_LINE);
        texteCentre(police, "RETOUR", 18.0f * scale, COL_RETOUR_TEXT,
                    recRetourEcran.x + recRetourEcran.width * 0.5f,
                    recRetourEcran.y + recRetourEcran.height * 0.5f,
                    recActionEcran.width - 16.0f * scale);

        // Bouton Nouvelle campagne
        const bool hoverReset = pointDansRec(sourisEcran, recResetEcran);
        DrawRectangleRec(recResetEcran, hoverReset ? Color{ 48, 112, 88, 255 } : EMERAUDE_SOMBRE);
        DrawRectangleLinesEx(recResetEcran, 1.5f * scale, OR_COUL);
        texteCentre(police, "Nouvelle campagne", 18.0f * scale, OR_CLAIR,
                    recResetEcran.x + recResetEcran.width * 0.5f,
                    recResetEcran.y + recResetEcran.height * 0.5f,
                    recResetEcran.width - 16.0f * scale);

        // Carte pre-rendue en 1920x1080 (inversee verticalement en Raylib)
        const Rectangle src = { 0.0f, 0.0f, static_cast<float>(rtFond.texture.width), -static_cast<float>(rtFond.texture.height) };
        const Rectangle dst = { ox, oy + HAUTEUR_BARRE * scale, LARGEUR * scale, HAUTEUR_CARTE * scale };
        DrawTexturePro(rtFond.texture, src, dst, { 0.0f, 0.0f }, 0.0f, WHITE);

        // Sentiers & racines
        for (const auto& pts : geo.sentiers) {
            std::vector<V2> pScale;
            pScale.reserve(pts.size());
            for (const auto& p : pts) pScale.push_back({ ox + p.x * scale, oy + (HAUTEUR_BARRE + p.y) * scale });
            ligneEpaisse(pScale, 5.0f * scale, avecAlpha(OR_CLAIR, 175));
        }
        for (const auto& pts : geo.racines) {
            std::vector<V2> pScale;
            pScale.reserve(pts.size());
            for (const auto& p : pts) pScale.push_back({ ox + p.x * scale, oy + (HAUTEUR_BARRE + p.y) * scale });
            ligneEpaisse(pScale, 12.0f * scale, { 85, 58, 30, 255 });
            ligneEpaisse(pScale, 7.0f * scale, { 155, 110, 52, 255 });
            ligneEpaisse(pScale, 2.0f * scale, { 240, 200, 110, 210 });
        }

        // Zones cliquables, icones et medaillons
        for (const auto& z : carteElfes) {
            const V2 c = { ox + z.x * scale, oy + (HAUTEUR_BARRE + z.y) * scale };
            const float r = z.rayon * scale;
            const Statut st = camp.statut(z);

            if (st == Statut::Ouvert) {
                const float k = std::fmod(temps, 1.8f) / 1.8f;
                anneau(c, r + (4.0f + k * 14.0f) * scale, 2.5f * scale, avecAlpha(OR_CLAIR, static_cast<int>(220.0f * (1.0f - k))));
            }
            if (z.id == selection) {
                anneau(c, r + 6.0f * scale, 3.5f * scale, CRAMOISI);
            }
            dessinerIcone(z.etape, c);
            if (st == Statut::Termine) {
                disque({ c.x + r * 0.68f, c.y - r * 0.68f }, 11.0f * scale, VERT_OK, WHITE, 2.0f * scale);
            } else if (st == Statut::Verrouille) {
                disque(c, r * 0.45f, avecAlpha(EMERAUDE_SOMBRE, 170), avecAlpha(OR_COUL, 140), 1.5f * scale);
            }
            medaillon(police, { c.x, c.y + r + 10.0f * scale }, 13.0f * scale, z.etape, st != Statut::Verrouille);
        }

        // Etiquettes des lieux
        for (const auto& et : etiquettesElfes) {
            const Rectangle rEt = {
                ox + et.x * scale,
                oy + (HAUTEUR_BARRE + et.y) * scale,
                et.w * scale,
                et.h * scale
            };
            DrawRectangleRec(rEt, avecAlpha(PARCHEMIN, 225));
            DrawRectangleLinesEx(rEt, 1.5f * scale, avecAlpha(OR_SOMBRE, 210));
            if (et.ligne2) {
                texteCentre(police, et.ligne1, 15.0f * scale, ENCRE, rEt.x + rEt.width * 0.5f, rEt.y + rEt.height * 0.32f, rEt.width - 8.0f * scale);
                texteCentre(police, et.ligne2, 15.0f * scale, ENCRE, rEt.x + rEt.width * 0.5f, rEt.y + rEt.height * 0.72f, rEt.width - 8.0f * scale);
            } else {
                texteCentre(police, et.ligne1, 16.0f * scale, ENCRE, rEt.x + rEt.width * 0.5f, rEt.y + rEt.height * 0.5f, rEt.width - 8.0f * scale);
            }
        }

        EndDrawing();
    }

    if (rtFond.texture.id != 0) {
        UnloadRenderTexture(rtFond);
    }
    if (policePerso && police.texture.id != GetFontDefault().texture.id) {
        UnloadFont(police);
    }
    return batailleLancee;
}