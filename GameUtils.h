//
// Created by pmboulnois on 22/11/2026.
//

#ifndef UNTITLED2_GAMEUTILS_H
#define UNTITLED2_GAMEUTILS_H

#endif //UNTITLED2_GAMEUTILS_H
#pragma once
#include "EconomyManager.h"
#include "TechnologyData.h"
#include "RangedUnitData.h"
#include "CavalryUnitData.h"
const char* TechTypeToTreeId(TechnologyType type);
int GetTotalFood(int food, const EconomyManager& econ);
bool CanAffordTech(const TechnologyCost& cost, int gold, int wood, int stone, int totalFood);
void SpendResources(int costGold, int costWood, int costStone, int costFood,
                    int& gold, int& wood, int& stone, int& food);
void SpendTechCost(const TechnologyCost& cost, int& gold, int& wood, int& stone, int& food);
void SpendUnitCost(const UnitCost& cost, int& gold, int& wood, int& stone, int& food);
void SpendCavalryCost(const CavalryUnitCost& cost, int& gold, int& wood, int& stone, int& food);