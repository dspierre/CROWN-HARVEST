
#ifndef UNIT_SYSTEM_H
#define UNIT_SYSTEM_H
#include "raylib.h"
#include <vector>
enum class UnitType {
    SOLDAT,
    ARCHER,
    CAVALIER
};
struct FriendlyUnit {
    Vector2 position;
    UnitType type;
    float health;
    float speed;
    bool active;
};
class UnitSystem {
private:
    std::vector<FriendlyUnit> units;
public:
    UnitSystem() {}
    // Créer une nouvelle unité sur la carte (ex: près d'un bâtiment ou du château)
    void SpawnUnit(Vector2 spawnPos, UnitType type) {
        FriendlyUnit unit;
        unit.position = spawnPos;
        unit.type = type;
        unit.health = 100.0f;
        unit.speed = 60.0f;
        unit.active = true;
        units.push_back(unit);
    }
    // Mettre à jour les unités (déplacement, combat, etc.)
    void Update(float dt) {
        for (auto& unit : units) {
            if (!unit.active) continue;
            // Exemple : elles avancent légèrement ou gardent position
        }
    }
    // Afficher les unités à l'écran
    void Draw() const {
        for (const auto& unit : units) {
            // Dessin de l'unité (ex: un cercle bleu avec un indicateur de type)
            DrawCircleV(unit.position, 12.0f, DARKBLUE);
            DrawCircleLines((int)unit.position.x, (int)unit.position.y, 12.0f, WHITE);
            // Petit texte selon le type
            const char* name = "S";
            if (unit.type == UnitType::ARCHER) name = "A";
            if (unit.type == UnitType::CAVALIER) name = "C";
            DrawText(name, (int)unit.position.x - 4, (int)unit.position.y - 6, 10, WHITE);
        }
    }
    const std::vector<FriendlyUnit>& GetUnits() const {
        return units;
    }
};
#endif
