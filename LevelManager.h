#pragma once

#include <algorithm>
#include <string>
#include <vector>
#include "raylib.h"
#include "Types.h"

enum class BonusType {
    BONUS_GOLD,
    ATTACK_SPEED,
    LIVES,
    TOWER_COST_REDUCTION,
    DAMAGE_BOOST
};

struct IntermissionOption {
    int id = 0;
    std::string textTemplate;
    BonusType type = BonusType::BONUS_GOLD;
    int baseValue = 0;
    int calculatedValue = 0;
};

struct ProceduralIntermissionData {
    std::string title;
    std::string lore1;
    std::string lore2;
    std::string recapText;
    IntermissionOption optionA;
    IntermissionOption optionB;
    IntermissionOption optionC;
};

class LevelManager {
public:
    LevelManager();

    void LoadLevel(int levelNum);
    void StartNextWave();
    void Update(float dt, std::vector<Enemy>& activeEnemies, const std::vector<Vector2>& waypoints);

    ProceduralIntermissionData GenerateRandomIntermission(int enemiesKilled, int goldEarned) const;
    const ProceduralIntermissionData& GetOrGenerateIntermission();
    void ApplyBonusAndContinue(BonusType type, int bonusValue, int& gold, int& lives);
    bool IsLevelFinished() const;
    void HandleAndDrawIntermission(Vector2 mouse, int screenWidth, int screenHeight, int& gold, int& lives);

    int GetStartingGold() const { return m_currentLevelData.startingGold; }
    int GetCurrentWave() const { return m_currentWave; }
    int GetCurrentWaveIndex() const { return m_currentWave; }
    int GetTotalWaves() const { return static_cast<int>(m_currentLevelData.waves.size()); }
    bool IsWaveInProgress() const { return m_waveInProgress; }
    bool IsIntermissionActive() const { return m_waitingForIntermission; }
    bool IsWaitingForIntermission() const { return m_waitingForIntermission; }

    // Getters des bonus cumulés (en pourcentage)
    int GetAttackSpeedBonusPercent() const { return m_attackSpeedBonusPercent; }
    int GetTowerCostReductionPercent() const { return m_towerCostReductionPercent; }
    int GetDamageBoostPercent() const { return m_damageBoostPercent; }

    // Multiplicateurs prêts à l'emploi pour les tours et l'économie
    float GetAttackSpeedMultiplier() const {
        return 1.0f + (static_cast<float>(m_attackSpeedBonusPercent) / 100.0f);
    }

    float GetDamageMultiplier() const {
        return 1.0f + (static_cast<float>(m_damageBoostPercent) / 100.0f);
    }

    float GetTowerCostMultiplier() const {
        const int clampedReduction = std::clamp(m_towerCostReductionPercent, 0, 80);
        return 1.0f - (static_cast<float>(clampedReduction) / 100.0f);
    }

    void GetCurrentLevelData();

private:
    LevelData m_currentLevelData;
    int m_currentWave = 0;
    float m_spawnTimer = 0.0f;
    int m_enemiesSpawnedInCurrentWave = 0;
    bool m_waveInProgress = false;
    bool m_waitingForIntermission = false;
    int m_lastWaveGoldEarned = 0;
    int m_lastWaveSkeletonsKilled = 0;
    int m_lastWaveTotalEnemies = 0;
    bool m_intermissionGenerated = false;
    ProceduralIntermissionData m_currentIntermissionData;

    int m_attackSpeedBonusPercent = 0;
    int m_towerCostReductionPercent = 0;
    int m_damageBoostPercent = 0;
};