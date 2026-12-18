#ifndef SPELLSHOP_H
#define SPELLSHOP_H

#include "raylib.h"
#include "SpellData.h"

class SpellShop {
public:
    SpellShop();
    // Ouvre ou ferme l'interface de sorts
    void Toggle();
    void Open();
    void Close();
    bool IsOpen() const;
    // Gère les clics et les interactions dans le grimoire
    void HandleInput(Vector2 mousePos);
    // Dessine l'interface complète avec le design des cartes de bâtiments
    void Draw(Vector2 mousePos);
private:
    bool isOpen;
};

#endif // SPELLSHOP_H