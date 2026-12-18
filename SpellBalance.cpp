//
// Created by pmboulnois on 24/11/2026.
//
#include "SpellBalance.h"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <unordered_map>
std::string SpellBalance::m_lastPath = "assets/balance/spells.balance";
std::unordered_map<std::string, SpellBalanceStats> SpellBalance::m_fileStats;
std::string SpellBalance::Trim(const std::string& str) {
    size_t start = 0;
    while (start < str.size() && std::isspace(static_cast<unsigned char>(str[start]))) {
        ++start;
    }
    size_t end = str.size();
    while (end > start && std::isspace(static_cast<unsigned char>(str[end - 1]))) {
        --end;
    }
    return str.substr(start, end - start);
}
std::string SpellBalance::ToUpper(const std::string& str) {
    std::string out = str;
    for (char& c : out) {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    return out;
}
std::string SpellBalance::SpellTypeToKey(SpellType type) {
    switch (type) {
        case SpellType::METEORES:             return "TEMPETE_METEORES";
        case SpellType::BLIZZARD:             return "BLIZZARD";
        case SpellType::BOUCLIER_ARCANIQUE:   return "BOUCLIER_ARCANIQUE";
        case SpellType::TRANSMUTATION_OR:     return "TRANSMUTATION_OR";
        case SpellType::SPECTRE:              return "INVOCATION_SPECTRE";
        case SpellType::CHAINE_ECLAIRS:       return "CHAINE_ECLAIRS";
        case SpellType::VORTEX:               return "VORTEX_TEMPOREL";
        case SpellType::MUR_FEU:              return "MUR_FEU";
        case SpellType::HATE_ARCANIQUE:       return "HATE_ARCANIQUE";
        case SpellType::MALEDICTION:          return "MALEDICTION";
        case SpellType::BRUME:                return "BRUME";
        case SpellType::PUITS_GRAVITE:        return "PUITS_GRAVITE";
        case SpellType::INVERSION_TEMPORELLE: return "INVERSION_TEMPORELLE";
        case SpellType::SIPHON_VITAL:         return "SIPHON_VITAL";
        case SpellType::NOVA_CRYOGENIQUE:     return "NOVA_CRYOGENIQUE";
        case SpellType::ESSAIM_SPECTRAL:      return "ESSAIM_SPECTRAL";
        case SpellType::RUNE_RESONANCE:       return "RUNE_RESONANCE";
        case SpellType::COUNT:
        default:                              return "";
    }
}

bool SpellBalance::LoadFromFile(const std::string& filePath) {
    m_lastPath = filePath;
    std::ifstream file(filePath);
    if (!file.is_open()) {
        return false;
    }

    m_fileStats.clear();
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        const size_t commentPos = line.find_first_of("#;");
        if (commentPos != std::string::npos) {
            line = line.substr(0, commentPos);
        }
        line = Trim(line);
        if (line.empty()) {
            continue;
        }
        const size_t eqPos = line.find('=');
        if (eqPos == std::string::npos) {
            continue;
        }
        const std::string left = Trim(line.substr(0, eqPos));
        const std::string right = Trim(line.substr(eqPos + 1));
        const size_t dotPos = left.find('.');
        if (dotPos == std::string::npos) {
            continue;
        }
        const std::string spellKey = ToUpper(Trim(left.substr(0, dotPos)));
        const std::string statName = Trim(left.substr(dotPos + 1));
        const float value = static_cast<float>(std::atof(right.c_str()));
        SpellBalanceStats& entry = m_fileStats[spellKey];
        if (statName == "damage") {
            entry.damage = (value > 0.0f) ? value : 0.0f;
            entry.hasDamage = true;
        } else if (statName == "radius") {
            entry.radius = (value > 0.0f) ? value : 0.0f;
            entry.hasRadius = true;
        } else if (statName == "cooldown") {
            entry.cooldown = (value > 0.0f) ? value : 0.0f;
            entry.hasCooldown = true;
        } else if (statName == "duration") {
            entry.duration = (value > 0.0f) ? value : 0.01f;
            entry.hasDuration = true;
        }
    }
    return true;
}
void SpellBalance::Reload() {
    if (!m_lastPath.empty()) {
        LoadFromFile(m_lastPath);
    }
}
SpellBalanceStats SpellBalance::GetStats(SpellType type) {
    const SpellInfo& info = SpellDatabase::GetInfo(type);
    float baseDamage = (info.damage > 0.0f) ? info.damage : 0.0f;
    if (baseDamage <= 0.0f) {
        const float dDirect = (info.directDamage > 0.0f) ? info.directDamage : 0.0f;
        const float dPerSec = (info.damagePerSecond > 0.0f) ? info.damagePerSecond : 0.0f;
        baseDamage = (dDirect > dPerSec) ? dDirect : dPerSec;
    }
    SpellBalanceStats stats;
    stats.damage   = baseDamage;
    stats.radius   = (info.radius > 0.0f) ? info.radius : 90.0f;
    stats.cooldown = (info.cooldown > 0.0f) ? info.cooldown : 0.0f;
    stats.duration = (info.duration > 0.0f) ? info.duration : ((type == SpellType::MUR_FEU) ? 1.4f : 0.65f);
    const std::string key = SpellTypeToKey(type);
    if (!key.empty()) {
        const auto it = m_fileStats.find(key);
        if (it != m_fileStats.end()) {
            const SpellBalanceStats& fileEntry = it->second;
            if (fileEntry.hasDamage) {
                stats.damage = fileEntry.damage;
            }
            if (fileEntry.hasRadius) {
                stats.radius = fileEntry.radius;
            }
            if (fileEntry.hasCooldown) {
                stats.cooldown = fileEntry.cooldown;
            }
            if (fileEntry.hasDuration) {
                stats.duration = fileEntry.duration;
            }
        }
    }

    return stats;
}

float SpellBalance::GetDamage(SpellType type) {
    return GetStats(type).damage;
}

float SpellBalance::GetRadius(SpellType type) {
    return GetStats(type).radius;
}

float SpellBalance::GetCooldown(SpellType type) {
    return GetStats(type).cooldown;
}

float SpellBalance::GetDuration(SpellType type) {
    return GetStats(type).duration;
}