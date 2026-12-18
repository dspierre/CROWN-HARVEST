#pragma once

#include <string>
#include <unordered_map>
#include "SpellData.h"

struct SpellBalanceStats {
    float damage = 0.0f;
    float radius = 90.0f;
    float cooldown = 20.0f;
    float duration = 0.65f;

    bool hasDamage = false;
    bool hasRadius = false;
    bool hasCooldown = false;
    bool hasDuration = false;
};

class SpellBalance {
public:
    static bool LoadFromFile(const std::string& filePath);
    static void Reload();

    static SpellBalanceStats GetStats(SpellType type);
    static float GetDamage(SpellType type);
    static float GetRadius(SpellType type);
    static float GetCooldown(SpellType type);
    static float GetDuration(SpellType type);

private:
    static std::string m_lastPath;
    static std::unordered_map<std::string, SpellBalanceStats> m_fileStats;

    static std::string Trim(const std::string& str);
    static std::string ToUpper(const std::string& str);
    static std::string SpellTypeToKey(SpellType type);
};