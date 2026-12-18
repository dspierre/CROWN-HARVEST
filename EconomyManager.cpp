//
// Created by pmboulnois on 18/11/2026.
//
#include "EconomyManager.h"
#include "BuildingSystem.h"
#include "raymath.h"
#include <cstdlib>
#include <cstdio>

// ==========================================
// CONFIGURATION DES TAUX DE PRODUCTION
// ==========================================
const float WHEAT_PROD_PER_PEASANT_FARM = 5.0f; // Blé généré par ferme par cycle

EconomyManager::EconomyManager()
    : peasantTimer(0.0f),
      farmTimer(0.0f),
      productionTimer(0.0f),
      foodConsumptionTimer(0.0f),
      boulangerieTimer(0.0f),
      seasonTimer(0.0f),
      currentSeason(Season::PRINTEMPS),
      famineActive(false),
      wheatMilestoneReached(false),
      boulangerieUnlocked(false),
      bread(0) {
}

const char* EconomyManager::GetSeasonName() const {
    switch (currentSeason) {
        case Season::PRINTEMPS: return "Printemps";
        case Season::ETE:       return "Ete";
        case Season::AUTOMNE:   return "Automne";
        case Season::HIVER:     return "Hiver";
        default:                return "Inconnu";
    }
}

int EconomyManager::GetBread() const {
    return bread;
}

void EconomyManager::Update(float dt,
                            bool waveInProgress,
                            bool isIntermission,
                            int& activePeasants,
                            std::vector<Peasant>& peasants,
                            const BuildingSystem& buildingSystem,
                            int& wood,
                            int& stone,
                            int& food,
                            int& wheat,
                            int& gold,
                            bool& canRecruit,
                            float& unitSpeedMultiplier) {
    (void)waveInProgress;
    (void)isIntermission;
    (void)productionTimer;
    (void)boulangerieTimer;

    static float winterDrainTimer = 0.0f;

    // --- 1. GESTION DU CYCLE DES SAISONS ---
    seasonTimer += dt;
    if (seasonTimer >= seasonDuration) {
        seasonTimer = 0.0f;
        switch (currentSeason) {
            case Season::PRINTEMPS:
                currentSeason = Season::ETE;
                printf("SAISON : Passage à l'Été (Chaleur : ralentissement des paysans).\n");
                break;
            case Season::ETE:
                currentSeason = Season::AUTOMNE;
                printf("SAISON : Passage à l'Automne (Réduction du bois).\n");
                break;
            case Season::AUTOMNE:
                currentSeason = Season::HIVER;
                winterDrainTimer = 0.0f;
                printf("SAISON : Passage à l'Hiver (Froid : perte de nourriture et de bois).\n");
                break;
            case Season::HIVER:
                currentSeason = Season::PRINTEMPS;
                winterDrainTimer = 0.0f;
                gold += 15;
                printf("SAISON : Passage au Printemps ! +15 pièces d'or et boost de production.\n");
                break;
        }
    }

    // --- 2. MULTIPLICATEURS DE SAISON ---
    float globalProdMultiplier = 1.0f;
    float woodProdMultiplier = 1.0f;
    float wheatProdMultiplier = 1.0f;

    if (currentSeason == Season::PRINTEMPS) {
        globalProdMultiplier = 1.5f;
        wheatProdMultiplier = 1.5f;
        woodProdMultiplier = 1.5f;
    } else if (currentSeason == Season::ETE) {
        globalProdMultiplier = 0.7f;
        woodProdMultiplier = 0.7f;
        wheatProdMultiplier = 0.7f;
    } else if (currentSeason == Season::AUTOMNE) {
        woodProdMultiplier = 0.5f;
    } else if (currentSeason == Season::HIVER) {
        winterDrainTimer += dt;
        if (winterDrainTimer >= 5.0f) {
            winterDrainTimer = 0.0f;
            if (food >= 2) {
                food -= 2;
            } else {
                const int remainder = 2 - food;
                food = 0;
                bread -= remainder;
                if (bread < 0) bread = 0;
            }
            wood -= 2;
            if (wood < 0) wood = 0;
        }
    }

    // --- 3. COLLECTE DES BÂTIMENTS & POSITIONS ---
    int farmCount = 0;
    int scierieCount = 0;
    int carriereCount = 0;
    int maisonCount = 0;

    Vector2 scieriePos = { 400.0f, 300.0f };
    Vector2 carrierePos = { 600.0f, 300.0f };
    Vector2 castlePos = { 1150.0f, 515.0f };
    std::vector<Vector2> farmPositions;

    for (const auto& building : buildingSystem.GetCompletedBuildings()) {
        if (building.type == BuildingType::FERME) {
            farmCount++;
            farmPositions.push_back(building.position);
        } else if (building.type == BuildingType::SCIERIE) {
            scierieCount++;
            scieriePos = building.position;
        } else if (building.type == BuildingType::CARRIERE) {
            carriereCount++;
            carrierePos = building.position;
        } else if (building.type == BuildingType::MAISON) {
            maisonCount++;
        }
    }

    // --- 4. SYSTÈME DE CAPACITÉ & FAMINE ---
    int alivePeasants = 0;
    for (const auto& p : peasants) {
        if (p.alive) {
            alivePeasants++;
        }
    }

    const int maxSupportedUnits = 5 + (maisonCount * 5);
    const int totalFoodPool = food + bread;

    if (alivePeasants > maxSupportedUnits || totalFoodPool <= 0) {
        famineActive = true;
        canRecruit = false;
        unitSpeedMultiplier = 0.6f;
    } else {
        famineActive = false;
        canRecruit = true;
        unitSpeedMultiplier = 1.0f;
    }

    // --- 5. CONSOMMATION DE NOURRITURE ---
    if (activePeasants > 0) {
        const float winterConsumptionFactor = (currentSeason == Season::HIVER) ? 1.5f : 1.0f;
        foodConsumptionTimer += dt * static_cast<float>(activePeasants) * (2.0f / 60.0f) * winterConsumptionFactor;
        if (foodConsumptionTimer >= 1.0f) {
            int foodToConsume = static_cast<int>(foodConsumptionTimer);
            foodConsumptionTimer -= static_cast<float>(foodToConsume);
            while (foodToConsume > 0) {
                if (food > 0) {
                    food--;
                } else if (bread > 0) {
                    bread--;
                } else {
                    break;
                }
                foodToConsume--;
            }
            if (food < 0) food = 0;
            if (bread < 0) bread = 0;
        }
    }

    // --- 6. PRODUCTION DU BLÉ ---
    if (farmCount > 0) {
        farmTimer += dt;
        if (farmTimer >= 15.0f) {
            farmTimer = 0.0f;
            const int wheatGained = static_cast<int>(
                static_cast<float>(farmCount * WHEAT_PROD_PER_PEASANT_FARM) * wheatProdMultiplier);
            wheat += wheatGained;
        }
    }

    if (!wheatMilestoneReached && wheat >= 100) {
        wheatMilestoneReached = true;
    }

    // --- 7. COMPORTEMENT & DÉPLACEMENT DES PAYSANS (IA) ---
    for (auto& p : peasants) {
        if (!p.alive || p.selected) continue;

        switch (p.state) {
            case PeasantState::IDLE:
                if (!farmPositions.empty() && (scierieCount == 0 || GetRandomValue(0, 1) == 0)) {
                    p.state = PeasantState::GOING_TO_RESOURCE;
                    p.carriedResource = ResourceType::WHEAT;
                    const int randIdx = GetRandomValue(0, static_cast<int>(farmPositions.size()) - 1);
                    p.targetPosition = {
                        farmPositions[randIdx].x + static_cast<float>(GetRandomValue(-20, 20)),
                        farmPositions[randIdx].y + static_cast<float>(GetRandomValue(-20, 20))
                    };
                } else if (scierieCount > 0) {
                    p.state = PeasantState::GOING_TO_RESOURCE;
                    p.carriedResource = ResourceType::WOOD;
                    p.targetPosition = {
                        scieriePos.x + static_cast<float>(GetRandomValue(-20, 20)),
                        scieriePos.y + static_cast<float>(GetRandomValue(-20, 20))
                    };
                } else if (carriereCount > 0) {
                    p.state = PeasantState::GOING_TO_RESOURCE;
                    p.carriedResource = ResourceType::STONE;
                    p.targetPosition = {
                        carrierePos.x + static_cast<float>(GetRandomValue(-20, 20)),
                        carrierePos.y + static_cast<float>(GetRandomValue(-20, 20))
                    };
                } else {
                    p.targetPosition = {
                        castlePos.x + static_cast<float>(GetRandomValue(-150, 150)),
                        castlePos.y + static_cast<float>(GetRandomValue(-150, 150))
                    };
                }
                break;

            case PeasantState::GOING_TO_RESOURCE:
                if (Vector2Distance(p.position, p.targetPosition) < 15.0f) {
                    p.state = PeasantState::GATHERING;
                    p.workTimer = 0.0f;
                }
                break;

            case PeasantState::GATHERING: {
                p.workTimer += dt;
                const float gatherSpeedFactor = (currentSeason == Season::ETE) ? 0.7f : 1.0f;
                if (p.workTimer >= (3.0f / gatherSpeedFactor)) {
                    p.carriedAmount = 15;
                    p.state = PeasantState::RETURNING_TO_BUILDING;

                    if (p.carriedResource == ResourceType::WOOD) {
                        p.targetPosition = {
                            scieriePos.x + static_cast<float>(GetRandomValue(-25, 25)),
                            scieriePos.y + static_cast<float>(GetRandomValue(-25, 25))
                        };
                    } else if (p.carriedResource == ResourceType::STONE) {
                        p.targetPosition = {
                            carrierePos.x + static_cast<float>(GetRandomValue(-25, 25)),
                            carrierePos.y + static_cast<float>(GetRandomValue(-25, 25))
                        };
                    } else {
                        p.targetPosition = {
                            castlePos.x + static_cast<float>(GetRandomValue(-25, 25)),
                            castlePos.y + static_cast<float>(GetRandomValue(-25, 25))
                        };
                    }
                }
                break;
            }

            case PeasantState::RETURNING_TO_BUILDING:
                if (Vector2Distance(p.position, p.targetPosition) < 15.0f) {
                    if (p.carriedResource == ResourceType::WOOD) {
                        wood += static_cast<int>(static_cast<float>(p.carriedAmount) * woodProdMultiplier);
                    } else if (p.carriedResource == ResourceType::STONE) {
                        stone += static_cast<int>(static_cast<float>(p.carriedAmount) * globalProdMultiplier);
                    } else if (p.carriedResource == ResourceType::WHEAT) {
                        wheat += static_cast<int>(static_cast<float>(p.carriedAmount) * wheatProdMultiplier);
                    }

                    p.carriedResource = ResourceType::NONE;
                    p.carriedAmount = 0;
                    p.state = PeasantState::IDLE;
                }
                break;

            case PeasantState::BUILDING_FARM:
                break;
        }

        // --- DÉPLACEMENT PHYSIQUE & ANIMATION ---
        const Vector2 dir = Vector2Subtract(p.targetPosition, p.position);
        const float dist = Vector2Length(dir);
        if (dist > 3.0f) {
            const float currentSpeed = p.speed * unitSpeedMultiplier;
            p.position = Vector2Add(p.position, Vector2Scale(Vector2Normalize(dir), currentSpeed * dt));
            p.animTimer += dt;
            if (p.animTimer >= 0.15f) {
                p.animTimer = 0.0f;
                p.currentFrame = (p.currentFrame + 1) % 4;
            }
            p.facingRight = (dir.x >= 0.0f);
        }
    }

    // --- 8. RECRUTEMENT AUTOMATIQUE ---
    if (alivePeasants < maxSupportedUnits) {
        peasantTimer += dt;
        if (peasantTimer >= 10.0f) {
            peasantTimer = 0.0f;
            Peasant newPeasant;
            newPeasant.position = castlePos;
            newPeasant.targetPosition = {
                castlePos.x + static_cast<float>(GetRandomValue(-100, 100)),
                castlePos.y + static_cast<float>(GetRandomValue(-100, 100))
            };
            newPeasant.speed = 55.0f;
            newPeasant.alive = true;
            newPeasant.selected = false;
            newPeasant.state = PeasantState::IDLE;
            newPeasant.carriedResource = ResourceType::NONE;
            newPeasant.carriedAmount = 0;
            newPeasant.workTimer = 0.0f;
            newPeasant.animTimer = 0.0f;
            newPeasant.currentFrame = 0;
            newPeasant.facingRight = true;
            peasants.push_back(newPeasant);
        }
    }
}