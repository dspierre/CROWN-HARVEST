#ifndef CHAOS_MATERIAL_BAR_H
#define CHAOS_MATERIAL_BAR_H

#include "raylib.h"

struct ChaosMaterials {
    int orRessource = 1040;
    int bois = 1000;
    int pierre = 1000;
    int cranes = 0;
    int faveursDieuxSombres = 0;
    int seuilInvocationDemon = 100;

    bool CanAfford(int costGold, int costWood, int costStone, int costSkulls = 0, int costFavor = 0) const;
    bool Spend(int costGold, int costWood, int costStone, int costSkulls = 0, int costFavor = 0);
    void AddResources(int addGold = 0, int addWood = 0, int addStone = 0, int addSkulls = 0, int addFavor = 0);

    bool CanSummonDemon() const;
    bool ConsumeDemonSummon();
};

class ChaosMaterialBar {
public:
    ChaosMaterialBar();

    void SetBounds(Rectangle bounds);
    Rectangle GetBounds() const;

    void Update(const ChaosMaterials& materials, Vector2 mousePos, bool mousePressed);
    void Draw(const ChaosMaterials &materials, int lives) const;

    bool WasSummonButtonClicked() const;

private:
    Rectangle m_bounds{ 12.0f, 10.0f, 1120.0f, 44.0f };
    Rectangle m_summonButtonBounds{ 947.0f, 16.0f, 175.0f, 32.0f };
    bool m_hoveredSummon = false;
    bool m_summonClickedThisFrame = false;
};

#endif // CHAOS_MATERIAL_BAR_H