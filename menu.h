#pragma once
#include "raylib.h"

class Menu {
public:
    Menu();
    void Load();
    void Update();
    void Draw();
    void Unload();

    bool IsGameStarted() const;
    bool ShouldQuit() const;
    int GetDifficulty() const;

private:
    bool IsButtonClicked(Rectangle button, Vector2 mouse);
    void DrawButton(Rectangle button, Vector2 mouse);
    void DrawSelectableButton(Rectangle button, Vector2 mouse, bool isSelected);

    Texture2D backgroundTexture;
    bool backgroundLoaded;
    bool showOptions;
    bool gameStarted;
    bool quitRequested;
    int selectedDifficulty;

    Font font;

    Rectangle playButton;
    Rectangle optionsButton;
    Rectangle quitButton;
    Rectangle easyButton;
    Rectangle normalButton;
    Rectangle hardButton;
    Rectangle backButton;

    Color normalColor;
    Color hoverColor;
    Color selectedColor;
};