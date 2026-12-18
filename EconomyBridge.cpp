#include "EconomyBridge.h"
#include <algorithm>
#include <cmath>

void EconomyBridge::Initialize(
    int startGold,
    int startWood,
    int startStone,
    int startFood,
    int popMax,
    int nbPaysans
) {
    if (initialized_) {
        return;
    }
    initialized_ = true;
    const int peasantsCount = std::max(1, nbPaysans);
    resources_.orTotal = static_cast<double>(startGold);
    resources_.boisTotal = static_cast<double>(startWood);
    resources_.pierreTotal = static_cast<double>(startStone);
    resources_.nourritureStock = static_cast<double>(startFood);
    resources_.populationMax = popMax;
    resources_.paysansTotaux = peasantsCount;
    resources_.paysansDisponibles = peasantsCount;
    buildings_ = {
        {1, TypeBatiment::SCIERIE,  0, 3, 1.5, 1.5},
        {2, TypeBatiment::FERME,    0, 2, 4.0, 4.0},
        {3, TypeBatiment::CARRIERE, 0, 3, 1.5, 1.5},
        {4, TypeBatiment::MAISON,   0, 0, 0.0, 0.0}
    };
    peasants_.clear();
    for (int i = 0; i < peasantsCount; ++i) {
        peasants_.push_back(Paysan{
            100 + i,
            EtatPaysan::LIBRE,
            -1,
            TypeRessource::AUCUNE,
            0.0,
            10.0,
            0.0
        });
    }
}

void EconomyBridge::ApplyDelta(double delta, double& accumulator, int& targetResource) {
    accumulator += delta;
    if (std::fabs(accumulator) >= 1.0) {
        const int diff = static_cast<int>(accumulator);
        targetResource = std::max(0, targetResource + diff);
        accumulator -= diff;
    }
}
void EconomyBridge::Update(
    float dt,
    int activePeasants,
    int maxPopulation,
    int& gold,
    int& wood,
    int& stone,
    int& food,
    float& unitSpeedMultiplier
) {
    const int targetPeasants = std::max(1, activePeasants);
    Initialize(gold, wood, stone, food, maxPopulation, targetPeasants);

    while (static_cast<int>(peasants_.size()) < targetPeasants) {
        const int newId = 100 + static_cast<int>(peasants_.size());
        peasants_.push_back(Paysan{newId, EtatPaysan::LIBRE, -1, TypeRessource::AUCUNE, 0.0, 10.0, 0.0});
        resources_.paysansTotaux += 1;
        resources_.paysansDisponibles += 1;
    }
    resources_.populationMax = maxPopulation;
    const double goldBefore  = resources_.orTotal;
    const double woodBefore  = resources_.boisTotal;
    const double stoneBefore = resources_.pierreTotal;
    const double foodBefore  = resources_.nourritureStock;
    MettreAJourPaysans(peasants_, buildings_, resources_, season_, faction_, static_cast<double>(dt));
    MettreAJourFamineEtConsommation(buildings_, soldiers_, resources_, season_, faction_, static_cast<double>(dt), 1);
    ApplyDelta(resources_.orTotal - goldBefore, accGold_, gold);
    ApplyDelta(resources_.boisTotal - woodBefore, accWood_, wood);
    ApplyDelta(resources_.pierreTotal - stoneBefore, accStone_, stone);
    ApplyDelta(resources_.nourritureStock - foodBefore, accFood_, food);
    unitSpeedMultiplier = resources_.estEnFamine ? 0.60f : 1.0f;
}