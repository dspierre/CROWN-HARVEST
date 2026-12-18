#ifndef ECONOMY_MANAGER_H
#define ECONOMY_MANAGER_H

#include "raylib.h"
#include <vector>
#include "Peasant.h" // <--- Inclut Peasant.h pour récupérer Peasant, PeasantState et ResourceType

// Déclaration anticipée pour éviter les inclusions circulaires lourdes
class BuildingSystem;

enum class Season {
    PRINTEMPS,
    ETE,
    AUTOMNE,
    HIVER
};

class EconomyManager {
private:
    float peasantTimer;
    float farmTimer;
    float productionTimer;
    float foodConsumptionTimer;
    float boulangerieTimer;

    float seasonTimer;
    float seasonDuration = 60.0f;
    Season currentSeason;

    bool famineActive;
    bool wheatMilestoneReached;
    bool boulangerieUnlocked;
    int bread;

public:
    EconomyManager();

    void Update(float dt, bool waveInProgress, bool isIntermission,
                int& activePeasants, std::vector<Peasant>& peasants,
                const BuildingSystem& buildingSystem, int& wood, int& stone, int& food, int& wheat, int& gold,
                bool& canRecruit, float& unitSpeedMultiplier);

    int GetTotalFood(int currentFood) const { return currentFood + bread; }
    bool IsInFamine() const { return famineActive; }
    bool HasReached100Wheat() const { return wheatMilestoneReached; }
    bool IsBoulangerieUnlocked() const { return boulangerieUnlocked; }
    Season GetCurrentSeason() const { return currentSeason; }
    const char* GetSeasonName() const;

    int GetBread() const;

    void AddBread(int i);
};

#endif // ECONOMY_MANAGER_H