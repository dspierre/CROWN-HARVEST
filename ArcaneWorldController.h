#ifndef ARCANE_WORLD_CONTROLLER_H
#define ARCANE_WORLD_CONTROLLER_H

#include <vector>
#include "raylib.h"

class BuildingSystem;
class SpellSystem;
class SpellInterfaceManager;
class EconomyManager;
class PeasantManager;

struct SorcierActif {
    Vector2 position = { 0.0f, 0.0f };
};

class ArcaneWorldController {
public:
    void UpdateArcaneTowersAndMages(
        const BuildingSystem& buildingSystem,
        SpellSystem& spellSystem,
        SpellInterfaceManager& spellInterfaceManager,
        PeasantManager& peasantManager,
        int& maxPopulation
    );

    bool TryHandleSorcererClick(
        Vector2 mouse,
        SpellInterfaceManager& spellInterfaceManager
    ) const;

    void DrawSorcerers() const;

    static void DrawResourceBar(
        Vector2 mouse,
        int gold,
        int wood,
        int stone,
        int food,
        int totalFood,
        int wheat,
        int activePeasants,
        int lives,
        const EconomyManager& economyManager,
        int currentDay = 1
    );

private:
    std::vector<SorcierActif> m_sorciersActifs;
    int m_nombreToursArcanesConnues = 0;
    int m_nombreMaisonsConnues = 0;
};

#endif