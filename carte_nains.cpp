//
// Created by pmboulnois on 25/11/2026.
//
#include "carte_nains.h"
#include "raylib.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <sstream>
#include <string>
#include <utility>
#include <vector>
using namespace CampagneNainsData;
namespace {
// ------------------------------------------------------------------ palette CSS -> raylib
constexpr Color COL_BG           = { 0x12, 0x0f, 0x12, 255 };
constexpr Color COL_PANEL        = { 0x1d, 0x18, 0x19, 255 };
constexpr Color COL_MAP_BG       = { 0x0b, 0x09, 0x0b, 255 };
constexpr Color COL_INK          = { 0xef, 0xe3, 0xcf, 255 };
constexpr Color COL_MUTED        = { 0xa8, 0x9a, 0x8b, 255 };
constexpr Color COL_LINE         = { 0x3a, 0x30, 0x30, 255 };
constexpr Color COL_FORGE        = { 0xff, 0x9a, 0x2e, 255 };
constexpr Color COL_GOLD         = { 0xe0, 0xb8, 0x4a, 255 };
constexpr Color COL_RUST         = { 0xa8, 0x42, 0x1a, 255 };
constexpr Color COL_ON_RUST      = { 0xff, 0xf3, 0xe0, 255 };
constexpr Color COL_RETOUR_FILL  = { 0x1e, 0x29, 0x38, 255 };
constexpr Color COL_RETOUR_HOVER = { 0x2c, 0x3c, 0x52, 255 };
constexpr Color COL_RETOUR_LINE  = { 0x8b, 0xa3, 0xc4, 255 };
constexpr Color COL_RETOUR_TEXT  = { 0xe8, 0xf0, 0xf8, 255 };
// ------------------------------------------------------------------ PRNG déterministe (identique au JS)
struct RngJS {
    int32_t seed;
    explicit RngJS(int32_t s) : seed(s) {}
    float next() {
        seed = static_cast<int32_t>(static_cast<uint32_t>(seed) + 0x6D2B79F5u);
        uint32_t u = static_cast<uint32_t>(seed);
        uint32_t t = (u ^ (u >> 15)) * (1u | u);
        t = (t + ((t ^ (t >> 7)) * (61u | t))) ^ t;
        return static_cast<float>((t ^ (t >> 14)) >> 0) / 4294967296.0f;
    }
};

// ------------------------------------------------------------------ polices & texte
Font g_fontDisplay = { 0 };
Font g_fontBody = { 0 };
bool g_fontsLoaded = false;

void chargerPolices() {
    if (g_fontsLoaded) return;
    const char* cheminsDisplay[] = {
        "assets/UncialAntiqua-Regular.ttf",
        "assets/font.ttf",
        "C:/Windows/Fonts/georgiab.ttf",
        "C:/Windows/Fonts/pala.ttf",
        "C:/Windows/Fonts/georgia.ttf"
    };
    const char* cheminsBody[] = {
        "assets/Alegreya-Regular.ttf",
        "assets/font.ttf",
        "C:/Windows/Fonts/georgia.ttf",
        "C:/Windows/Fonts/times.ttf"
    };
    for (const char* c : cheminsDisplay) {
        if (FileExists(c)) {
            g_fontDisplay = LoadFontEx(c, 42, nullptr, 0);
            if (g_fontDisplay.texture.id != 0) {
                SetTextureFilter(g_fontDisplay.texture, TEXTURE_FILTER_BILINEAR);
                break;
            }
        }
    }
    if (g_fontDisplay.texture.id == 0) g_fontDisplay = GetFontDefault();

    for (const char* c : cheminsBody) {
        if (FileExists(c)) {
            g_fontBody = LoadFontEx(c, 32, nullptr, 0);
            if (g_fontBody.texture.id != 0) {
                SetTextureFilter(g_fontBody.texture, TEXTURE_FILTER_BILINEAR);
                break;
            }
        }
    }
    if (g_fontBody.texture.id == 0) g_fontBody = GetFontDefault();
    g_fontsLoaded = true;
}

float largeurTexte(Font f, const std::string& s, float taille) {
    return MeasureTextEx(f, s.c_str(), taille, 1.0f).x;
}

Vector2 tailleTexte(Font f, const std::string& s, float taille) {
    return MeasureTextEx(f, s.c_str(), taille, 1.0f);
}

void drawText(Font f, const std::string& s, float x, float y, float taille, Color col) {
    DrawTextEx(f, s.c_str(), { x, y }, taille, 1.0f, col);
}

void drawTextOutlined(Font f, const std::string& s, float x, float y, float taille, Color col, Color outline, float ep) {
    for (float dx = -ep; dx <= ep; dx += ep) {
        for (float dy = -ep; dy <= ep; dy += ep) {
            if (dx != 0.0f || dy != 0.0f) {
                DrawTextEx(f, s.c_str(), { x + dx, y + dy }, taille, 1.0f, outline);
            }
        }
    }
    DrawTextEx(f, s.c_str(), { x, y }, taille, 1.0f, col);
}

std::string envelopper(Font f, const std::string& s, float taille, float maxW) {
    std::istringstream in(s);
    std::string mot, ligne, res;
    while (in >> mot) {
        std::string essai = ligne.empty() ? mot : ligne + " " + mot;
        if (!ligne.empty() && largeurTexte(f, essai, taille) > maxW) {
            res += ligne + "\n";
            ligne = mot;
        } else {
            ligne = essai;
        }
    }
    return res + ligne;
}

// ------------------------------------------------------------------ primitives SVG -> raylib
void drawRadialGlow(Vector2 c, float rx, float ry, Color col, float maxAlpha) {
    const int steps = 24;
    for (int i = steps; i >= 1; --i) {
        float t = static_cast<float>(i) / steps;
        float a = maxAlpha * (1.0f - t) * (1.0f - t);
        Color layer = { col.r, col.g, col.b, static_cast<unsigned char>(a * 255.0f) };
        DrawEllipse(static_cast<int>(c.x), static_cast<int>(c.y), rx * t, ry * t, layer);
    }
}

Vector2 evalCubic(Vector2 p0, Vector2 p1, Vector2 p2, Vector2 p3, float t) {
    float u = 1.0f - t;
    return {
        u*u*u*p0.x + 3*u*u*t*p1.x + 3*u*t*t*p2.x + t*t*t*p3.x,
        u*u*u*p0.y + 3*u*u*t*p1.y + 3*u*t*t*p2.y + t*t*t*p3.y
    };
}

std::vector<Vector2> sampleCubic(Vector2 p0, Vector2 p1, Vector2 p2, Vector2 p3, int segments = 36) {
    std::vector<Vector2> pts;
    pts.reserve(segments + 1);
    for (int i = 0; i <= segments; ++i) {
        pts.push_back(evalCubic(p0, p1, p2, p3, static_cast<float>(i) / segments));
    }
    return pts;
}

void drawThickCurve(const std::vector<Vector2>& pts, float epaisseur, Color col) {
    for (size_t i = 0; i + 1 < pts.size(); ++i) {
        DrawLineEx(pts[i], pts[i + 1], epaisseur, col);
        DrawCircleV(pts[i], epaisseur * 0.5f, col);
    }
    if (!pts.empty()) DrawCircleV(pts.back(), epaisseur * 0.5f, col);
}

void drawDottedCurve(const std::vector<Vector2>& pts, float rayonPoint, float espacement, Color col) {
    float accum = 0.0f;
    for (size_t i = 0; i + 1 < pts.size(); ++i) {
        float seg = std::hypot(pts[i + 1].x - pts[i].x, pts[i + 1].y - pts[i].y);
        if (seg < 1e-4f) continue;
        float pos = accum;
        while (pos <= seg) {
            float t = pos / seg;
            Vector2 p = { pts[i].x + (pts[i + 1].x - pts[i].x) * t,
                          pts[i].y + (pts[i + 1].y - pts[i].y) * t };
            DrawCircleV(p, rayonPoint, col);
            pos += espacement;
        }
        accum = pos - seg;
    }
}

void drawHexagonFilled(Vector2 c, float r, Color fill) {
    Vector2 pts[6];
    for (int i = 0; i < 6; ++i) {
        float a = (60.0f * i - 90.0f) * DEG2RAD;
        pts[i] = { c.x + r * std::cos(a), c.y + r * std::sin(a) };
    }
    for (int i = 0; i < 6; ++i) {
        DrawTriangle(c, pts[(i + 1) % 6], pts[i], fill);
    }
}

void drawHexagonOutline(Vector2 c, float r, float epaisseur, Color stroke, bool dashed = false) {
    Vector2 pts[6];
    for (int i = 0; i < 6; ++i) {
        float a = (60.0f * i - 90.0f) * DEG2RAD;
        pts[i] = { c.x + r * std::cos(a), c.y + r * std::sin(a) };
    }
    for (int i = 0; i < 6; ++i) {
        Vector2 a = pts[i];
        Vector2 b = pts[(i + 1) % 6];
        if (!dashed) {
            DrawLineEx(a, b, epaisseur, stroke);
            DrawCircleV(a, epaisseur * 0.5f, stroke);
        } else {
            float len = std::hypot(b.x - a.x, b.y - a.y);
            for (float d = 0.0f; d < len; d += 12.0f) {
                float t0 = d / len;
                float t1 = std::min(1.0f, (d + 7.0f) / len);
                DrawLineEx({ a.x + (b.x - a.x) * t0, a.y + (b.y - a.y) * t0 },
                           { a.x + (b.x - a.x) * t1, a.y + (b.y - a.y) * t1 },
                           epaisseur, stroke);
            }
        }
    }
}

// ------------------------------------------------------------------ construction du décor statique (1000 x 1560)
struct EdgeCurve {
    int targetId;
    std::vector<Vector2> pts;
};

RenderTexture2D construireDecorMontagne(std::vector<EdgeCurve>& outEdges) {
    RenderTexture2D rt = LoadRenderTexture(static_cast<int>(LARGEUR_CARTE), static_cast<int>(HAUTEUR_CARTE));
    SetTextureFilter(rt.texture, TEXTURE_FILTER_BILINEAR);

    RngJS rand(1337);

    BeginTextureMode(rt);
    ClearBackground(COL_MAP_BG);

    // 1. Ciel et étoiles
    DrawRectangleGradientV(0, 0, 1000, 260, { 0x1c, 0x25, 0x40, 255 }, { 0x7b, 0x6f, 0x8c, 255 });
    for (int i = 0; i < 40; ++i) {
        float cx = rand.next() * 1000.0f;
        float cy = rand.next() * 90.0f;
        float r = 0.8f + rand.next() * 1.2f;
        unsigned char alpha = static_cast<unsigned char>((0.5f + rand.next() * 0.4f) * 255.0f);
        DrawCircleV({ cx, cy }, r, { 0xf4, 0xef, 0xe0, alpha });
    }

    // 2. Sommets montagneux
    const Vector2 peaks[] = {
        {0, 175}, {110, 120}, {190, 150}, {300, 62}, {380, 112},
        {500, 22}, {620, 104}, {705, 58}, {820, 124}, {905, 92}, {1000, 150}
    };
    Color colMontagne = { 0x3b, 0x41, 0x4d, 255 };
    for (int i = 0; i < 10; ++i) {
        Vector2 p1 = peaks[i];
        Vector2 p2 = peaks[i + 1];
        Vector2 b1 = { p1.x, 320.0f };
        Vector2 b2 = { p2.x, 320.0f };
        DrawTriangle(p1, b1, b2, colMontagne);
        DrawTriangle(p1, b2, p2, colMontagne);
    }

    // Neige sur les 4 pics principaux
    const Vector2 snowPeaks[] = { {300, 62}, {500, 22}, {705, 58}, {905, 92} };
    Color colNeige = { 0xe8, 0xec, 0xf4, 255 };
    for (const auto& sp : snowPeaks) {
        float x = sp.x, y = sp.y;
        Vector2 sPts[6] = {
            {x, y}, {x - 26, y + 38}, {x - 8, y + 30},
            {x + 4, y + 44}, {x + 14, y + 30}, {x + 28, y + 38}
        };
        for (int k = 1; k < 5; ++k) {
            DrawTriangle(sPts[0], sPts[k], sPts[k + 1], colNeige);
        }
    }

    // 3. Strates géologiques
    for (int s = 1; s <= 8; ++s) {
        const InfoEtape& st = ETAPES[s];
        Color topCol = { st.c1[0], st.c1[1], st.c1[2], 255 };
        Color botCol = { st.c2[0], st.c2[1], st.c2[2], 255 };
        float yBottom = (s == 8) ? HAUTEUR_CARTE : ETAPES[s + 1].y0 + 25.0f;

        std::vector<Vector2> ridge;
        for (float x = 0.0f; x <= 1000.0f; x += 24.0f) {
            ridge.push_back({ x, st.y0 + (rand.next() - 0.5f) * 18.0f });
        }
        if (ridge.back().x < 1000.0f) {
            ridge.push_back({ 1000.0f, st.y0 + (rand.next() - 0.5f) * 18.0f });
        }

        int bandStart = static_cast<int>(st.y0 - 12.0f);
        int bandEnd = static_cast<int>(yBottom);
        DrawRectangleGradientV(0, bandStart, 1000, bandEnd - bandStart, topCol, botCol);

        for (size_t i = 0; i + 1 < ridge.size(); ++i) {
            Vector2 a = ridge[i];
            Vector2 b = ridge[i + 1];
            DrawLineEx(a, b, 3.0f, { 0, 0, 0, 90 });
        }
    }

    // 4. Lueurs d'ambiance
    drawRadialGlow({ 500, 565 }, 520, 150, { 0xff, 0x7a, 0x1a, 255 }, 0.55f);
    drawRadialGlow({ 500, 935 }, 520, 170, { 0x7b, 0x66, 0xff, 255 }, 0.55f);
    drawRadialGlow({ 500, 1320 }, 520, 120, { 0xff, 0xcf, 0x5a, 255 }, 0.28f);
    drawRadialGlow({ 500, 1560 }, 600, 230, { 0xff, 0x5a, 0x0a, 255 }, 0.55f);

    // 5. Grain minéral léger
    for (int i = 0; i < 3200; ++i) {
        float gx = rand.next() * 1000.0f;
        float gy = 150.0f + rand.next() * (HAUTEUR_CARTE - 150.0f);
        DrawPixel(static_cast<int>(gx), static_cast<int>(gy), { 0, 0, 0, 38 });
    }

    // 6. Symboles runiques gravés par strate
    for (int s = 1; s <= 8; ++s) {
        const InfoEtape& st = ETAPES[s];
        float bottom = (s == 8) ? HAUTEUR_CARTE : ETAPES[s + 1].y0;
        for (int i = 0; i < 9; ++i) {
            float rx = 30.0f + rand.next() * 940.0f;
            float ry = st.y0 + 50.0f + rand.next() * (bottom - st.y0 - 70.0f);
            float sz = 10.0f + rand.next() * 8.0f;
            unsigned char alpha = (s == 5) ? 125 : 52;
            Color rc = { st.rune[0], st.rune[1], st.rune[2], alpha };
            int glyphType = static_cast<int>(rand.next() * 6.0f);
            DrawLineEx({ rx, ry - sz }, { rx, ry + sz }, 2.0f, rc);
            if (glyphType % 2 == 0) DrawLineEx({ rx, ry - sz * 0.3f }, { rx + sz * 0.6f, ry - sz * 0.9f }, 2.0f, rc);
            if (glyphType % 3 == 0) DrawLineEx({ rx, ry + sz * 0.2f }, { rx - sz * 0.6f, ry - sz * 0.4f }, 2.0f, rc);
            if (glyphType == 1 || glyphType == 4) DrawLineEx({ rx, ry }, { rx + sz * 0.6f, ry + sz * 0.6f }, 2.0f, rc);
        }
    }

    // 7. Porte de la montagne (arche en pierre + braseros)
    DrawRectangle(432, 222, 136, 78, { 0x17, 0x12, 0x16, 255 });
    DrawCircleSector({ 500, 222 }, 68.0f, 180.0f, 360.0f, 36, { 0x17, 0x12, 0x16, 255 });
    DrawRing({ 500, 222 }, 64.0f, 72.0f, 180.0f, 360.0f, 36, { 0x8b, 0x83, 0x92, 255 });
    DrawLineEx({ 432, 222 }, { 432, 300 }, 7.0f, { 0x8b, 0x83, 0x92, 255 });
    DrawLineEx({ 568, 222 }, { 568, 300 }, 7.0f, { 0x8b, 0x83, 0x92, 255 });

    const Vector2 braseros[2] = { { 418, 232 }, { 582, 232 } };
    for (const auto& b : braseros) {
        drawRadialGlow(b, 26.0f, 26.0f, { 0xff, 0x7a, 0x1a, 255 }, 0.65f);
        DrawCircleV(b, 6.0f, { 0xff, 0xb3, 0x47, 255 });
    }

    // 8. Calcul et dessin des galeries souterraines entre les nœuds
    std::vector<std::pair<int, int>> edges;
    auto addEdge = [&](int a, int b) {
        for (const auto& e : edges) {
            if (e.first == a && e.second == b) return;
        }
        edges.push_back({ a, b });
    };

    for (int s = 1; s <= 7; ++s) {
        auto A = CampagneNains::noeudsEtape(s);
        auto B = (s == 7) ? std::vector<NoeudBataille>{ CampagneNains::parId(24) } : CampagneNains::noeudsEtape(s + 1);
        auto nearest = [](const NoeudBataille& n, const std::vector<NoeudBataille>& list) -> const NoeudBataille& {
            size_t best = 0;
            for (size_t i = 1; i < list.size(); ++i) {
                if (std::abs(list[i].x - n.x) < std::abs(list[best].x - n.x)) best = i;
            }
            return list[best];
        };
        for (const auto& b : B) addEdge(nearest(b, A).id, b.id);
        for (const auto& a : A) addEdge(a.id, nearest(a, B).id);
    }
    addEdge(24, 25);

    outEdges.clear();
    for (const auto& [a, b] : edges) {
        const NoeudBataille& A = CampagneNains::parId(a);
        const NoeudBataille& B = CampagneNains::parId(b);
        bool horiz = (a == 24);
        float x1 = horiz ? A.x + 30.0f : A.x;
        float y1 = horiz ? A.y : A.y + 30.0f;
        float x2 = horiz ? B.x - 30.0f : B.x;
        float y2 = horiz ? B.y : B.y - 30.0f;
        float dy = (y2 - y1) * 0.5f;

        Vector2 c1 = horiz ? Vector2{ x1 + 80.0f, y1 } : Vector2{ x1, y1 + dy };
        Vector2 c2 = horiz ? Vector2{ x2 - 80.0f, y2 } : Vector2{ x2, y2 - dy };

        auto pts = sampleCubic({ x1, y1 }, c1, c2, { x2, y2 }, 36);
        drawThickCurve(pts, 26.0f, { 0x0b, 0x09, 0x0c, 255 });
        drawThickCurve(pts, 12.0f, { 0x2a, 0x22, 0x30, 255 });
        outEdges.push_back({ b, std::move(pts) });
    }

    for (const auto& n : NOEUDS) {
        DrawCircleV({ n.x, n.y }, 48.0f, { 0x0b, 0x09, 0x0c, 255 });
    }

    // 9. Étiquettes d'étapes à gauche et profondeur à droite
    for (int s = 1; s <= 8; ++s) {
        const InfoEtape& st = ETAPES[s];
        std::string lbl = std::string(st.romain) + " · " + st.nomCourt;
        drawTextOutlined(g_fontDisplay, lbl, 18.0f, st.y0 + 10.0f, 26.0f,
                         { 0xf0, 0xdf, 0xba, 255 }, { 10, 8, 10, 220 }, 2.0f);

        std::string depthStr = (st.depth == 0) ? "Surface" : ("-" + std::to_string(st.depth) + " toises");
        float dw = largeurTexte(g_fontBody, depthStr, 21.0f);
        drawTextOutlined(g_fontBody, depthStr, LARGEUR_CARTE - 18.0f - dw, st.y0 + 12.0f, 21.0f,
                         { 0xd8, 0xc9, 0xae, 255 }, { 10, 8, 10, 210 }, 2.0f);
    }

    EndTextureMode();
    return rt;
}

}  // namespace

// ------------------------------------------------------------------ boucle principale
int ExecuterCarteNains() {
    chargerPolices();

    std::vector<EdgeCurve> edgeCurves;
    RenderTexture2D texMontagne = construireDecorMontagne(edgeCurves);

    CampagneNains camp;
    camp.charger();

    int selected = 1;
    int hlStage = 0;
    std::string note;
    float scrollY = 0.0f;
    float targetScrollY = 0.0f;
    int batailleALancer = 0;

    auto scrollerVersNoeud = [&](int id, float mapH) {
        const NoeudBataille& n = CampagneNains::parId(id);
        float maxScroll = std::max(0.0f, HAUTEUR_CARTE - mapH);
        targetScrollY = std::clamp(n.y - mapH * 0.35f, 0.0f, maxScroll);
    };

    while (!WindowShouldClose() && batailleALancer == 0) {
        float sw = static_cast<float>(GetScreenWidth());
        float sh = static_cast<float>(GetScreenHeight());
        Vector2 souris = GetMousePosition();
        bool click = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
        float dt = GetFrameTime();
        float tNow = static_cast<float>(GetTime());

        float margin = std::max(16.0f, (sw - 1180.0f) * 0.5f);
        float contentW = std::min(1180.0f, sw - 32.0f);
        float headerY = 16.0f;
        float agesY = 86.0f;
        float agesH = 54.0f;

        bool victoire = camp.gagnees.count(25) > 0;
        float winBannerH = victoire ? 46.0f : 0.0f;
        float stageY = agesY + agesH + 14.0f + (victoire ? winBannerH + 12.0f : 0.0f);
        float stageH = std::max(260.0f, sh - stageY - 16.0f);

        float panelW = 360.0f;
        float gap = 22.0f;
        float mapColW = std::min(780.0f, contentW - panelW - gap);
        float mapColX = margin;
        float panelX = mapColX + mapColW + gap;

        float scaleMap = mapColW / LARGEUR_CARTE;
        float visibleMapHInDoc = stageH / scaleMap;
        float maxScroll = std::max(0.0f, HAUTEUR_CARTE - visibleMapHInDoc);

        Rectangle rectMapCol = { mapColX, stageY, mapColW, stageH };
        if (CheckCollisionPointRec(souris, rectMapCol)) {
            float wheel = GetMouseWheelMove();
            if (wheel != 0.0f) {
                targetScrollY = std::clamp(targetScrollY - wheel * 90.0f, 0.0f, maxScroll);
            }
        }
        scrollY += (targetScrollY - scrollY) * std::min(1.0f, dt * 12.0f);

        Rectangle btnReset = { margin + contentW - 175.0f, headerY + 14.0f, 175.0f, 36.0f };
        if (click && CheckCollisionPointRec(souris, btnReset)) {
            camp.gagnees.clear();
            camp.sauver();
            selected = 1;
            hlStage = 0;
            note.clear();
            targetScrollY = 0.0f;
        }

        float ageGap = 6.0f;
        float ageW = (contentW - ageGap * 7.0f) / 8.0f;
        for (int s = 1; s <= 8; ++s) {
            Rectangle rAge = { margin + (s - 1) * (ageW + ageGap), agesY, ageW, agesH };
            if (click && CheckCollisionPointRec(souris, rAge)) {
                hlStage = (hlStage == s) ? 0 : s;
                if (hlStage > 0) {
                    auto list = CampagneNains::noeudsEtape(s);
                    if (!list.empty()) scrollerVersNoeud(list.front().id, visibleMapHInDoc);
                }
            }
        }

        int hoveredNode = 0;
        if (CheckCollisionPointRec(souris, rectMapCol)) {
            Vector2 mapMouse = {
                (souris.x - mapColX) / scaleMap,
                (souris.y - stageY) / scaleMap + scrollY
            };
            for (const auto& n : NOEUDS) {
                if (std::hypot(mapMouse.x - n.x, mapMouse.y - n.y) <= 36.0f) {
                    hoveredNode = n.id;
                    if (click) {
                        selected = n.id;
                        note.clear();
                    }
                    break;
                }
            }
        }

        // ------------------------------------------------------------------ RENDU
        BeginDrawing();
        ClearBackground(COL_BG);

        drawText(g_fontDisplay, "La Reconquête des Profondeurs", margin, headerY, 32.0f, COL_GOLD);
        drawText(g_fontBody, "Campagne des Nains, de la Porte de Surface à la Grande Forge Éternelle",
                 margin, headerY + 38.0f, 18.0f, COL_MUTED);

        float hudBataillesX = margin + contentW - 540.0f;
        drawText(g_fontBody, "BATAILLES", hudBataillesX, headerY + 2.0f, 13.0f, COL_MUTED);
        DrawRectangleRec({ hudBataillesX, headerY + 20.0f, 150.0f, 8.0f }, COL_LINE);
        float pct = static_cast<float>(camp.gagnees.size()) / TOTAL_BATAILLES;
        DrawRectangleRec({ hudBataillesX, headerY + 20.0f, 150.0f * pct, 8.0f }, COL_FORGE);
        drawText(g_fontBody, std::to_string(camp.gagnees.size()) + " / " + std::to_string(TOTAL_BATAILLES),
                 hudBataillesX, headerY + 32.0f, 17.0f, COL_INK);

        float hudGradeX = margin + contentW - 365.0f;
        drawText(g_fontBody, "GRADE", hudGradeX, headerY + 2.0f, 13.0f, COL_MUTED);
        drawText(g_fontDisplay, camp.gradeActuel(), hudGradeX, headerY + 20.0f, 18.0f, COL_INK);

        bool hoverReset = CheckCollisionPointRec(souris, btnReset);
        DrawRectangleLinesEx(btnReset, 1.0f, hoverReset ? COL_MUTED : COL_LINE);
        float rw = largeurTexte(g_fontBody, "Nouvelle campagne", 15.0f);
        drawText(g_fontBody, "Nouvelle campagne", btnReset.x + (btnReset.width - rw) * 0.5f,
                 btnReset.y + 10.0f, 15.0f, hoverReset ? COL_INK : COL_MUTED);

        for (int s = 1; s <= 8; ++s) {
            Rectangle rAge = { margin + (s - 1) * (ageW + ageGap), agesY, ageW, agesH };
            auto list = CampagneNains::noeudsEtape(s);
            int doneCount = camp.bataillesGagneesEtape(s);
            bool complete = (doneCount == static_cast<int>(list.size()));
            bool isOn = (hlStage == s);

            DrawRectangleRec(rAge, COL_PANEL);
            DrawRectangleLinesEx(rAge, isOn ? 2.0f : 1.0f, isOn ? COL_FORGE : (complete ? COL_GOLD : COL_LINE));

            std::string titreEtape = std::string(ETAPES[s].romain) + ". " + ETAPES[s].nomCourt;
            std::string embEtape = envelopper(g_fontBody, titreEtape, 12.5f, ageW - 12.0f);
            drawText(g_fontBody, embEtape, rAge.x + 7.0f, rAge.y + 6.0f, 12.5f, COL_INK);

            std::string ratio = std::to_string(doneCount) + " / " + std::to_string(list.size());
            drawText(g_fontBody, ratio, rAge.x + 7.0f, rAge.y + agesH - 18.0f, 14.0f,
                     complete ? COL_GOLD : COL_MUTED);
        }

        if (victoire) {
            Rectangle rWin = { margin, agesY + agesH + 10.0f, contentW, winBannerH };
            DrawRectangleLinesEx(rWin, 1.0f, COL_GOLD);
            const std::string msgWin = "Le trône est à vous. Haut-Roi sous la Montagne !";
            float ww = largeurTexte(g_fontDisplay, msgWin, 20.0f);
            drawText(g_fontDisplay, msgWin, rWin.x + (rWin.width - ww) * 0.5f, rWin.y + 13.0f, 20.0f, COL_GOLD);
        }

        DrawRectangleRec(rectMapCol, COL_MAP_BG);
        BeginScissorMode(static_cast<int>(rectMapCol.x), static_cast<int>(rectMapCol.y),
                         static_cast<int>(rectMapCol.width), static_cast<int>(rectMapCol.height));

        Rectangle srcTex = { 0.0f, 0.0f, LARGEUR_CARTE, -HAUTEUR_CARTE };
        Rectangle dstTex = { mapColX, stageY - scrollY * scaleMap, mapColW, HAUTEUR_CARTE * scaleMap };
        DrawTexturePro(texMontagne.texture, srcTex, dstTex, { 0.0f, 0.0f }, 0.0f, WHITE);

        auto toScreen = [&](Vector2 p) -> Vector2 {
            return { mapColX + p.x * scaleMap, stageY + (p.y - scrollY) * scaleMap };
        };

        for (const auto& ec : edgeCurves) {
            const NoeudBataille& target = CampagneNains::parId(ec.targetId);
            if (camp.statut(target) != Statut::Verrouille) {
                std::vector<Vector2> screenPts;
                screenPts.reserve(ec.pts.size());
                for (const auto& p : ec.pts) screenPts.push_back(toScreen(p));
                drawDottedCurve(screenPts, 2.5f * scaleMap, 18.0f * scaleMap, { 0xff, 0xb3, 0x47, 242 });
            }
        }

        constexpr float R = 32.0f;
        for (const auto& n : NOEUDS) {
            Statut st = camp.statut(n);
            Vector2 c = toScreen({ n.x, n.y });
            float r = R * scaleMap;
            bool isSel = (selected == n.id);
            bool isHl = (hlStage == n.stage);

            if (st == Statut::Ouvert) {
                float k = std::fmod(tNow, 1.9f) / 1.9f;
                float rHalo = (R + 2.0f + k * (R * 0.7f)) * scaleMap;
                unsigned char alphaHalo = static_cast<unsigned char>(0.85f * (1.0f - k) * 255.0f);
                drawHexagonOutline(c, rHalo, 3.0f * scaleMap, { COL_FORGE.r, COL_FORGE.g, COL_FORGE.b, alphaHalo });
            }

            Color hexFill = { 0x23, 0x1d, 0x27, 255 };
            Color hexStroke = { 0x46, 0x3d, 0x4b, 255 };
            if (st == Statut::Ouvert) {
                hexFill = { 0x3b, 0x21, 0x12, 255 };
                hexStroke = COL_FORGE;
            } else if (st == Statut::Termine) {
                hexFill = { 0xd6, 0xa3, 0x35, 255 };
                hexStroke = { 0xf9, 0xe0, 0xa0, 255 };
            }

            if (isHl) {
                drawHexagonOutline(c, r + 3.0f * scaleMap, 5.0f * scaleMap, { 0xe0, 0xb8, 0x4a, 210 });
            }

            drawHexagonFilled(c, r, hexFill);
            drawHexagonOutline(c, r, (isHl ? 6.0f : 4.0f) * scaleMap, hexStroke);

            if (isSel) {
                drawHexagonOutline(c, (R + 9.0f) * scaleMap, 3.0f * scaleMap, COL_ON_RUST, true);
            }

            if (st == Statut::Ouvert) {
                std::string numStr = std::to_string(n.id);
                float fontSize = 26.0f * scaleMap;
                Vector2 dim = tailleTexte(g_fontDisplay, numStr, fontSize);
                drawText(g_fontDisplay, numStr, c.x - dim.x * 0.5f, c.y - dim.y * 0.5f,
                         fontSize, { 0xff, 0xd9, 0xa0, 255 });
            } else if (st == Statut::Termine) {
                Color chkCol = { 0x2a, 0x1c, 0x08, 255 };
                Vector2 p1 = { c.x - 13.0f * scaleMap, c.y + 1.0f * scaleMap };
                Vector2 p2 = { c.x - 4.0f * scaleMap,  c.y + 11.0f * scaleMap };
                Vector2 p3 = { c.x + 14.0f * scaleMap, c.y - 10.0f * scaleMap };
                DrawLineEx(p1, p2, 6.5f * scaleMap, chkCol);
                DrawLineEx(p2, p3, 6.5f * scaleMap, chkCol);
            } else {
                Color lockCol = { 0x8c, 0x81, 0x91, 255 };
                DrawRing({ c.x, c.y - 3.0f * scaleMap }, 4.5f * scaleMap, 7.5f * scaleMap,
                         180.0f, 360.0f, 20, lockCol);
                DrawRectangleRec({ c.x - 10.0f * scaleMap, c.y - 3.0f * scaleMap,
                                   20.0f * scaleMap, 15.0f * scaleMap }, lockCol);
            }
        }

        int tagId = hoveredNode > 0 ? hoveredNode : selected;
        if (tagId > 0) {
            const NoeudBataille& tn = CampagneNains::parId(tagId);
            Vector2 tc = toScreen({ tn.x, tn.y });
            float fontSize = 18.0f * scaleMap;
            float tw = std::max(120.0f * scaleMap, largeurTexte(g_fontDisplay, tn.nom, fontSize) + 28.0f * scaleMap);
            float th = 34.0f * scaleMap;
            bool above = (tn.stage == 8);
            float cx = std::clamp(tc.x, mapColX + tw * 0.5f + 8.0f, mapColX + mapColW - tw * 0.5f - 8.0f);
            float cy = above ? (tc.y - 74.0f * scaleMap) : (tc.y + 76.0f * scaleMap);

            Rectangle rTag = { cx - tw * 0.5f, cy - th * 0.5f, tw, th };
            DrawRectangleRounded(rTag, 0.2f, 6, { 18, 14, 16, 240 });
            DrawRectangleRoundedLinesEx(rTag, 0.2f, 6, 1.5f, { 0x6b, 0x5a, 0x3a, 255 });

            Vector2 dim = tailleTexte(g_fontDisplay, tn.nom, fontSize);
            drawText(g_fontDisplay, tn.nom, cx - dim.x * 0.5f, cy - dim.y * 0.5f,
                     fontSize, { 0xf3, 0xe6, 0xcc, 255 });
        }

        EndScissorMode();
        DrawRectangleLinesEx(rectMapCol, 1.0f, COL_LINE);

        const NoeudBataille& nSel = CampagneNains::parId(selected);
        Statut sSel = camp.statut(nSel);
        const InfoEtape& stSel = ETAPES[nSel.stage];

        float panelH = std::min(stageH, 590.0f);
        Rectangle rPanel = { panelX, stageY, panelW, panelH };
        DrawRectangleRec(rPanel, COL_PANEL);
        DrawRectangleLinesEx(rPanel, 1.0f, COL_LINE);

        float px = panelX + 20.0f;
        float pw = panelW - 40.0f;
        float py = stageY + 20.0f;

        std::string chipTxt = "ÉTAPE " + std::to_string(nSel.stage) + " · " + stSel.nomCourt + " · " +
            (sSel == Statut::Termine ? "CONQUIS" : (sSel == Statut::Ouvert ? "DISPONIBLE" : "VERROUILLÉ"));
        Color chipCol = (sSel == Statut::Termine) ? COL_GOLD : ((sSel == Statut::Ouvert) ? COL_FORGE : COL_MUTED);
        float chipW = largeurTexte(g_fontBody, chipTxt, 12.0f) + 18.0f;
        DrawRectangleLinesEx({ px, py, chipW, 24.0f }, 1.0f, chipCol);
        drawText(g_fontBody, chipTxt, px + 9.0f, py + 6.0f, 12.0f, chipCol);
        py += 34.0f;

        std::string titreLieu = envelopper(g_fontDisplay, nSel.nom, 23.0f, pw);
        drawText(g_fontDisplay, titreLieu, px, py, 23.0f, COL_INK);
        py += tailleTexte(g_fontDisplay, titreLieu, 23.0f).y + 14.0f;

        auto drawField = [&](const std::string& label, const std::string& valeur) {
            drawText(g_fontBody, label, px, py, 12.0f, COL_MUTED);
            py += 16.0f;
            std::string emb = envelopper(g_fontBody, valeur, 17.0f, pw);
            drawText(g_fontBody, emb, px, py, 17.0f, COL_INK);
            py += tailleTexte(g_fontBody, emb, 17.0f).y + 12.0f;
        };

        drawField("BATAILLE", "Bataille n° " + std::to_string(nSel.id));
        drawField("OBJECTIF DE L'ÉTAPE", stSel.objectif);

        auto stageList = CampagneNains::noeudsEtape(nSel.stage);
        int dStage = camp.bataillesGagneesEtape(nSel.stage);
        std::string promo = CampagneNains::gradeAvant(nSel.stage) + " -> " + stSel.grade;
        if (stageList.size() > 1) {
            promo += " (" + std::to_string(dStage) + " / " + std::to_string(stageList.size()) + " batailles de l'étape)";
        }
        drawField("PROMOTION", promo);

        if (sSel == Statut::Verrouille) {
            std::string cond = (nSel.id == 25)
                ? "Briser le Siège de l'Enclume (bataille 24)."
                : "Terminer toutes les batailles de l'étape " + std::to_string(nSel.stage - 1) +
                  " (" + ETAPES[nSel.stage - 1].nomCourt + ").";
            drawField("POUR DÉBLOQUER", cond);
        }

        // Bouton principal : Livrer la bataille
        bool actEnabled = (sSel == Statut::Ouvert);
        std::string actLabel = (sSel == Statut::Termine) ? "BATAILLE GAGNÉE"
            : (sSel == Statut::Verrouille ? "VERROUILLÉ" : "LIVRER LA BATAILLE");
        Rectangle rAct = { px, py, pw, 42.0f };
        DrawRectangleRec(rAct, actEnabled ? COL_RUST : COL_LINE);
        DrawRectangleLinesEx(rAct, 1.0f, actEnabled ? COL_FORGE : COL_LINE);
        float aw = largeurTexte(g_fontBody, actLabel, 15.0f);
        drawText(g_fontBody, actLabel, rAct.x + (rAct.width - aw) * 0.5f, rAct.y + 13.0f,
                 15.0f, actEnabled ? COL_ON_RUST : COL_MUTED);
        py += 50.0f;

        if (actEnabled && click && CheckCollisionPointRec(souris, rAct)) {
            bool wasDone = camp.etapeTerminee(nSel.stage);
            camp.gagnees.insert(nSel.id);
            camp.sauver();
            batailleALancer = nSel.id;

            if (!wasDone && camp.etapeTerminee(nSel.stage)) {
                note = (nSel.stage == 8)
                    ? std::string("Le Colosse est tombé. Vous êtes ") + stSel.grade + "."
                    : std::string("Étape terminée. Vous devenez ") + stSel.grade + ". " + ETAPES[nSel.stage + 1].nom + " s'ouvre.";
                if (nSel.stage < 8) {
                    selected = CampagneNains::noeudsEtape(nSel.stage + 1).front().id;
                    scrollerVersNoeud(selected, visibleMapHInDoc);
                }
                } else {
                note = (nSel.id == 24)
                    ? "Le Siège de l'Enclume est brisé. Le Colosse des Profondeurs vous attend."
                    : "Bataille gagnée. " + std::to_string(static_cast<int>(stageList.size()) - dStage - 1) + " restante(s) dans l'étape.";
            }
        }

        // Bouton Retour : même style que Livrer la bataille, couleur ardoise/acier
        Rectangle rRetour = { px, py, pw, 42.0f };
        bool hoverRetour = CheckCollisionPointRec(souris, rRetour);
        DrawRectangleRec(rRetour, hoverRetour ? COL_RETOUR_HOVER : COL_RETOUR_FILL);
        DrawRectangleLinesEx(rRetour, 1.0f, hoverRetour ? COL_GOLD : COL_RETOUR_LINE);
        const std::string retourTxt = "RETOUR";
        float retW = largeurTexte(g_fontBody, retourTxt, 15.0f);
        drawText(g_fontBody, retourTxt, rRetour.x + (rRetour.width - retW) * 0.5f,
                 rRetour.y + 13.0f, 15.0f, COL_RETOUR_TEXT);
        py += 50.0f;

        if (click && hoverRetour) {
            batailleALancer = -1;
            break;
        }

        // Bouton secondaire : Rejouer cette bataille
        if (sSel == Statut::Termine) {
            Rectangle rUndo = { px, py, pw, 36.0f };
            DrawRectangleLinesEx(rUndo, 1.0f, COL_LINE);
            const std::string undoTxt = "REJOUER CETTE BATAILLE";
            float uw = largeurTexte(g_fontBody, undoTxt, 14.0f);
            drawText(g_fontBody, undoTxt, rUndo.x + (rUndo.width - uw) * 0.5f, rUndo.y + 11.0f, 14.0f, COL_MUTED);
            py += 44.0f;
            if (click && CheckCollisionPointRec(souris, rUndo)) {
                camp.gagnees.erase(nSel.id);
                if (nSel.id == 24) camp.gagnees.erase(25);
                camp.sauver();
                note.clear();
            }
        }
        // Note d'événement
        if (!note.empty()) {
            std::string embNote = envelopper(g_fontBody, note, 16.0f, pw);
            drawText(g_fontBody, embNote, px, py, 16.0f, COL_GOLD);
        }
        EndDrawing();
    }
    if (texMontagne.texture.id != 0) {
        UnloadRenderTexture(texMontagne);
    }
    if (g_fontsLoaded) {
        if (g_fontDisplay.texture.id != GetFontDefault().texture.id) UnloadFont(g_fontDisplay);
        if (g_fontBody.texture.id != GetFontDefault().texture.id) UnloadFont(g_fontBody);
        g_fontsLoaded = false;
    }
    return batailleALancer;
}