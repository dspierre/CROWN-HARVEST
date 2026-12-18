//
// Created by pmboulnois on 04/12/2026.
//

#ifndef UNTITLED2_CHAOSBUILDGUARD_H
#define UNTITLED2_CHAOSBUILDGUARD_H

#endif //UNTITLED2_CHAOSBUILDGUARD_H
#pragma once
#include "ChaosBuildingsConfig.h"
#include <string>
namespace ChaosBuildGuard {
    inline bool CanConstructBuilding(const std::string& baseName, bool isChaos, std::string& outErrorMessage) {
        if (!isChaos) {
            outErrorMessage.clear();
            return true;
        }
        if (!ChaosBuildingsConfig::IsBuildingAllowedForChaos(baseName)) {
            outErrorMessage = "Batiment indisponible pour le Chaos : " + baseName;
            return false;
        }
        outErrorMessage.clear();
        return true;
    }

} // namespace ChaosBuildGuard