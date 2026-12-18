//
// Created by pmboulnois on 05/12/2026.
//
#include "ChaosInvocationController.h"

#include <algorithm>
#include <cmath>
#include <string>
namespace {
int ToInt(float v) {
    return static_cast<int>(std::lround(v));
}
void DrawCenteredText(const char* text, float centerX, float y, int fontSize, Color color) {
    const int w = MeasureText(text, fontSize);
    DrawText(text, ToInt(centerX - static_cast<float>(w) * 0.5f), ToInt(y), fontSize, color);
}
void DrawDemonEmblem(std::size_t index, Vector2 center, float size, Color accent) {
    const float r = size * 0.45f;
    switch (index % 9) {
        case 0: {
            DrawCircleV(Vector2{ center.x, center.y + r * 0.25f }, r * 0.48f, accent);
            DrawLineEx(Vector2{ center.x - r * 0.35f, center.y + r * 0.1f },
                       Vector2{ center.x - r * 0.85f, center.y - r * 0.75f }, 4.5f, accent);
            DrawLineEx(Vector2{ center.x + r * 0.35f, center.y + r * 0.1f },
                       Vector2{ center.x + r * 0.85f, center.y - r * 0.75f }, 4.5f, accent);
            DrawLineEx(Vector2{ center.x - r * 0.85f, center.y - r * 0.75f },
                       Vector2{ center.x - r * 0.55f, center.y - r * 0.95f }, 4.0f, accent);
            DrawLineEx(Vector2{ center.x + r * 0.85f, center.y - r * 0.75f },
                       Vector2{ center.x + r * 0.55f, center.y - r * 0.95f }, 4.0f, accent);
            break;
        }
        case 1: {
            DrawCircleV(center, r * 0.82f, accent);
            DrawCircleV(Vector2{ center.x + r * 0.36f, center.y - r * 0.12f }, r * 0.72f, Color{ 22, 16, 26, 255 });
            DrawCircleV(Vector2{ center.x + r * 0.48f, center.y }, r * 0.22f, accent);
            break;
        }
        case 2: {
            const float w = r * 1.45f;
            const float h = r * 0.95f;
            const float x0 = center.x - w * 0.5f;
            const float y0 = center.y + h * 0.45f;
            DrawLineEx(Vector2{ x0, y0 }, Vector2{ x0 + w, y0 }, 4.0f, accent);
            DrawLineEx(Vector2{ x0, y0 }, Vector2{ x0, y0 - h * 0.7f }, 3.5f, accent);
            DrawLineEx(Vector2{ x0, y0 - h * 0.7f }, Vector2{ x0 + w * 0.25f, y0 - h * 0.25f }, 3.5f, accent);
            DrawLineEx(Vector2{ x0 + w * 0.25f, y0 - h * 0.25f }, Vector2{ x0 + w * 0.5f, y0 - h * 0.95f }, 3.5f, accent);
            DrawLineEx(Vector2{ x0 + w * 0.5f, y0 - h * 0.95f }, Vector2{ x0 + w * 0.75f, y0 - h * 0.25f }, 3.5f, accent);
            DrawLineEx(Vector2{ x0 + w * 0.75f, y0 - h * 0.25f }, Vector2{ x0 + w, y0 - h * 0.7f }, 3.5f, accent);
            DrawLineEx(Vector2{ x0 + w, y0 - h * 0.7f }, Vector2{ x0 + w, y0 }, 3.5f, accent);
            break;
        }
        case 3: {
            const float d = r * 0.44f;
            DrawCircleV(Vector2{ center.x, center.y - d }, d * 0.85f, accent);
            DrawCircleV(Vector2{ center.x - d, center.y + d * 0.45f }, d * 0.85f, accent);
            DrawCircleV(Vector2{ center.x + d, center.y + d * 0.45f }, d * 0.85f, accent);
            DrawLineEx(Vector2{ center.x, center.y + d * 0.3f }, Vector2{ center.x, center.y + r * 0.95f }, 3.5f, accent);
            break;
        }
        case 4: {
            DrawCircleV(Vector2{ center.x, center.y + r * 0.2f }, r * 0.52f, accent);
            DrawLineEx(Vector2{ center.x - r * 0.42f, center.y + r * 0.05f },
                       Vector2{ center.x - r * 0.88f, center.y - r * 0.55f }, 5.0f, accent);
            DrawLineEx(Vector2{ center.x + r * 0.42f, center.y + r * 0.05f },
                       Vector2{ center.x + r * 0.88f, center.y - r * 0.55f }, 5.0f, accent);
            break;
        }
        case 5: {
            DrawCircleV(center, r * 0.82f, accent);
            DrawCircleV(Vector2{ center.x + r * 0.32f, center.y + r * 0.28f }, r * 0.75f, Color{ 16, 22, 34, 255 });
            break;
        }
        case 6: {
            DrawCircleV(Vector2{ center.x, center.y + r * 0.25f }, r * 0.68f, accent);
            DrawTriangle(
                Vector2{ center.x, center.y - r * 0.95f },
                Vector2{ center.x - r * 0.65f, center.y + r * 0.25f },
                Vector2{ center.x + r * 0.65f, center.y + r * 0.25f },
                accent
            );
            break;
        }
        case 7: {
            DrawLineEx(Vector2{ center.x, center.y - r * 0.92f },
                       Vector2{ center.x, center.y + r * 0.92f }, 5.0f, accent);
            DrawLineEx(Vector2{ center.x - r * 0.58f, center.y - r * 0.22f },
                       Vector2{ center.x + r * 0.58f, center.y - r * 0.22f }, 4.5f, accent);
            break;
        }
        default: {
            DrawCenteredText("S", center.x, center.y - r * 0.72f, std::max(18, ToInt(size * 0.82f)), accent);
            break;
        }
    }
}

void DrawInvocationTerrainPreview(Rectangle box, std::size_t selectedIndex, Color accent, float pulse) {
    DrawRectangleRounded(box, 0.05f, 6, Color{ 14, 12, 18, 255 });
    DrawRectangleRoundedLinesEx(box, 0.05f, 6, 1.2f, Color{ 62, 56, 72, 255 });

    const float gridTop = box.y + box.height * 0.22f;
    const float gridBottom = box.y + box.height * 0.84f;
    const float leftTop = box.x + box.width * 0.22f;
    const float rightTop = box.x + box.width * 0.78f;
    const float leftBot = box.x + box.width * 0.06f;
    const float rightBot = box.x + box.width * 0.94f;

    const int rows = 4;
    const int cols = 5;
    for (int r = 0; r <= rows; ++r) {
        const float t = static_cast<float>(r) / static_cast<float>(rows);
        const float y = gridTop + (gridBottom - gridTop) * t;
        const float xA = leftTop + (leftBot - leftTop) * t;
        const float xB = rightTop + (rightBot - rightTop) * t;
        DrawLineEx(Vector2{ xA, y }, Vector2{ xB, y }, 1.0f, Color{ 44, 40, 54, 255 });
    }
    for (int c = 0; c <= cols; ++c) {
        const float u = static_cast<float>(c) / static_cast<float>(cols);
        const float xT = leftTop + (rightTop - leftTop) * u;
        const float xB = leftBot + (rightBot - leftBot) * u;
        DrawLineEx(Vector2{ xT, gridTop }, Vector2{ xB, gridBottom }, 1.0f, Color{ 44, 40, 54, 255 });
    }

    const Vector2 target{ box.x + box.width * 0.5f, box.y + box.height * 0.52f };
    DrawEllipseLines(
        ToInt(target.x),
        ToInt(target.y + box.height * 0.14f),
        box.width * 0.19f * (0.95f + 0.06f * pulse),
        box.height * 0.08f,
        Fade(accent, 0.75f)
    );
    DrawDemonEmblem(selectedIndex, Vector2{ target.x, target.y - 4.0f }, std::min(box.width, box.height) * 0.34f, accent);
}

} // namespace

ChaosInvocationController::ChaosInvocationController(int& refFaveurs)
    : interface_(refFaveurs) {
    interface_.seuilOuverture = 180;
    interface_.rectBoutonHud = RectUI{ 1400.0f, 16.0f, 82.0f, 62.0f };
    interface_.rectBoutonInvoquer = RectUI{ 800.0f, 540.0f, 360.0f, 44.0f };
    SetScreenSize(1920, 1080);
}

void ChaosInvocationController::SetScreenSize(int largeur, int hauteur) {
    const float w = static_cast<float>(largeur > 400 ? largeur : 1280);
    const float h = static_cast<float>(hauteur > 300 ? hauteur : 720);

    const float panelW = std::clamp(w * 0.84f, 760.0f, 1220.0f);
    const float panelH = std::clamp(h * 0.82f, 520.0f, 760.0f);
    const float panelX = std::floor((w - panelW) * 0.5f);
    const float panelY = std::floor((h - panelH) * 0.5f);

    panneauRaylib_ = Rectangle{ panelX, panelY, panelW, panelH };

    constexpr float outerPad = 18.0f;
    constexpr float headerH = 64.0f;
    constexpr float colGap = 18.0f;

    const float bodyY = panelY + headerH;
    const float bodyH = panelH - headerH - outerPad;

    const float leftW = std::floor((panelW - outerPad * 2.0f - colGap) * 0.62f);
    zoneGrilleRaylib_ = Rectangle{
        panelX + outerPad,
        bodyY,
        leftW,
        bodyH
    };

    const float rightX = zoneGrilleRaylib_.x + zoneGrilleRaylib_.width + colGap;
    const float rightW = panelX + panelW - outerPad - rightX;

    constexpr float btnH = 44.0f;
    constexpr float footerHintH = 22.0f;
    constexpr float gapBeforeBtn = 12.0f;

    zoneDetailsRaylib_ = Rectangle{
        rightX,
        bodyY,
        rightW,
        std::max(220.0f, bodyH - btnH - footerHintH - gapBeforeBtn - 6.0f)
    };

    interface_.rectBoutonInvoquer = RectUI{
        rightX,
        zoneDetailsRaylib_.y + zoneDetailsRaylib_.height + gapBeforeBtn,
        rightW,
        btnH
    };

    interface_.rectBoutonHud = RectUI{
        std::max(16.0f, w - 532.0f),
        16.0f,
        82.0f,
        62.0f
    };
}

void ChaosInvocationController::SetSpawnPosition(Vector2 pos) {
    positionSpawn_ = pos;
}

void ChaosInvocationController::SetOnSpawnCallback(SpawnCallback callback) {
    onSpawn_ = std::move(callback);
}

void ChaosInvocationController::GetDemonTargetPos() {
    positionSpawn_ = Vector2{ positionSpawn_.x + 80.0f, positionSpawn_.y };
}

void ChaosInvocationController::Reset() {
    interface_.Fermer();
    positionSpawn_ = Vector2{ 400.0f, 300.0f };
}

void ChaosInvocationController::GetBarracksSystem() {
}

RectUI ChaosInvocationController::VersRectUI(Rectangle r) {
    return RectUI{ r.x, r.y, r.width, r.height };
}

Rectangle ChaosInvocationController::VersRaylibRect(RectUI r) {
    return Rectangle{ r.x, r.y, r.w, r.h };
}

Color ChaosInvocationController::VersRaylibColor(CouleurRGBA c) {
    return Color{ c.r, c.g, c.b, c.a };
}

void ChaosInvocationController::MettreAJour(bool actifFactionChaos) {
    if (!actifFactionChaos) {
        interface_.Fermer();
        return;
    }

    interface_.MettreAJour();

    if (!interface_.EstOuverte() && !interface_.EstBoutonHudVisible()) {
        return;
    }

    const Vector2 souris = GetMousePosition();
    const bool clicGauche = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    const RectUI rectPanneau = VersRectUI(panneauRaylib_);
    const RectUI rectGrille = VersRectUI(zoneGrilleRaylib_);

    if (interface_.EstOuverte()) {
        interface_.SurvolSouris(souris.x, souris.y, rectGrille);
    }

    if (!clicGauche) {
        return;
    }

    if (interface_.EstOuverte()) {
        if (interface_.ClicBoutonFermer(souris.x, souris.y, rectPanneau)) {
            return;
        }

        const Rectangle btnInv = VersRaylibRect(interface_.rectBoutonInvoquer);
        if (CheckCollisionPointRec(souris, btnInv)) {
            DemonCarteData demonInvoque{};
            if (interface_.ClicBoutonInvoquer(
                    interface_.rectBoutonInvoquer.x + 2.0f,
                    interface_.rectBoutonInvoquer.y + 2.0f,
                    &demonInvoque)) {
                if (onSpawn_) {
                    onSpawn_(demonInvoque, positionSpawn_);
                }
            }
            return;
        }

        const Rectangle terrainBox{
            zoneDetailsRaylib_.x + 14.0f,
            zoneDetailsRaylib_.y + 34.0f,
            zoneDetailsRaylib_.width - 28.0f,
            std::max(115.0f, zoneDetailsRaylib_.height * 0.44f)
        };
        if (CheckCollisionPointRec(souris, terrainBox)) {
            const float nx = std::clamp((souris.x - terrainBox.x) / terrainBox.width, 0.1f, 0.9f);
            const float ny = std::clamp((souris.y - terrainBox.y) / terrainBox.height, 0.15f, 0.85f);
            const float screenW = static_cast<float>(GetScreenWidth());
            const float screenH = static_cast<float>(GetScreenHeight());
            positionSpawn_ = Vector2{ screenW * nx, screenH * ny };
            return;
        }

        constexpr std::size_t cols = 3;
        constexpr float gap = 10.0f;
        const std::size_t rows = std::max<std::size_t>(1, (interface_.catalogue.size() + cols - 1) / cols);
        const float cardW = (zoneGrilleRaylib_.width - gap * static_cast<float>(cols - 1)) / static_cast<float>(cols);
        const float cardH = (zoneGrilleRaylib_.height - gap * static_cast<float>(rows - 1)) / static_cast<float>(rows);

        for (std::size_t i = 0; i < interface_.catalogue.size(); ++i) {
            const std::size_t c = i % cols;
            const std::size_t r = i / cols;
            const Rectangle carte{
                zoneGrilleRaylib_.x + static_cast<float>(c) * (cardW + gap),
                zoneGrilleRaylib_.y + static_cast<float>(r) * (cardH + gap),
                cardW,
                cardH
            };
            if (CheckCollisionPointRec(souris, carte)) {
                interface_.SelectionnerIndex(i);
                return;
            }
        }

        if (CheckCollisionPointRec(souris, panneauRaylib_)) {
            return;
        }
    }
    interface_.ClicBoutonHud(souris.x, souris.y);
}
void ChaosInvocationController::Dessiner(bool actifFactionChaos) const {
    if (!actifFactionChaos) {
        return;
    }
    const float timeSec = static_cast<float>(GetTime());
    const float pulse = 0.5f + 0.5f * std::sin(timeSec * 3.0f);
    const Vector2 mousePos = GetMousePosition();
    if (interface_.EstBoutonHudVisible()) {
        const Rectangle btnHud = VersRaylibRect(interface_.rectBoutonHud);
        const bool hovered = CheckCollisionPointRec(mousePos, btnHud);
        DrawRectangleRounded(btnHud, 0.16f, 6, hovered ? Color{ 56, 24, 34, 255 } : Color{ 24, 16, 26, 245 });
        DrawRectangleRoundedLinesEx(btnHud, 0.16f, 6, 1.8f, interface_.EstOuverte() ? GOLD : Color{ 210, 165, 85, 255 });
        DrawText(TextFormat("%d", interface_.CompterDemonsInvocables()), ToInt(btnHud.x + 10.0f), ToInt(btnHud.y + 9.0f), 17, GOLD);
        DrawText("ENFERS", ToInt(btnHud.x + 10.0f), ToInt(btnHud.y + 37.0f), 11, Color{ 245, 130, 65, 255 });
    }
    if (!interface_.EstOuverte() || interface_.catalogue.empty()) {
        return;
    }
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(Color{ 8, 6, 10, 255 }, 0.72f));
    DrawRectangleRounded(
        Rectangle{ panneauRaylib_.x + 5.0f, panneauRaylib_.y + 6.0f, panneauRaylib_.width, panneauRaylib_.height },
        0.025f,
        8,
        Fade(BLACK, 0.75f)
    );
    DrawRectangleRounded(panneauRaylib_, 0.025f, 8, Color{ 16, 12, 18, 255 });
    DrawRectangleRoundedLinesEx(panneauRaylib_, 0.025f, 8, 1.6f, Color{ 92, 74, 52, 255 });
    const float centerPanelX = panneauRaylib_.x + panneauRaylib_.width * 0.5f;
    DrawCenteredText("CHOISIS TON D\xC3\x89MON", centerPanelX, panneauRaylib_.y + 14.0f, 24, Color{ 245, 238, 224, 255 });
    DrawCenteredText("GRIMOIRE D'INVOCATION", centerPanelX, panneauRaylib_.y + 42.0f, 11, Color{ 155, 145, 132, 255 });
    const Rectangle btnFermer = VersRaylibRect(interface_.CalculerRectBoutonFermer(VersRectUI(panneauRaylib_)));
    const bool hoverClose = CheckCollisionPointRec(mousePos, btnFermer);
    DrawRectangleRounded(btnFermer, 0.2f, 5, hoverClose ? Color{ 215, 55, 65, 255 } : Color{ 45, 26, 30, 255 });
    DrawRectangleRoundedLinesEx(btnFermer, 0.2f, 5, 1.2f, Color{ 165, 130, 85, 255 });
    DrawCenteredText("X", btnFermer.x + btnFermer.width * 0.5f, btnFermer.y + 5.0f, 16, RAYWHITE);
    constexpr std::size_t cols = 3;
    constexpr float gap = 10.0f;
    const std::size_t rows = std::max<std::size_t>(1, (interface_.catalogue.size() + cols - 1) / cols);
    const float cardW = (zoneGrilleRaylib_.width - gap * static_cast<float>(cols - 1)) / static_cast<float>(cols);
    const float cardH = (zoneGrilleRaylib_.height - gap * static_cast<float>(rows - 1)) / static_cast<float>(rows);
    for (std::size_t i = 0; i < interface_.catalogue.size(); ++i) {
        const DemonCarteData& demon = interface_.catalogue[i];
        const std::size_t c = i % cols;
        const std::size_t r = i / cols;
        const Rectangle carte{
            zoneGrilleRaylib_.x + static_cast<float>(c) * (cardW + gap),
            zoneGrilleRaylib_.y + static_cast<float>(r) * (cardH + gap),
            cardW,
            cardH
        };
        const bool sel = (i == interface_.IndexSelectionne());
        const bool dispo = interface_.PeutInvoquer(i);
        const bool hoverCard = CheckCollisionPointRec(mousePos, carte);
        const Color accent = VersRaylibColor(demon.couleurAccent);
        DrawRectangleRounded(carte, 0.06f, 6, Color{ 22, 17, 26, 255 });
        DrawRectangleGradientV(
            ToInt(carte.x + 2.0f),
            ToInt(carte.y + 2.0f),
            ToInt(carte.width - 4.0f),
            ToInt(carte.height * 0.48f),
            Fade(accent, dispo ? 0.34f : 0.14f),
            Color{ 22, 17, 26, 0 }
        );
        if (sel) {
            DrawRectangleRoundedLinesEx(
                Rectangle{ carte.x - 2.0f, carte.y - 2.0f, carte.width + 4.0f, carte.height + 4.0f },
                0.06f,
                6,
                2.0f,
                Fade(GOLD, 0.45f)
            );
            DrawRectangleRoundedLinesEx(carte, 0.06f, 6, 2.4f, GOLD);
        } else {
            DrawRectangleRoundedLinesEx(
                carte,
                0.06f,
                6,
                hoverCard ? 1.8f : 1.1f,
                hoverCard ? Fade(accent, 0.95f) : Color{ 66, 58, 74, 235 }
            );
        }
        const char* costTxt = TextFormat("\xE2\x9C\xA6 %d", demon.coutFaveurs);
        const int badgeW = MeasureText(costTxt, 11) + 14;
        const Rectangle costRect{
            carte.x + carte.width - static_cast<float>(badgeW) - 8.0f,
            carte.y + 8.0f,
            static_cast<float>(badgeW),
            18.0f
        };
        DrawRectangleRounded(costRect, 0.45f, 4, Color{ 16, 13, 20, 240 });
        DrawRectangleRoundedLinesEx(costRect, 0.45f, 4, 1.0f, dispo ? Fade(GOLD, 0.65f) : Color{ 120, 95, 95, 200 });
        DrawCenteredText(costTxt, costRect.x + costRect.width * 0.5f, costRect.y + 3.0f, 11, dispo ? RAYWHITE : Color{ 210, 130, 130, 255 });
        const Vector2 iconCenter{ carte.x + carte.width * 0.5f, carte.y + carte.height * 0.34f };
        DrawDemonEmblem(i, iconCenter, std::min(cardW, cardH) * 0.28f, dispo ? accent : Fade(accent, 0.55f));
        const float nameY = carte.y + carte.height * 0.54f;
        DrawCenteredText(demon.nom.c_str(), carte.x + carte.width * 0.5f, nameY, 15, RAYWHITE);
        const float effY = nameY + 20.0f;
        const float effW = std::min(cardW - 14.0f, static_cast<float>(MeasureText(demon.degatsIndicatifs.c_str(), 11) + 16));
        const Rectangle effPill{
            carte.x + (cardW - effW) * 0.5f,
            effY,
            effW,
            18.0f
        };
        DrawRectangleRounded(effPill, 0.35f, 4, Fade(accent, 0.26f));
        DrawCenteredText(demon.degatsIndicatifs.c_str(), effPill.x + effPill.width * 0.5f, effPill.y + 3.0f, 11, RAYWHITE);
        float metaY = effY + 23.0f;
        DrawCenteredText("TYPE", carte.x + carte.width * 0.5f, metaY, 9, Color{ 130, 124, 138, 255 });
        metaY += 11.0f;
        DrawCenteredText(demon.typeDegatsLabel.c_str(), carte.x + carte.width * 0.5f, metaY, 11, Color{ 215, 210, 224, 255 });
        metaY += 15.0f;
        DrawCenteredText("CIBLES ID\xC3\x89\x41LES", carte.x + carte.width * 0.5f, metaY, 9, Color{ 130, 124, 138, 255 });
        metaY += 11.0f;
        DrawCenteredText(demon.cibleIdeale.c_str(), carte.x + carte.width * 0.5f, metaY, 11, Color{ 185, 180, 194, 255 });
    }

    const DemonCarteData& actif = interface_.DemonSelectionne();
    const Color actifAccent = VersRaylibColor(actif.couleurAccent);
    const bool peutInvoquerActif = interface_.PeutInvoquer(interface_.IndexSelectionne());
    DrawRectangleRounded(zoneDetailsRaylib_, 0.035f, 6, Color{ 20, 16, 24, 255 });
    DrawRectangleRoundedLinesEx(zoneDetailsRaylib_, 0.035f, 6, 1.2f, Color{ 74, 66, 82, 255 });
    DrawCenteredText(
        "TERRAIN D'INVOCATION",
        zoneDetailsRaylib_.x + zoneDetailsRaylib_.width * 0.5f,
        zoneDetailsRaylib_.y + 12.0f,
        12,
        Color{ 185, 178, 192, 255 }
    );
    const Rectangle terrainBox{
        zoneDetailsRaylib_.x + 14.0f,
        zoneDetailsRaylib_.y + 34.0f,
        zoneDetailsRaylib_.width - 28.0f,
        std::max(115.0f, zoneDetailsRaylib_.height * 0.44f)
    };
    DrawInvocationTerrainPreview(terrainBox, interface_.IndexSelectionne(), actifAccent, pulse);
    float infoY = terrainBox.y + terrainBox.height + 14.0f;
    const float infoX = zoneDetailsRaylib_.x + 16.0f;
    DrawDemonEmblem(
        interface_.IndexSelectionne(),
        Vector2{ infoX + 18.0f, infoY + 42.0f },
        34.0f,
        actifAccent
    );
    const int textX = ToInt(infoX + 46.0f);
    DrawText(actif.nom.c_str(), textX, ToInt(infoY), 22, RAYWHITE);
    infoY += 28.0f;
    DrawText(TextFormat("Prix : \xE2\x9C\xA6 %d  (Faveurs : %d)", actif.coutFaveurs, interface_.faveursDieuxSombres),
             textX, ToInt(infoY), 12, peutInvoquerActif ? GOLD : Color{ 225, 120, 120, 255 });
    infoY += 17.0f;
    DrawText(TextFormat("Effet : %s", actif.degatsIndicatifs.c_str()), textX, ToInt(infoY), 12, Color{ 225, 220, 232, 255 });
    infoY += 17.0f;
    DrawText(TextFormat("Type : %s", actif.typeDegatsLabel.c_str()), textX, ToInt(infoY), 12, Color{ 210, 205, 218, 255 });
    infoY += 17.0f;
    DrawText(TextFormat("Cibles : %s", actif.cibleIdeale.c_str()), textX, ToInt(infoY), 12, Color{ 195, 190, 205, 255 });
    const Rectangle btnInv = VersRaylibRect(interface_.rectBoutonInvoquer);
    const bool hoverInv = CheckCollisionPointRec(mousePos, btnInv);
    Color btnTop = Color{ 120, 62, 68, 255 };
    Color btnBot = Color{ 82, 42, 48, 255 };
    if (peutInvoquerActif) {
        btnTop = hoverInv ? Color{ 245, 92, 98, 255 } : Color{ 218, 72, 78, 255 };
        btnBot = hoverInv ? Color{ 185, 52, 58, 255 } : Color{ 158, 42, 48, 255 };
    } else {
        btnTop = Color{ 52, 48, 58, 255 };
        btnBot = Color{ 36, 33, 40, 255 };
    }
    DrawRectangleRounded(btnInv, 0.16f, 6, btnBot);
    DrawRectangleGradientV(
        ToInt(btnInv.x + 2.0f),
        ToInt(btnInv.y + 2.0f),
        ToInt(btnInv.width - 4.0f),
        ToInt(btnInv.height - 4.0f),
        btnTop,
        btnBot
    );
    DrawRectangleRoundedLinesEx(btnInv, 0.16f, 6, 1.3f, peutInvoquerActif ? Color{ 255, 155, 155, 230 } : Color{ 95, 90, 105, 200 });
    const char* invLabel = peutInvoquerActif ? "INVOQUER" : "FAVEURS INSUFFISANTES";
    DrawCenteredText(invLabel, btnInv.x + btnInv.width * 0.5f, btnInv.y + (btnInv.height - 15.0f) * 0.5f, 15,
                     peutInvoquerActif ? RAYWHITE : Color{ 155, 150, 162, 255 });
    DrawCenteredText(
        "S\xC3\xA9lectionne une carte, puis une case du terrain",
        zoneDetailsRaylib_.x + zoneDetailsRaylib_.width * 0.5f,
        btnInv.y + btnInv.height + 6.0f,
        11,
        Color{ 140, 135, 148, 255 }
    );
}