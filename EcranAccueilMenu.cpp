//
// Created by pmboulnois on 26/11/2026.
//
#include "EcranAccueilMenu.h"
#include "Menu.h"
EcranAccueilMenu::~EcranAccueilMenu() {
    DechargerTexture();
}
std::string EcranAccueilMenu::TrouverCheminImageMenu() {
    const char* chemins[] = {
        "asset/menu.png",
        "assets/menu.png",
        "menu.png",
        "../asset/menu.png",
        "../assets/menu.png",
        "../../asset/menu.png",
        "../../asset/menu.png"
    };
    for (const char* c : chemins) {
        if (FileExists(c)) {
            return c;
        }
    }
    return "";
}
void EcranAccueilMenu::ChargerTexture() {
    if (texMenu_.id != 0) {
        return;
    }
    const std::string chemin = TrouverCheminImageMenu();
    if (!chemin.empty()) {
        texMenu_ = LoadTexture(chemin.c_str());
        if (texMenu_.id != 0) {
            SetTextureFilter(texMenu_, TEXTURE_FILTER_BILINEAR);
        }
    }
}
void EcranAccueilMenu::DechargerTexture() {
    if (IsWindowReady() && texMenu_.id != 0) {
        UnloadTexture(texMenu_);
        texMenu_ = {};
    } else {
        texMenu_ = {};
    }
}

bool EcranAccueilMenu::MettreAJourEtDessiner(
    Menu& menu,
    bool& menuDemarre,
    bool& menuQuitte
) {
    if (menu.IsGameStarted() || menuDemarre) {
        return false;
    }
    const float sw = static_cast<float>(GetScreenWidth());
    const float sh = static_cast<float>(GetScreenHeight());
    const Vector2 mousePos = GetMousePosition();
    if (texMenu_.id == 0) {
        menu.Update();
        if (menu.IsGameStarted() || menu.ShouldQuit()) {
            return true;
        }
        BeginDrawing();
        ClearBackground(BLACK);
        menu.Draw();
        EndDrawing();
        return true;
    }
    const Rectangle btnJouer     = { sw * 0.385f, sh * 0.435f, sw * 0.230f, sh * 0.095f };
    const Rectangle btnOptions   = { sw * 0.385f, sh * 0.535f, sw * 0.230f, sh * 0.095f };
    const Rectangle btnQuitter   = { sw * 0.385f, sh * 0.635f, sw * 0.230f, sh * 0.095f };
    const Rectangle btnFacile    = { sw * 0.735f, sh * 0.220f, sw * 0.068f, sh * 0.115f };
    const Rectangle btnNormal    = { sw * 0.806f, sh * 0.220f, sw * 0.068f, sh * 0.115f };
    const Rectangle btnDifficile = { sw * 0.877f, sh * 0.220f, sw * 0.068f, sh * 0.115f };
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
        menuDemarre = true;
    }
    if (IsKeyPressed(KEY_ESCAPE) && afficherOptions_) {
        afficherOptions_ = false;
    }
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if (afficherOptions_) {
            const Rectangle panelOpt = { sw * 0.30f, sh * 0.30f, sw * 0.40f, sh * 0.35f };
            const Rectangle btnFermerOpt = { sw * 0.44f, sh * 0.55f, sw * 0.12f, sh * 0.06f };
            if (CheckCollisionPointRec(mousePos, btnFermerOpt) || !CheckCollisionPointRec(mousePos, panelOpt)) {
                afficherOptions_ = false;
            }
        } else {
            if (CheckCollisionPointRec(mousePos, btnJouer)) {
                menuDemarre = true;
            } else if (CheckCollisionPointRec(mousePos, btnOptions)) {
                afficherOptions_ = true;
            } else if (CheckCollisionPointRec(mousePos, btnQuitter)) {
                menuQuitte = true;
            } else if (CheckCollisionPointRec(mousePos, btnFacile)) {
                difficulteChoisie_ = 0;
            } else if (CheckCollisionPointRec(mousePos, btnNormal)) {
                difficulteChoisie_ = 1;
            } else if (CheckCollisionPointRec(mousePos, btnDifficile)) {
                difficulteChoisie_ = 2;
            }
        }
    }
    BeginDrawing();
    ClearBackground(BLACK);
    const Rectangle src = { 0.0f, 0.0f, static_cast<float>(texMenu_.width), static_cast<float>(texMenu_.height) };
    const Rectangle dst = { 0.0f, 0.0f, sw, sh };
    DrawTexturePro(texMenu_, src, dst, { 0.0f, 0.0f }, 0.0f, WHITE);
    const Rectangle rectsDiff[3] = { btnFacile, btnNormal, btnDifficile };
    DrawRectangleLinesEx(rectsDiff[difficulteChoisie_], 3.0f, GOLD);
    if (!afficherOptions_) {
        if (CheckCollisionPointRec(mousePos, btnJouer)) {
            DrawRectangleLinesEx(btnJouer, 3.0f, GOLD);
        } else if (CheckCollisionPointRec(mousePos, btnOptions)) {
            DrawRectangleLinesEx(btnOptions, 3.0f, GOLD);
        } else if (CheckCollisionPointRec(mousePos, btnQuitter)) {
            DrawRectangleLinesEx(btnQuitter, 3.0f, RED);
        }
    } else {
        DrawRectangle(0, 0, static_cast<int>(sw), static_cast<int>(sh), { 0, 0, 0, 150 });
        const Rectangle panelOpt = { sw * 0.30f, sh * 0.30f, sw * 0.40f, sh * 0.35f };
        DrawRectangleRec(panelOpt, { 24, 20, 16, 245 });
        DrawRectangleLinesEx(panelOpt, 3.0f, GOLD);
        DrawText("OPTIONS", static_cast<int>(sw * 0.455f), static_cast<int>(sh * 0.34f), 32, GOLD);
        DrawText("Plein ecran : F11 / Redimensionnable actif", static_cast<int>(sw * 0.34f), static_cast<int>(sh * 0.43f), 22, RAYWHITE);
        const Rectangle btnFermerOpt = { sw * 0.44f, sh * 0.55f, sw * 0.12f, sh * 0.06f };
        DrawRectangleRec(btnFermerOpt, { 70, 50, 20, 255 });
        DrawRectangleLinesEx(btnFermerOpt, 2.0f, GOLD);
        DrawText("FERMER", static_cast<int>(sw * 0.468f), static_cast<int>(sh * 0.565f), 22, GOLD);
    }
    EndDrawing();
    return true;
}