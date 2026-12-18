#ifndef UNIT_DATA_H
#define UNIT_DATA_H
#include <string>
#include <vector>
enum class UnitType {
    MILICIEN,
    ARCHER,
    LANCIER,
    CAVALIER,
    CATAPULTE,
    COUNT
};
struct UnitCost {
    int food = 0;
    int gold = 0;
    int wood = 0;
};
struct UnitInfo {
    UnitType type;
    std::string name;
    UnitCost cost;
};
class UnitDatabase {
public:
    [[nodiscard]] static const UnitInfo& GetInfo(UnitType type);
    [[nodiscard]] static const std::vector<UnitInfo>& GetAllUnits();
};

#endif
