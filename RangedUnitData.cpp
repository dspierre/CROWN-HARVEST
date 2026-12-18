#include "RangedUnitData.h"
#include <stdexcept>

namespace {

constexpr float kRangeToPixels = 18.0f; // 15.0f -> 270 px, 24.0f -> 432 px
constexpr float kSpeedToPixels = 24.0f; // 4.0f  -> 96 px/s

RangedUnitInfo MakeUnit(
    RangedUnitType type,
    RangedFaction faction,
    std::string name,
    std::string description,
    UnitCost cost,
    int maxHealth,
    int damage,
    float armorPenetration,
    float rangeTiles,
    float attackCooldown,
    float moveSpeedTiles,
    int projectileSpeed = 560
) {
    const float rangePx = rangeTiles * kRangeToPixels;
    const float movePx = moveSpeedTiles * kSpeedToPixels;

    RangedUnitInfo info{};
    info.type = type;
    info.faction = faction;
    info.name = std::move(name);
    info.description = std::move(description);
    info.cost = cost;
    info.stats = {
        maxHealth,
        damage,
        armorPenetration,
        rangePx,
        attackCooldown,
        movePx,
        projectileSpeed
    };
    info.moveSpeed = movePx;
    info.attackCooldown = attackCooldown;
    info.range = rangePx;
    info.damage = static_cast<float>(damage);
    return info;
}

} // namespace

const std::vector<RangedUnitInfo>& RangedUnitDatabase::GetAllUnits() {
    static const std::vector<RangedUnitInfo> units = {
        MakeUnit(RangedUnitType::ARCHER, RangedFaction::HOMMES,
            "Archer", "Tireur polyvalent de base.",
            { 20, 0, 35, 30 }, 60, 12, 0.10f, 15.0f, 1.2f, 4.0f, 560),
        MakeUnit(RangedUnitType::LONGBOWMAN, RangedFaction::HOMMES,
            "Archer long (Longbowman)", "Tres longue portee.",
            { 45, 0, 60, 40 }, 65, 22, 0.35f, 24.0f, 2.2f, 3.5f, 640),
        MakeUnit(RangedUnitType::ARBALETRIER, RangedFaction::HOMMES,
            "Arbaletrier", "Bonne perforation d'armure.",
            { 50, 0, 45, 35 }, 75, 28, 0.65f, 18.0f, 3.0f, 3.5f, 620),
        MakeUnit(RangedUnitType::ECLAIREUR, RangedFaction::HOMMES,
            "Tirailleur / Eclaireur", "Rapide et mobile.",
            { 10, 0, 20, 35 }, 70, 18, 0.20f, 12.0f, 1.5f, 5.2f, 540),
        MakeUnit(RangedUnitType::ARQUEBUSIER, RangedFaction::HOMMES,
            "Arquebusier", "Degats bruts perforants.",
            { 85, 15, 30, 40 }, 65, 55, 0.85f, 16.0f, 4.5f, 3.2f, 780)
    };
    return units;
}

const RangedUnitInfo& RangedUnitDatabase::GetInfo(RangedUnitType type) {
    const auto& units = GetAllUnits();
    const size_t index = static_cast<size_t>(type);
    if (index >= units.size()) {
        throw std::out_of_range("Type d'unite a distance invalide");
    }
    return units[index];
}

std::vector<RangedUnitInfo> RangedUnitDatabase::GetUnitsForFaction(RangedFaction faction) {
    std::vector<RangedUnitInfo> result;
    switch (faction) {
        case RangedFaction::HOMMES:
            result.push_back(MakeUnit(RangedUnitType::ARCHER, faction, "Archer des Royaumes", "Milice humaine.", { 20, 0, 35, 30 }, 62, 13, 0.12f, 15.5f, 1.15f, 4.1f, 560));
            result.push_back(MakeUnit(RangedUnitType::LONGBOWMAN, faction, "Archer long royal", "Arc long.", { 45, 0, 60, 40 }, 66, 23, 0.35f, 24.5f, 2.15f, 3.6f, 640));
            result.push_back(MakeUnit(RangedUnitType::ARBALETRIER, faction, "Arbaletrier de garnison", "Carreau lourd.", { 50, 0, 45, 35 }, 78, 29, 0.65f, 18.0f, 2.9f, 3.5f, 620));
            result.push_back(MakeUnit(RangedUnitType::ARQUEBUSIER, faction, "Arquebusier d'Empire", "Poudre noire.", { 85, 15, 30, 40 }, 68, 56, 0.85f, 16.0f, 4.4f, 3.3f, 780));
            break;
        case RangedFaction::ELFES:
            result.push_back(MakeUnit(RangedUnitType::ARCHER, faction, "Archer sylvestre", "Cadence vive.", { 20, 0, 32, 28 }, 58, 14, 0.15f, 16.5f, 1.05f, 4.6f, 680));
            result.push_back(MakeUnit(RangedUnitType::LONGBOWMAN, faction, "Grand archer elfique", "Portee accrue.", { 45, 0, 55, 38 }, 62, 26, 0.42f, 26.5f, 2.0f, 4.1f, 720));
            result.push_back(MakeUnit(RangedUnitType::ECLAIREUR, faction, "Pisteur sylvestre", "Harcelement.", { 12, 0, 20, 32 }, 68, 20, 0.25f, 13.0f, 1.35f, 5.6f, 640));
            break;
        case RangedFaction::NAINS:
            result.push_back(MakeUnit(RangedUnitType::ARBALETRIER, faction, "Arbaletrier nain", "Acier nain.", { 50, 5, 45, 35 }, 85, 30, 0.70f, 18.0f, 2.9f, 3.3f, 520));
            result.push_back(MakeUnit(RangedUnitType::ARQUEBUSIER, faction, "Arquebusier nain", "Detonation.", { 85, 20, 30, 40 }, 75, 60, 0.90f, 16.5f, 4.3f, 3.1f, 760));
            result.push_back(MakeUnit(RangedUnitType::ECLAIREUR, faction, "Tirailleur des tunnels", "Soutien.", { 15, 5, 20, 35 }, 80, 20, 0.30f, 12.5f, 1.45f, 4.5f, 480));
            break;
        case RangedFaction::CHAOS:
            result.push_back(MakeUnit(RangedUnitType::ECLAIREUR, faction, "Pillard du Chaos", "Assaut rapide.", { 15, 0, 20, 35 }, 74, 22, 0.25f, 13.5f, 1.35f, 5.4f, 520));
            result.push_back(MakeUnit(RangedUnitType::ARBALETRIER, faction, "Arbaletrier des Ruines", "Perforant.", { 50, 0, 45, 35 }, 78, 32, 0.68f, 17.5f, 2.85f, 3.6f, 540));
            result.push_back(MakeUnit(RangedUnitType::ARQUEBUSIER, faction, "Tireur corrompu", "Zone / chaos.", { 85, 15, 30, 40 }, 70, 62, 0.88f, 16.5f, 4.35f, 3.4f, 650));
            break;
    }
    return result;
}

RangedUnitInfo RangedUnitDatabase::GetInfoForFaction(RangedFaction faction, RangedUnitType type) {
    const auto list = GetUnitsForFaction(faction);
    for (const auto& info : list) {
        if (info.type == type) {
            return info;
        }
    }
    RangedUnitInfo fallback = GetInfo(type);
    fallback.faction = faction;
    return fallback;
}