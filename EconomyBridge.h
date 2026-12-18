#pragma once
#include "MoteurEconomie.h"
class EconomyBridge {
public:
    void Initialize(int startGold, int startWood, int startStone, int startFood, int popMax, int nbPaysans);
    void Update(
        float dt,
        int activePeasants,
        int maxPopulation,
        int& gold,
        int& wood,
        int& stone,
        int& food,
        float& unitSpeedMultiplier
    );
    std::vector<Paysan>& GetPeasants() { return peasants_; }
    const std::vector<Paysan>& GetPeasants() const { return peasants_; }
    std::vector<BatimentProduction>& GetBuildings() { return buildings_; }
    const std::vector<BatimentProduction>& GetBuildings() const { return buildings_; }
    GestionRessources& GetResources() { return resources_; }
    const GestionRessources& GetResources() const { return resources_; }
private:
    GestionRessources resources_{};
    std::vector<BatimentProduction> buildings_;
    std::vector<Paysan> peasants_;
    std::vector<Unite> soldiers_;
    Saison season_ = Saison::PRINTEMPS;
    Peuple faction_ = Peuple::HOMMES;
    bool initialized_ = false;

    double accGold_ = 0.0;
    double accWood_ = 0.0;
    double accStone_ = 0.0;
    double accFood_ = 0.0;

    static void ApplyDelta(double delta, double& accumulator, int& targetResource);
};