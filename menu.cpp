#include "Menu.h"
#include <cmath>
#include <raymath.h>

Menu::Menu() {
    playButton    = { 490.0f, 430.0f, 300.0f, 65.0f };
    optionsButton = { 490.0f, 510.0f, 300.0f, 65.0f };
    quitButton    = { 490.0f, 590.0f, 300.0f, 65.0f };

    easyButton    = { 415.0f, 360.0f, 130.0f, 45.0f };
    normalButton  = { 575.0f, 360.0f, 130.0f, 45.0f };
    hardButton    = { 735.0f, 360.0f, 130.0f, 45.0f };
    backButton    = { 490.0f, 590.0f, 300.0f, 65.0f };

    showOptions        = false;
    gameStarted        = false;
    quitRequested      = false;
    selectedDifficulty = 1; // Par défaut : Normal
    backgroundLoaded   = false;

    normalColor   = { 0, 0, 0, 0 };
    hoverColor    = { 255, 215, 0, 60 };
    selectedColor = { 212, 143, 58, 0 };
}

void Menu::Load() {
    font = GetFontDefault();
    backgroundTexture = LoadTexture("asset/menu.png");
    backgroundLoaded = (backgroundTexture.id != 0);
}

void Menu::Update() {
    Vector2 mouse = GetMousePosition();

    if (!showOptions) {
        if (IsButtonClicked(playButton, mouse)) {
            gameStarted = true;
        }
        if (IsButtonClicked(optionsButton, mouse)) {
            showOptions = true;
        }
        if (IsButtonClicked(quitButton, mouse)) {
            quitRequested = true;
        }
    }
    else {
        // Sélection des difficultés dans le menu Options
        if (IsButtonClicked(easyButton, mouse)) {
            selectedDifficulty = 0;
        }
        if (IsButtonClicked(normalButton, mouse)) {
            selectedDifficulty = 1;
        }
        if (IsButtonClicked(hardButton, mouse)) {
            selectedDifficulty = 2;
        }

        if (IsButtonClicked(backButton, mouse) || IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) || IsKeyPressed(KEY_ESCAPE)) {
            showOptions = false;
        }
    }
}

void Menu::Draw() {
    Vector2 mouse = GetMousePosition();

    if (backgroundLoaded) {
        DrawTexture(backgroundTexture, 0, 0, WHITE);
    } else {
        DrawRectangle(0, 0, 1280, 720, { 22, 24, 30, 255 });
    }

    if (!showOptions) {
        // Menu Principal
        DrawButton(playButton, mouse);
        DrawButton(optionsButton, mouse);
        DrawButton(quitButton, mouse);
    }
    else {
        // Menu Options : Affichage et surbrillance des boutons de difficulté avec indication de l'état actif
        DrawSelectableButton(easyButton, mouse, selectedDifficulty == 0);
        DrawSelectableButton(normalButton, mouse, selectedDifficulty == 1);
        DrawSelectableButton(hardButton, mouse, selectedDifficulty == 2);
        // Bouton Retour
        DrawButton(backButton, mouse);
    }
}

void Menu::DrawButton(Rectangle button, Vector2 mouse) {
    bool isHovered = CheckCollisionPointRec(mouse, button);
    bool isPressed = isHovered && IsMouseButtonDown(MOUSE_BUTTON_LEFT);

    Rectangle renderButton = button;
    if (isHovered) {
        float inflateAmount = 4.0f;
        renderButton.x -= inflateAmount / 2.0f;
        renderButton.y -= inflateAmount / 2.0f;
        renderButton.width += inflateAmount;
        renderButton.height += inflateAmount;
    }

    if (isPressed) {
        renderButton.y += 2.0f;
    }

    if (isHovered) {
        float pulse = (sinf((float)GetTime() * 12.0f) + 1.0f) * 0.5f;
        unsigned char alpha = (unsigned char)(40 + pulse * 50);

        DrawRectangleRec(renderButton, { 255, 215, 0, alpha });
        DrawRectangleLinesEx(renderButton, 2.0f, { 255, 235, 130, 220 });
        DrawRectangleLinesEx(Rectangle{ renderButton.x - 1, renderButton.y - 1, renderButton.width + 2, renderButton.height + 2 }, 1.0f, { 255, 215, 0, 100 });
    }
}

// Fonction spécifique pour les boutons de choix (gardent une lueur fixe si sélectionnés)
void Menu::DrawSelectableButton(Rectangle button, Vector2 mouse, bool isSelected) {
    bool isHovered = CheckCollisionPointRec(mouse, button);

    Rectangle renderButton = button;
    if (isHovered) {
        float inflateAmount = 3.0f;
        renderButton.x -= inflateAmount / 2.0f;
        renderButton.y -= inflateAmount / 2.0f;
        renderButton.width += inflateAmount;
        renderButton.height += inflateAmount;
    }

    if (isSelected) {
        // Le bouton actif reste illuminé en permanence pour indiquer le choix en cours
        DrawRectangleRec(renderButton, { 255, 215, 0, 70 });
        DrawRectangleLinesEx(renderButton, 2.0f, { 255, 240, 150, 255 });
    } else if (isHovered) {
        DrawRectangleRec(renderButton, { 255, 215, 0, 35 });
        DrawRectangleLinesEx(renderButton, 1.5f, { 255, 215, 0, 150 });
    }
}

bool Menu::IsButtonClicked(Rectangle button, Vector2 mouse) {
    return CheckCollisionPointRec(mouse, button) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

bool Menu::IsGameStarted() const {
    return gameStarted;
}

bool Menu::ShouldQuit() const {
    return quitRequested;
}

int Menu::GetDifficulty() const {
    return selectedDifficulty;
}

void Menu::Unload() {
    if (backgroundLoaded) {
        UnloadTexture(backgroundTexture);
    }
}