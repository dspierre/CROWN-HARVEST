#include "UnitData.h"
#include <stdexcept>

namespace {
    const std::vector<UnitInfo> units = {
        {
            UnitType::MILICIEN,
            "Milicien",
            {60, 20, 0}
        },
        {
            UnitType::ARCHER,
            "Archer",
            {0, 45, 25}
        },
        {
            UnitType::LANCIER,
            "Lancier",
            {35, 15, 0}
        },
        {
            UnitType::CAVALIER,
            "Cavalier",
            {80, 60, 0}
        },
        {
            UnitType::CATAPULTE,
            "Catapulte",
            {0, 100, 0}
        }
    };
}

const UnitInfo& UnitDatabase::GetInfo(UnitType type) {
    size_t index = static_cast<size_t>(type);
    if (index >= units.size()) {
        throw std::out_of_range("UnitType invalide.");
    }
    return units[index];
}

const std::vector<UnitInfo>& UnitDatabase::GetAllUnits() {
    return units;
}