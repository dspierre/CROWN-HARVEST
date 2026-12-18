//
// Created by pmboulnois on 01/12/2026.
//
//
// Carte de campagne du Chaos — 25 batailles
//
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>
#include "raylib.h"

namespace {

struct NoeudBatailleChaos {
    int id = 1;
    const char* nom = "";
    float relX = 0.5f;
    float relY = 0.5f;
    int rang = 1;
    bool estFinal = false;
};

std::string TrouverCheminCarteChaos() {
    const char* chemins[] = {
        "asset/carte/carte_du_chaos.png",
        "../asset/carte/carte_du_chaos.png",
        "../../asset/carte/carte_du_chaos.png",
        "carte_du_chaos.jfif",
        "asset/carte_du_chaos.jfif",
        "assets/carte_du_chaos.jfif",
        "../carte_du_chaos.jfif",
        "../asset/carte_du_chaos.jfif",
        "../../asset/carte_du_chaos.jfif",
        "carte_chaos.png",
        "asset/carte_chaos.png",
        "assets/carte_chaos.png",
        "asset/chaos_map.png",
        "asset/map_chaos.png",
        "../carte_chaos.png",
        "../asset/carte_chaos.png",
        "../../asset/carte_chaos.png",
        "carte_chaos.jpg",
        "asset/carte_chaos.jpg"
    };

    for (const char* chemin : chemins) {
        if (FileExists(chemin)) {
            return chemin;
        }
    }
    return "";
}

std::vector<NoeudBatailleChaos> CreerNoeudsChaos() {
    return {
        { 1,  "Faille de Sang",         0.165f, 0.500f, 1, false },
        { 2,  "Tour Brisee",            0.195f, 0.370f, 1, false },
        { 3,  "Autel des Os",           0.335f, 0.595f, 2, false },
        { 4,  "Cendres de Val-Vert",    0.285f, 0.720f, 2, false },
        { 5,  "Gue Ecarlate",           0.265f, 0.285f, 2, false },
        { 6,  "Bois Calcine",           0.295f, 0.195f, 3, false },
        { 7,  "Marais Putride",         0.340f, 0.365f, 3, false },
        { 8,  "Bastion de Draven",      0.425f, 0.725f, 3, false },
        { 9,  "Bastion de Fer-Noir",    0.385f, 0.280f, 3, false },
        { 10, "Forge Infernale",        0.375f, 0.440f, 4, false },
        { 11, "Forteresse des Ombres",  0.415f, 0.165f, 4, false },
        { 12, "Porte de l'Abime",       0.575f, 0.145f, 4, false },
        { 13, "Pic des Tempetes",       0.715f, 0.225f, 5, false },
        { 14, "Fosse aux Demons",       0.840f, 0.415f, 5, false },
        { 15, "Crete de Lave",          0.835f, 0.655f, 5, false },
        { 16, "Terres de Vharok",       0.235f, 0.455f, 5, false },
        { 17, "Domaine Neant",          0.745f, 0.735f, 6, false },
        { 18, "Bastion de Draven Nord", 0.505f, 0.255f, 6, false },
        { 19, "Autel du Sang",          0.465f, 0.445f, 6, false },
        { 20, "Autel de la Peste",      0.495f, 0.605f, 7, false },
        { 21, "Citadelle du Fleau",     0.645f, 0.295f, 7, false },
        { 22, "Autel de la Peste Nord", 0.525f, 0.345f, 7, false },
        { 23, "Autel du Neant",         0.665f, 0.465f, 8, false },
        { 24, "Domaine de Malakor",     0.585f, 0.715f, 8, false },
        { 25, "VALMORIN EN FLAMMES",    0.585f, 0.505f, 8, true  }
    };
}

void DessinerFondSecoursChaos(float sw, float sh, float temps) {
    DrawRectangleGradientV(
        0, 0, static_cast<int>(sw), static_cast<int>(sh),
        Color{ 34, 18, 14, 255 }, Color{ 13, 8, 8, 255 }
    );

    const float pulse = 0.85f + 0.15f * std::sin(temps * 2.2f);
    DrawCircleGradient(
        static_cast<int>(sw * 0.585f),
        static_cast<int>(sh * 0.505f),
        std::min(sw, sh) * 0.36f * pulse,
        Fade(Color{ 210, 55, 20, 255 }, 0.22f),
        Fade(Color{ 13, 8, 8, 255 }, 0.0f)
    );
    DrawCircleGradient(
        static_cast<int>(sw * 0.22f),
        static_cast<int>(sh * 0.55f),
        std::min(sw, sh) * 0.24f,
        Fade(Color{ 140, 32, 18, 255 }, 0.16f),
        Fade(Color{ 13, 8, 8, 255 }, 0.0f)
    );

    DrawRectangleLinesEx({ 14.0f, 14.0f, sw - 28.0f, sh - 28.0f }, 2.5f, Color{ 165, 65, 35, 220 });
    DrawRectangleLinesEx({ 20.0f, 20.0f, sw - 40.0f, sh - 40.0f }, 1.0f, Fade(GOLD, 0.35f));
}

} // namespace

int ExecuterCarteChaos() {
    if (!IsWindowReady()) {
        return 0;
    }

    Texture2D texCarte{};
    const std::string cheminCarte = TrouverCheminCarteChaos();
    if (!cheminCarte.empty()) {
        texCarte = LoadTexture(cheminCarte.c_str());
        if (texCarte.id != 0) {
            SetTextureFilter(texCarte, TEXTURE_FILTER_BILINEAR);
        }
    }

    const std::vector<NoeudBatailleChaos> noeuds = CreerNoeudsChaos();
    const int nbNoeuds = static_cast<int>(noeuds.size());
    int batailleSelectionnee = 1;
    int batailleSurvolee = -1;
    int resultat = 0;

    while (!WindowShouldClose()) {
        const float sw = static_cast<float>(GetScreenWidth());
        const float sh = static_cast<float>(GetScreenHeight());
        const Vector2 souris = GetMousePosition();
        const float temps = static_cast<float>(GetTime());
        const bool clicGauche = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

        const Rectangle btnLancer = { sw * 0.76f, sh * 0.85f, sw * 0.20f, 52.0f };
        const Rectangle btnRetour = { sw * 0.76f, sh * 0.85f - 62.0f, sw * 0.20f, 44.0f };
        const bool survolLancer = CheckCollisionPointRec(souris, btnLancer);
        const bool survolRetour = CheckCollisionPointRec(souris, btnRetour);

        if (IsKeyPressed(KEY_ESCAPE)) {
            resultat = -1;
            break;
        }

        if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) {
            batailleSelectionnee = (batailleSelectionnee % nbNoeuds) + 1;
        } else if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) {
            batailleSelectionnee = ((batailleSelectionnee - 2 + nbNoeuds) % nbNoeuds) + 1;
        }

        batailleSurvolee = -1;
        for (const auto& n : noeuds) {
            const Vector2 pos = { n.relX * sw, n.relY * sh };
            const float rayonClic = n.estFinal ? 24.0f : 18.0f;
            if (CheckCollisionPointCircle(souris, pos, rayonClic)) {
                batailleSurvolee = n.id;
                if (clicGauche) {
                    batailleSelectionnee = n.id;
                }
            }
        }

        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
            resultat = batailleSelectionnee;
            break;
        }

        if (clicGauche) {
            if (survolLancer) {
                resultat = batailleSelectionnee;
                break;
            }
            if (survolRetour) {
                resultat = -1;
                break;
            }
        }

        BeginDrawing();
        ClearBackground(Color{ 14, 9, 8, 255 });

        if (texCarte.id != 0) {
            const Rectangle src = {
                0.0f, 0.0f,
                static_cast<float>(texCarte.width),
                static_cast<float>(texCarte.height)
            };
            const Rectangle dst = { 0.0f, 0.0f, sw, sh };
            DrawTexturePro(texCarte, src, dst, { 0.0f, 0.0f }, 0.0f, WHITE);
        } else {
            DessinerFondSecoursChaos(sw, sh, temps);
        }

        // Liaisons discrètes entre étapes consécutives
        for (size_t i = 0; i + 1 < noeuds.size(); ++i) {
            const Vector2 p1 = { noeuds[i].relX * sw, noeuds[i].relY * sh };
            const Vector2 p2 = { noeuds[i + 1].relX * sw, noeuds[i + 1].relY * sh };
            DrawLineEx(p1, p2, 2.0f, Color{ 210, 75, 40, 120 });
        }

        const NoeudBatailleChaos* activeNoeud = &noeuds[0];

        for (const auto& n : noeuds) {
            const Vector2 pos = { n.relX * sw, n.relY * sh };
            const bool estChoisie = (n.id == batailleSelectionnee);
            const bool estSurvolee = (n.id == batailleSurvolee);
            if (estChoisie) {
                activeNoeud = &n;
            }
            const float rayon = n.estFinal ? 17.5f : 12.5f;
            const float pulsation = estChoisie ? (2.5f + std::sin(temps * 6.0f) * 2.0f) : 0.0f;

            if (estChoisie) {
                DrawCircleLines(
                    static_cast<int>(pos.x),
                    static_cast<int>(pos.y),
                    rayon + 5.0f + pulsation,
                    Color{ 255, 195, 55, 240 }
                );
            }

            const Color fondCercle = n.estFinal
                ? Color{ 205, 38, 24, 245 }
                : (estChoisie ? Color{ 225, 85, 28, 245 } : Color{ 42, 20, 16, 230 });
            const Color bordCercle = estChoisie
                ? GOLD
                : (estSurvolee ? ORANGE : Color{ 215, 105, 70, 220 });

            DrawCircleV(pos, rayon, fondCercle);
            DrawCircleLines(static_cast<int>(pos.x), static_cast<int>(pos.y), rayon, bordCercle);

            const char* numText = TextFormat("%d", n.id);
            const int fontSize = n.estFinal ? 15 : 13;
            const int tw = MeasureText(numText, fontSize);
            DrawText(
                numText,
                static_cast<int>(pos.x) - tw / 2,
                static_cast<int>(pos.y) - fontSize / 2,
                fontSize,
                WHITE
            );

            if (estChoisie || estSurvolee || n.estFinal) {
                const int labelSize = 15;
                const int lw = MeasureText(n.nom, labelSize);
                const int lx = static_cast<int>(pos.x) - lw / 2;
                const int ly = static_cast<int>(pos.y) + static_cast<int>(rayon) + 5;
                DrawRectangle(lx - 6, ly - 2, lw + 12, labelSize + 4, Color{ 16, 10, 9, 225 });
                DrawRectangleLines(lx - 6, ly - 2, lw + 12, labelSize + 4, estChoisie ? GOLD : Color{ 140, 60, 40, 200 });
                DrawText(n.nom, lx, ly, labelSize, estChoisie ? GOLD : RAYWHITE);
            }
        }

        // Panneau d'information de la bataille sélectionnée (haut gauche)
        const Rectangle infoBox = { 24.0f, 28.0f, 380.0f, 108.0f };
        DrawRectangleRounded(infoBox, 0.14f, 6, Color{ 20, 12, 10, 232 });
        DrawRectangleRoundedLinesEx(infoBox, 0.14f, 6, 2.0f, GOLD);
        DrawText(
            TextFormat("Bataille #%d — Rang %d / 8", activeNoeud->id, activeNoeud->rang),
            38, 38, 18, GOLD
        );
        DrawText(activeNoeud->nom, 38, 65, 20, RAYWHITE);
        DrawText(
            "Clic ou Fleches : Choisir | Entree : Lancer",
            38, 100, 15, Color{ 225, 190, 170, 255 }
        );

        // Bouton Retour au choix du peuple
        DrawRectangleRounded(btnRetour, 0.18f, 6, survolRetour ? Color{ 95, 32, 26, 245 } : Color{ 40, 18, 16, 230 });
        DrawRectangleRoundedLinesEx(btnRetour, 0.18f, 6, 2.0f, survolRetour ? GOLD : Color{ 200, 90, 65, 255 });
        const char* txtRetour = "Changer de Peuple (Echap)";
        const int trw = MeasureText(txtRetour, 16);
        DrawText(
            txtRetour,
            static_cast<int>(btnRetour.x + (btnRetour.width - static_cast<float>(trw)) * 0.5f),
            static_cast<int>(btnRetour.y + (btnRetour.height - 16.0f) * 0.5f),
            16,
            RAYWHITE
        );

        // Bouton Lancer la bataille
        DrawRectangleRounded(btnLancer, 0.18f, 6, survolLancer ? Color{ 215, 58, 30, 255 } : Color{ 155, 32, 22, 245 });
        DrawRectangleRoundedLinesEx(btnLancer, 0.18f, 6, 2.5f, GOLD);
        const char* txtLancer = "Engager la Bataille";
        const int tlw = MeasureText(txtLancer, 18);
        DrawText(
            txtLancer,
            static_cast<int>(btnLancer.x + (btnLancer.width - static_cast<float>(tlw)) * 0.5f),
            static_cast<int>(btnLancer.y + (btnLancer.height - 18.0f) * 0.5f),
            18,
            WHITE
        );

        EndDrawing();
    }

    if (IsWindowReady() && texCarte.id != 0) {
        UnloadTexture(texCarte);
        texCarte = {};
    }

    if (resultat == 0 && WindowShouldClose()) {
        return 0;
    }
    return resultat;
}