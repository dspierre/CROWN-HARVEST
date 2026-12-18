//
// Created by pmboulnois on 04/12/2026.
//

#ifndef UNTITLED2_CHAOSMARAUDERINTERFACEMANAGER_H
#define UNTITLED2_CHAOSMARAUDERINTERFACEMANAGER_H

#endif //UNTITLED2_CHAOSMARAUDERINTERFACEMANAGER_H
//
// Created for Chaos Marauder Barracks UI
//
#ifndef CHAOS_MARAUDER_INTERFACE_MANAGER_H
#define CHAOS_MARAUDER_INTERFACE_MANAGER_H
#include <array>
#include <functional>
#include <string>
#include <vector>
#include "raylib.h"
#include "ChaosBarracksData.h"
using ChaosMarauderCost = UnitCost;
class ChaosMarauderInterfaceManager {
public:
    using RecruitCallback = std::function<void(ChaosMarauderType type, Vector2 spawnPos)>;
    using RallyPointCallback = std::function<void(Vector2 rallyPos)>;
    ChaosMarauderInterfaceManager(int screenWidth, int screenHeight);
    ~ChaosMarauderInterfaceManager();
    void SetOnRecruitCallback(RecruitCallback cb) { onRecruit_ = std::move(cb); }
    void SetOnRallyPointCallback(RallyPointCallback cb) { onRallyPoint_ = std::move(cb); }
    void SetScreenSize(int width, int height);
    void SetDeployedCount(int count) { deployedCount_ = count; }
    bool LoadCustomFont(const std::string& fontPath, int baseFontSize = 28);
    void UnloadCustomFont();
    void LoadIcons(const std::string& folderPath);
    void UnloadIcons();
    void OpenAt(Vector2 buildingPos);
    void Close();
    [[nodiscard]] bool IsOpen() const { return isOpen_ || openAnim_ > 0.005f; }
    [[nodiscard]] bool IsPickingRallyPoint() const { return pickingRallyPoint_; }
    [[nodiscard]] Vector2 GetSpawnPosition() const { return spawnPos_; }
    [[nodiscard]] Vector2 GetRallyPosition() const { return hasCustomRally_ ? rallyPos_ : spawnPos_; }
    bool HandleInput(Vector2 mouse, const int& gold, const int& wood, const int& stone, const int& totalFood);
    void Update(float dt);
    void Draw(Vector2 mouse, const int& gold, const int& wood, const int& stone, const int& totalFood) const;
    void DrawWorldOverlay(Vector2 mouse) const;
    void SetOpen(bool cond);
private:
    struct SparkParticle {
        Vector2 pos{ 0.0f, 0.0f };
        Vector2 vel{ 0.0f, 0.0f };
        float life = 0.0f;
        float maxLife = 0.5f;
        float size = 3.0f;
    };
    [[nodiscard]] static bool CanAfford(const ChaosMarauderCost& cost, int gold, int wood, int stone, int totalFood);
    void TriggerRecruit(int index, int gold, int wood, int stone, int totalFood);
    void SpawnRecruitEffects(const Rectangle& card, const Rectangle& btn);
    [[nodiscard]] Rectangle GetPanelRect(float animOffsetY) const;
    [[nodiscard]] Rectangle GetCloseButtonRect() const;
    [[nodiscard]] Rectangle GetRallyButtonRect() const;
    [[nodiscard]] Rectangle GetCardRect(int index, float animOffsetY) const;
    [[nodiscard]] static Rectangle GetActionButtonRect(const Rectangle& card);
    void DrawTextExSafe(const char* text, Vector2 pos, float fontSize, float spacing, Color color) const;
    void DrawCenteredTextSafe(const char* text, Rectangle box, float fontSize, Color color) const;
    void DrawWrappedDescriptionSafe(const std::string& text, float x, float y, float maxWidth, float fontSize, Color color) const;
    void DrawHoverTooltip(Vector2 mouse, const ChaosMarauderInfo& info, bool affordable) const;
    int screenWidth_ = 1280;
    int screenHeight_ = 720;
    bool isOpen_ = false;
    float openAnim_ = 0.0f;
    Vector2 buildingPos_ = { 0.0f, 0.0f };
    Vector2 spawnPos_ = { 0.0f, 0.0f };
    Vector2 rallyPos_ = { 0.0f, 0.0f };
    bool hasCustomRally_ = false;
    bool pickingRallyPoint_ = false;
    RecruitCallback onRecruit_;
    RallyPointCallback onRallyPoint_;
    Font customFont_{};
    bool hasCustomFont_ = false;
    int baseFontSize_ = 28;
    std::array<Texture2D, static_cast<size_t>(ChaosMarauderType::COUNT)> icons_{};
    bool iconsLoaded_ = false;
    int deployedCount_ = 0;
    std::string feedbackMessage_;
    float feedbackTimer_ = 0.0f;
    int lastRecruitedIndex_ = -1;
    float flashTimer_ = 0.0f;
    std::vector<SparkParticle> sparks_;
};

#endif // CHAOS_MARAUDER_INTERFACE_MANAGER_H