//
// Created by pmboulnois on 20/11/2026.
//

#ifndef UNTITLED2_RANGEDUNITSHOP_H
#define UNTITLED2_RANGEDUNITSHOP_H
#include "cmake-build-debug/_deps/raylib-src/src/raylib.h"

#endif //UNTITLED2_RANGEDUNITSHOP_H
#ifndef RANGED_UNIT_SHOP_H
#define RANGED_UNIT_SHOP_H

#include "RangedUnitData.h"
class RangedUnitSystem; // Déclaration anticipée

class RangedUnitShop {
public:
    RangedUnitShop(int screenWidth, int screenHeight);
    void SetOpen(bool open) { isOpen_ = open; }
    void Toggle() { isOpen_ = !isOpen_; }
    [[nodiscard]] bool IsOpen() const { return isOpen_; }
    void SetSpawnPosition(Vector2 pos) { spawnPosition_ = pos; }
    [[nodiscard]] Vector2 GetSpawnPosition() const { return spawnPosition_; }
    // Vérifie si le joueur peut payer le coût d'une unité à distance
    [[nodiscard]] bool CanAffordUnit(RangedUnitType type, int gold, int wood, int stone, int totalFood) const;
    // Tente de recruter une unité : déduit les ressources et fait apparaître l'unité
    bool TryRecruitUnit(
        RangedUnitType type,
        RangedUnitSystem& unitSystem,
        Vector2 spawnPos,
        int& gold,
        int& wood,
        int& stone,
        int& food
    ) const;
    // Gestion des clics lorsque la fenêtre de recrutement est ouverte
    // Retourne le type d'unité recrutée, ou RangedUnitType::COUNT si aucune
    RangedUnitType HandleInput(
        Vector2 mouse,
        RangedUnitSystem& unitSystem,
        int& gold,
        int& wood,
        int& stone,
        int& food,
        int totalFood
    );
    // Dessine la boutique de recrutement des unités à distance
    void Draw(Vector2 mouse, int gold, int wood, int stone, int totalFood) const;
private:
    void SpendCost(const UnitCost& cost, int& gold, int& wood, int& stone, int& food) const;
    [[nodiscard]] Rectangle GetPanelRect() const;
    [[nodiscard]] Rectangle GetCardRect(int index) const;
    int screenWidth_ = 1280;
    int screenHeight_ = 720;
    bool isOpen_ = false;
    Vector2 spawnPosition_ = { 1050.0f, 520.0f };
};
#endif // RANGED_UNIT_SHOP_H
