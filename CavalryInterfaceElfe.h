//
// Created by pmboulnois on 10/12/2026.
//

#ifndef CAVALRY_INTERFACE_ELFE_H
#define CAVALRY_INTERFACE_ELFE_H

#include <deque>
#include <vector>
#include "raylib.h"
#include "CavalryUnitSystemElfe.h"
#include "CavalryRendererElfe.h"
#include "GameState.h"

struct Enemy;

struct ElvenCavalryCost {
    int gold = 0;
    int wood = 0;
    int food = 0;
    float trainTime = 3.0f;
};

class CavalryInterfaceElfe {
public:
    CavalryInterfaceElfe() = default;

    void SetBounds(Rectangle panelBounds) { panelBounds_ = panelBounds; }
    [[nodiscard]] Rectangle GetBounds() const { return panelBounds_; }

    void OpenAt(Vector2 buildingPos);
    void Close();
    [[nodiscard]] bool IsOpen() const { return open_; }
    [[nodiscard]] Vector2 GetBuildingPosition() const { return buildingPos_; }

    bool HandleInput(Vector2 mouse, int gold, int wood, int stone, int total_food);

    void Update(float dt);

    static ElvenCavalryCost GetUnitCost(CavalryTypeElfe type);

    // Met a jour la file d'attente, les interactions UI et renvoie true si un clic a ete consomme
    bool Update(
        float dt,
        Vector2 mousePos,
        bool mousePressed,
        ElvenCavalryUnitSystem& unitSystem,
        const CavalryRendererElfe& renderer,
        Vector2 enclosurePos,
        Vector2 defaultTargetPos,
        const std::vector<Enemy>& enemies,
        int& gold,
        int& wood,
        int totalFood
    );

    void Draw(
        const ElvenCavalryUnitSystem& unitSystem,
        const CavalryRendererElfe& renderer
    ) const;

private:
    void AdvanceTrainingQueue(float dt, ElvenCavalryUnitSystem& unitSystem, Vector2 spawnBase);

    Rectangle panelBounds_{ 20.0f, 495.0f, 440.0f, 225.0f };
    Vector2 buildingPos_{ 0.0f, 0.0f };
    bool open_ = false;
    bool awaitMoveTarget_ = false;

    std::deque<CavalryTypeElfe> trainingQueue_;
    float currentTrainingTimer_ = 0.0f;
    float currentTrainingDuration_ = 0.0f;
};

#endif // CAVALRY_INTERFACE_ELFE_H