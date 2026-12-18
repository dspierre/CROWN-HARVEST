#include "MarcheInterface.h"
#include <algorithm>
#include <cmath>

namespace {
int ToInt(float v) {
    return static_cast<int>(std::round(v));
}

Color WithAlpha(Color c, unsigned char a) {
    return Color{ c.r, c.g, c.b, a };
}

Color ShiftColor(Color c, int delta) {
    return Color{
        static_cast<unsigned char>(std::clamp(static_cast<int>(c.r) + delta, 0, 255)),
        static_cast<unsigned char>(std::clamp(static_cast<int>(c.g) + delta, 0, 255)),
        static_cast<unsigned char>(std::clamp(static_cast<int>(c.b) + delta, 0, 255)),
        c.a
    };
}

void DrawCarteVitree(
    Rectangle rect,
    Color fill,
    Color border,
    float roundness = 0.22f,
    float borderThick = 1.4f,
    bool survole = false
) {
    const Rectangle r = survole
        ? Rectangle{ rect.x, rect.y - 2.0f, rect.width, rect.height }
        : rect;

    // Ombre portée douce
    DrawRectangleRounded(
        { r.x + 1.0f, r.y + 4.0f, r.width, r.height },
        roundness,
        12,
        Color{ 7, 11, 20, 110 }
    );

    // Corps de carte
    DrawRectangleRounded(r, roundness, 12, fill);

    // Reflet haut subtil (effet verre / métal poli)
    if (r.height > 12.0f && r.width > 24.0f) {
        DrawRectangleRounded(
            { r.x + 10.0f, r.y + 2.0f, r.width - 20.0f, 2.5f },
            0.5f,
            6,
            WithAlpha(ShiftColor(fill, 68), 145)
        );
    }

    // Bordure
    DrawRectangleRoundedLinesEx(r, roundness, 12, borderThick, border);
}

void DrawIllustrationMateriau(Rectangle bounds, MarcheMateriau mat) {
    const float x = bounds.x;
    const float y = bounds.y;
    const float w = bounds.width;
    const float h = bounds.height;

    if (mat == MarcheMateriau::BOIS) {
        DrawRectangleRounded({ x + w * 0.06f, y + h * 0.54f, w * 0.76f, h * 0.34f }, 0.35f, 8, Color{ 156, 88, 32, 255 });
        DrawLine(ToInt(x + w * 0.14f), ToInt(y + h * 0.70f), ToInt(x + w * 0.70f), ToInt(y + h * 0.70f), Color{ 104, 54, 16, 255 });
        DrawEllipse(ToInt(x + w * 0.78f), ToInt(y + h * 0.71f), w * 0.13f, h * 0.18f, Color{ 246, 200, 140, 255 });
        DrawEllipseLines(ToInt(x + w * 0.78f), ToInt(y + h * 0.71f), w * 0.13f, h * 0.18f, Color{ 104, 54, 16, 255 });

        DrawRectangleRounded({ x + w * 0.14f, y + h * 0.15f, w * 0.76f, h * 0.36f }, 0.35f, 8, Color{ 222, 138, 58, 255 });
        DrawLine(ToInt(x + w * 0.22f), ToInt(y + h * 0.30f), ToInt(x + w * 0.78f), ToInt(y + h * 0.30f), Color{ 252, 194, 126, 255 });
        DrawEllipse(ToInt(x + w * 0.85f), ToInt(y + h * 0.33f), w * 0.13f, h * 0.19f, Color{ 255, 220, 168, 255 });
        DrawEllipseLines(ToInt(x + w * 0.85f), ToInt(y + h * 0.33f), w * 0.13f, h * 0.19f, Color{ 120, 64, 20, 255 });
        DrawCircleV({ x + w * 0.85f, y + h * 0.33f }, std::max(2.0f, h * 0.06f), Color{ 176, 110, 48, 255 });
    } else if (mat == MarcheMateriau::PIERRE) {
        const Vector2 topL  = { x + w * 0.18f, y + h * 0.24f };
        const Vector2 topR  = { x + w * 0.64f, y + h * 0.12f };
        const Vector2 right = { x + w * 0.92f, y + h * 0.50f };
        const Vector2 botR  = { x + w * 0.68f, y + h * 0.88f };
        const Vector2 botL  = { x + w * 0.16f, y + h * 0.82f };
        const Vector2 left  = { x + w * 0.08f, y + h * 0.50f };
        const Vector2 hub   = { x + w * 0.52f, y + h * 0.50f };

        DrawTriangle(hub, topL, topR, Color{ 234, 244, 255, 255 });
        DrawTriangle(hub, topR, right, Color{ 196, 214, 238, 255 });
        DrawTriangle(hub, right, botR, Color{ 136, 156, 184, 255 });
        DrawTriangle(hub, botR, botL, Color{ 112, 130, 158, 255 });
        DrawTriangle(hub, botL, left, Color{ 152, 172, 198, 255 });
        DrawTriangle(hub, left, topL, Color{ 188, 206, 230, 255 });

        DrawLineV(topL, topR, WHITE);
        DrawLineV(topR, right, Color{ 244, 250, 255, 255 });
        DrawCircleV({ x + w * 0.42f, y + h * 0.34f }, std::max(1.8f, h * 0.05f), WHITE);
    } else {
        DrawEllipse(ToInt(x + w * 0.42f), ToInt(y + h * 0.58f), w * 0.36f, h * 0.28f, Color{ 236, 170, 72, 255 });
        DrawEllipse(ToInt(x + w * 0.42f), ToInt(y + h * 0.50f), w * 0.33f, h * 0.20f, Color{ 255, 212, 122, 255 });
        DrawEllipseLines(ToInt(x + w * 0.42f), ToInt(y + h * 0.58f), w * 0.36f, h * 0.28f, Color{ 150, 92, 24, 255 });

        DrawLine(ToInt(x + w * 0.28f), ToInt(y + h * 0.42f), ToInt(x + w * 0.46f), ToInt(y + h * 0.62f), Color{ 178, 114, 34, 255 });
        DrawLine(ToInt(x + w * 0.42f), ToInt(y + h * 0.38f), ToInt(x + w * 0.60f), ToInt(y + h * 0.58f), Color{ 178, 114, 34, 255 });

        DrawCircleV({ x + w * 0.76f, y + h * 0.70f }, std::max(3.5f, h * 0.16f), Color{ 226, 74, 108, 255 });
        DrawCircleV({ x + w * 0.88f, y + h * 0.56f }, std::max(3.0f, h * 0.14f), Color{ 248, 110, 138, 255 });
        DrawCircleV({ x + w * 0.72f, y + h * 0.34f }, std::max(3.0f, h * 0.13f), Color{ 122, 244, 158, 255 });
    }
}
} // namespace

MarcheInterface::MarcheInterface(int screenWidth, int screenHeight)
    : screenWidth_(screenWidth), screenHeight_(screenHeight) {}

void MarcheInterface::SetScreenSize(int screenWidth, int screenHeight) {
    screenWidth_ = screenWidth;
    screenHeight_ = screenHeight;
}

Color MarcheInterface::CouleurMateriau(MarcheMateriau mat) {
    switch (mat) {
        case MarcheMateriau::BOIS:       return Color{ 246, 180, 102, 255 };
        case MarcheMateriau::PIERRE:     return Color{ 212, 228, 248, 255 };
        case MarcheMateriau::NOURRITURE: return Color{ 132, 246, 168, 255 };
        default:                         return LIGHTGRAY;
    }
}

const char* MarcheInterface::NomMateriau(MarcheMateriau mat) {
    switch (mat) {
        case MarcheMateriau::BOIS:       return "Bois";
        case MarcheMateriau::PIERRE:     return "Pierre";
        case MarcheMateriau::NOURRITURE: return "Nourriture";
        default:                         return "Bois";
    }
}

MarcheRects MarcheInterface::CalculerRects() const {
    constexpr float w = 712.0f;
    constexpr float h = 582.0f;
    const float x = (static_cast<float>(screenWidth_) - w) * 0.5f;
    const float y = (static_cast<float>(screenHeight_) - h) * 0.5f;

    constexpr float pad = 24.0f;
    constexpr float gap = 12.0f;
    const float colW = (w - pad * 2.0f - gap * 2.0f) / 3.0f;
    const float actW = (w - pad * 2.0f - 14.0f) * 0.5f;

    MarcheRects r{};
    r.panneau = { x, y, w, h };
    r.boutonFermer = { x + w - 56.0f, y + 20.0f, 34.0f, 34.0f };

    r.cibleBois       = { x + pad,                     y + 200.0f, colW, 44.0f };
    r.ciblePierre     = { x + pad + colW + gap,          y + 200.0f, colW, 44.0f };
    r.cibleNourriture = { x + pad + (colW + gap) * 2.0f, y + 200.0f, colW, 44.0f };

    r.qte1  = { x + pad,                     y + 278.0f, colW, 38.0f };
    r.qte10 = { x + pad + colW + gap,          y + 278.0f, colW, 38.0f };
    r.qte50 = { x + pad + (colW + gap) * 2.0f, y + 278.0f, colW, 38.0f };

    r.modeOr  = { x + pad,                     y + 352.0f, colW, 38.0f };
    r.modeX3  = { x + pad + colW + gap,          y + 352.0f, colW, 38.0f };
    r.modeX10 = { x + pad + (colW + gap) * 2.0f, y + 352.0f, colW, 38.0f };

    r.sourceBois       = { x + pad,                     y + 396.0f, colW, 28.0f };
    r.sourcePierre     = { x + pad + colW + gap,          y + 396.0f, colW, 28.0f };
    r.sourceNourriture = { x + pad + (colW + gap) * 2.0f, y + 396.0f, colW, 28.0f };

    r.boutonAcheter = { x + pad,                y + 504.0f, actW, 56.0f };
    r.boutonVendre  = { x + pad + actW + 14.0f, y + 504.0f, actW, 56.0f };

    return r;
}

void MarcheInterface::DessinerBandeauRessources(const Rectangle& panneau, const MarcheEtatAffichage& etat) const {
    constexpr float gap = 12.0f;
    const float cardW = (panneau.width - 48.0f - gap * 3.0f) / 4.0f;
    const float cardY = panneau.y + 84.0f;
    const int maxRef = std::max({ 100, etat.orStock, etat.boisStock, etat.pierreStock, etat.nourritureStock });

    const struct {
        const char* nom;
        int val;
        Color col;
        bool estOr;
        MarcheMateriau mat;
    } cartes[4] = {
        { "Or",         etat.orStock,         Color{ 255, 224, 118, 255 }, true,  MarcheMateriau::BOIS       },
        { "Bois",       etat.boisStock,       CouleurMateriau(MarcheMateriau::BOIS),       false, MarcheMateriau::BOIS       },
        { "Pierre",     etat.pierreStock,     CouleurMateriau(MarcheMateriau::PIERRE),     false, MarcheMateriau::PIERRE     },
        { "Nourriture", etat.nourritureStock, CouleurMateriau(MarcheMateriau::NOURRITURE), false, MarcheMateriau::NOURRITURE }
    };

    for (int i = 0; i < 4; ++i) {
        const Rectangle cRect = {
            panneau.x + 24.0f + static_cast<float>(i) * (cardW + gap),
            cardY,
            cardW,
            78.0f
        };
        const bool isCible = !cartes[i].estOr && cartes[i].mat == etat.materiauCible;
        const Color fill = isCible ? Color{ 62, 84, 126, 252 } : Color{ 38, 49, 70, 248 };
        const Color bord = isCible ? Color{ 255, 224, 118, 255 } : Color{ 96, 116, 152, 215 };

        DrawCarteVitree(cRect, fill, bord, 0.22f, isCible ? 2.0f : 1.3f, false);

        if (cartes[i].estOr) {
            DrawCircleV({ cRect.x + 22.0f, cRect.y + 21.0f }, 8.5f, Color{ 255, 224, 118, 255 });
            DrawCircleLines(ToInt(cRect.x + 22.0f), ToInt(cRect.y + 21.0f), 8.5f, WHITE);
            DrawCircleV({ cRect.x + 22.0f, cRect.y + 21.0f }, 3.5f, Color{ 196, 142, 34, 255 });
        } else {
            DrawIllustrationMateriau({ cRect.x + 11.0f, cRect.y + 10.0f, 22.0f, 22.0f }, cartes[i].mat);
        }

        DrawText(cartes[i].nom, ToInt(cRect.x) + 38, ToInt(cRect.y) + 13, 14, Color{ 236, 242, 252, 255 });
        DrawText(TextFormat("%d", cartes[i].val), ToInt(cRect.x) + 16, ToInt(cRect.y) + 35, 22, cartes[i].col);

        const Rectangle jaugeBg = { cRect.x + 14.0f, cRect.y + 65.0f, cRect.width - 28.0f, 4.0f };
        DrawRectangleRounded(jaugeBg, 0.5f, 4, Color{ 18, 25, 38, 235 });
        const float ratio = std::clamp(static_cast<float>(cartes[i].val) / static_cast<float>(maxRef), 0.05f, 1.0f);
        DrawRectangleRounded({ jaugeBg.x, jaugeBg.y, jaugeBg.width * ratio, jaugeBg.height }, 0.5f, 4, cartes[i].col);
    }
}
void MarcheInterface::DessinerBoutonOption(
    Rectangle rect,
    const char* texte,
    bool actif,
    bool survole,
    Color accent
) const {
    const Color fill = actif
        ? Color{ 62, 84, 126, 252 }
        : (survole ? Color{ 52, 68, 98, 250 } : Color{ 38, 49, 70, 248 });
    const Color bord = actif
        ? Color{ 255, 224, 118, 255 }
        : (survole ? accent : Color{ 96, 116, 152, 215 });

    DrawCarteVitree(rect, fill, bord, 0.24f, actif ? 2.0f : 1.3f, survole);

    const Rectangle r = survole
        ? Rectangle{ rect.x, rect.y - 2.0f, rect.width, rect.height }
        : rect;

    if (actif) {
        DrawRectangleRounded(
            { r.x + 12.0f, r.y + r.height - 4.0f, r.width - 24.0f, 2.5f },
            0.5f,
            4,
            accent
        );
    }

    const int tw = MeasureText(texte, 14);
    const int tx = ToInt(r.x + (r.width - static_cast<float>(tw)) * 0.5f);
    const int ty = ToInt(r.y + (r.height - 14.0f) * 0.5f);
    DrawText(texte, tx, ty, 14, actif ? WHITE : Color{ 232, 240, 252, 255 });
}

void MarcheInterface::DessinerBoutonAction(
    Rectangle rect,
    const char* texte,
    const char* sousTitre,
    bool survole,
    Color couleurFond,
    Color bordure
) const {
    const Rectangle r = survole
        ? Rectangle{ rect.x, rect.y - 2.0f, rect.width, rect.height }
        : rect;

    DrawRectangleRounded(
        { r.x + 1.0f, r.y + 5.0f, r.width, r.height },
        0.22f,
        12,
        Color{ 7, 11, 20, 145 }
    );

    const Color topCol = survole ? ShiftColor(couleurFond, 26) : couleurFond;
    const Color botCol = ShiftColor(topCol, -42);
    DrawRectangleGradientV(ToInt(r.x), ToInt(r.y), ToInt(r.width), ToInt(r.height), topCol, botCol);
    DrawRectangleRoundedLinesEx(r, 0.22f, 12, survole ? 2.2f : 1.6f, survole ? WHITE : bordure);

    if (r.width > 24.0f) {
        DrawRectangleRounded(
            { r.x + 12.0f, r.y + 2.0f, r.width - 24.0f, 2.5f },
            0.5f,
            6,
            Color{ 255, 255, 255, 115 }
        );
    }

    DrawText(texte, ToInt(r.x) + 18, ToInt(r.y) + 11, 17, WHITE);
    DrawText(sousTitre, ToInt(r.x) + 18, ToInt(r.y) + 33, 13, Color{ 246, 252, 255, 245 });
}

void MarcheInterface::Dessiner(Vector2 souris, const MarcheEtatAffichage& etat) const {
    if (!etat.ouvert) {
        return;
    }

    const MarcheRects r = CalculerRects();
    const int px = ToInt(r.panneau.x);
    const int py = ToInt(r.panneau.y);
    const int pw = ToInt(r.panneau.width);
    const int ph = ToInt(r.panneau.height);

    // Voile sombre derrière le marché
    DrawRectangle(0, 0, screenWidth_, screenHeight_, Color{ 10, 15, 26, 145 });

    // Ombre et panneau principal
    DrawRectangleRounded(
        { r.panneau.x + 6.0f, r.panneau.y + 10.0f, r.panneau.width, r.panneau.height },
        0.045f,
        16,
        Color{ 6, 10, 18, 150 }
    );
    DrawRectangleGradientV(px, py, pw, ph, Color{ 44, 56, 78, 254 }, Color{ 28, 37, 54, 255 });
    DrawRectangleRoundedLinesEx(r.panneau, 0.045f, 16, 2.2f, Color{ 255, 224, 118, 255 });
    DrawRectangleRounded(
        { r.panneau.x + 18.0f, r.panneau.y + 2.0f, r.panneau.width - 36.0f, 2.5f },
        0.5f,
        6,
        Color{ 255, 236, 168, 120 }
    );

    // Médaillon et titre
    const Rectangle med = { r.panneau.x + 24.0f, r.panneau.y + 20.0f, 44.0f, 44.0f };
    DrawRectangleGradientV(ToInt(med.x), ToInt(med.y), ToInt(med.width), ToInt(med.height), Color{ 255, 226, 122, 255 }, Color{ 208, 148, 38, 255 });
    DrawRectangleRoundedLinesEx(med, 0.28f, 10, 1.6f, WHITE);
    DrawCircleV({ med.x + 22.0f, med.y + 22.0f }, 9.0f, Color{ 46, 34, 12, 225 });
    DrawCircleV({ med.x + 22.0f, med.y + 22.0f }, 4.0f, Color{ 255, 230, 136, 255 });

    DrawText("Marche Royal", px + 80, py + 19, 24, Color{ 255, 226, 122, 255 });
    DrawText("Comptoir d'or et de troc • Lots & multiplicateurs", px + 80, py + 46, 13, Color{ 196, 210, 234, 255 });

    const bool hoverClose = CheckCollisionPointRec(souris, r.boutonFermer);
    DrawCarteVitree(
        r.boutonFermer,
        hoverClose ? Color{ 218, 72, 84, 255 } : Color{ 74, 52, 66, 245 },
        hoverClose ? WHITE : Color{ 212, 128, 142, 225 },
        0.28f,
        1.5f,
        hoverClose
    );
    DrawText("X", ToInt(r.boutonFermer.x) + 12, ToInt(r.boutonFermer.y) + 9, 16, WHITE);

    DessinerBandeauRessources(r.panneau, etat);

    // Section 1 : Ressource visée
    DrawText("RESSOURCE VISEE", px + 24, py + 180, 11, Color{ 178, 196, 224, 255 });
    const struct {
        Rectangle rect;
        MarcheMateriau mat;
    } cibles[3] = {
        { r.cibleBois,       MarcheMateriau::BOIS       },
        { r.ciblePierre,     MarcheMateriau::PIERRE     },
        { r.cibleNourriture, MarcheMateriau::NOURRITURE }
    };
    for (const auto& c : cibles) {
        const bool actif = (etat.materiauCible == c.mat);
        const bool survole = CheckCollisionPointRec(souris, c.rect);
        DessinerBoutonOption(c.rect, "", actif, survole, CouleurMateriau(c.mat));
        const float yOff = survole ? -2.0f : 0.0f;
        DrawIllustrationMateriau({ c.rect.x + 12.0f, c.rect.y + yOff + 8.0f, 28.0f, 28.0f }, c.mat);
        DrawText(NomMateriau(c.mat), ToInt(c.rect.x) + 48, ToInt(c.rect.y + yOff) + 14, 15, WHITE);
    }

    // Section 2 : Quantité
    DrawText("QUANTITE", px + 24, py + 258, 11, Color{ 178, 196, 224, 255 });
    DessinerBoutonOption(r.qte1,  "Lot x1",  etat.quantite == 1,  CheckCollisionPointRec(souris, r.qte1),  Color{ 148, 228, 255, 255 });
    DessinerBoutonOption(r.qte10, "Lot x10", etat.quantite == 10, CheckCollisionPointRec(souris, r.qte10), Color{ 148, 228, 255, 255 });
    DessinerBoutonOption(r.qte50, "Lot x50", etat.quantite == 50, CheckCollisionPointRec(souris, r.qte50), Color{ 148, 228, 255, 255 });

    // Section 3 : Paiement + Source en mode troc
    DrawText("PAIEMENT", px + 24, py + 332, 11, Color{ 178, 196, 224, 255 });
    DessinerBoutonOption(r.modeOr,  "Or",            etat.modePaiement == MarcheModePaiement::OR,           CheckCollisionPointRec(souris, r.modeOr),  Color{ 255, 224, 118, 255 });
    DessinerBoutonOption(r.modeX3,  "Materiaux x3",  etat.modePaiement == MarcheModePaiement::MATERIAUX_X3,   CheckCollisionPointRec(souris, r.modeX3),  Color{ 255, 184, 96, 255 });
    DessinerBoutonOption(r.modeX10, "Materiaux x10", etat.modePaiement == MarcheModePaiement::MATERIAUX_X10,  CheckCollisionPointRec(souris, r.modeX10), Color{ 255, 128, 128, 255 });

    if (etat.modePaiement != MarcheModePaiement::OR) {
        const struct {
            Rectangle rect;
            MarcheMateriau mat;
        } sources[3] = {
            { r.sourceBois,       MarcheMateriau::BOIS       },
            { r.sourcePierre,     MarcheMateriau::PIERRE     },
            { r.sourceNourriture, MarcheMateriau::NOURRITURE }
        };
        for (const auto& s : sources) {
            const bool actif = (etat.materiauSource == s.mat);
            const bool survole = CheckCollisionPointRec(souris, s.rect);
            DessinerBoutonOption(s.rect, TextFormat("Source : %s", NomMateriau(s.mat)), actif, survole, CouleurMateriau(s.mat));
        }
    }

    // Cartes récapitulatives
    const float sumW = (r.panneau.width - 62.0f) * 0.5f;
    const Rectangle sumLeft  = { r.panneau.x + 24.0f,        r.panneau.y + 436.0f, sumW, 56.0f };
    const Rectangle sumRight = { r.panneau.x + 38.0f + sumW, r.panneau.y + 436.0f, sumW, 56.0f };

    DrawCarteVitree(sumLeft,  Color{ 34, 44, 64, 250 }, Color{ 92, 112, 148, 210 }, 0.22f, 1.3f, false);
    DrawCarteVitree(sumRight, Color{ 34, 44, 64, 250 }, Color{ 92, 112, 148, 210 }, 0.22f, 1.3f, false);

    if (etat.modePaiement == MarcheModePaiement::OR) {
        DrawText("ACHAT", ToInt(sumLeft.x) + 16, ToInt(sumLeft.y) + 9, 11, Color{ 178, 196, 224, 255 });
        DrawText(TextFormat("%d Or", etat.coutAchatOr), ToInt(sumLeft.x) + 16, ToInt(sumLeft.y) + 26, 20, Color{ 255, 224, 118, 255 });

        DrawText("VENTE", ToInt(sumRight.x) + 16, ToInt(sumRight.y) + 9, 11, Color{ 178, 196, 224, 255 });
        DrawText(TextFormat("+%d Or", etat.gainVenteOr), ToInt(sumRight.x) + 16, ToInt(sumRight.y) + 26, 20, Color{ 132, 246, 168, 255 });
    } else {
        DrawText("COUT TROC", ToInt(sumLeft.x) + 16, ToInt(sumLeft.y) + 9, 11, Color{ 178, 196, 224, 255 });
        DrawText(TextFormat("%d %s", etat.coutMateriaux, NomMateriau(etat.materiauSource)), ToInt(sumLeft.x) + 16, ToInt(sumLeft.y) + 27, 18, Color{ 255, 224, 118, 255 });

        DrawText("RECU", ToInt(sumRight.x) + 16, ToInt(sumRight.y) + 9, 11, Color{ 178, 196, 224, 255 });
        DrawText(TextFormat("+%d %s", etat.quantite, NomMateriau(etat.materiauCible)), ToInt(sumRight.x) + 16, ToInt(sumRight.y) + 27, 18, Color{ 132, 246, 168, 255 });
    }

    // Boutons d'action
    const bool estOr = (etat.modePaiement == MarcheModePaiement::OR);
    DessinerBoutonAction(
        r.boutonAcheter,
        estOr ? "ACHETER" : "ECHANGER",
        estOr ? TextFormat("Cout : %d Or", etat.coutAchatOr) : TextFormat("Cout : %d %s", etat.coutMateriaux, NomMateriau(etat.materiauSource)),
        CheckCollisionPointRec(souris, r.boutonAcheter),
        Color{ 72, 196, 122, 255 },
        Color{ 176, 252, 204, 255 }
    );

    DessinerBoutonAction(
        r.boutonVendre,
        estOr ? "VENDRE" : "TROQUER",
        estOr ? TextFormat("Gain : +%d Or", etat.gainVenteOr) : TextFormat("Vers %s", NomMateriau(etat.materiauSource)),
        CheckCollisionPointRec(souris, r.boutonVendre),
        Color{ 232, 166, 52, 255 },
        Color{ 255, 230, 140, 255 }
    );

    if (!etat.messageStatut.empty()) {
        DrawText(etat.messageStatut.c_str(), px + 24, py + ph - 16, 12, Color{ 255, 226, 122, 255 });
    }
}