#pragma once

#include "raylib.h"
#include "RangedUnitData.h"
#include <functional>
#include <string>
#include <vector>

class RangerInterfaceManager {
public:
    using RecruitCallback = std::function<void(RangedUnitType type, Vector2 spawnPos)>;
    using RallyCallback = std::function<void(Vector2 rallyPos)>;

    RangerInterfaceManager(int screenWidth, int screenHeight);

    void SetScreenSize(int screenWidth, int screenHeight);

    void SetNainCampaign(bool isNainCampaign) {
        isNainCampaign_ = isNainCampaign;
        if (isNainCampaign_) {
            isChaosCampaign_ = false;
            if (selectedUnitType_ == RangedUnitType::ARCHER ||
                selectedUnitType_ == RangedUnitType::LONGBOWMAN) {
                selectedUnitType_ = RangedUnitType::ARBALETRIER;
            }
        }
    }
    bool IsNainCampaign() const { return isNainCampaign_; }

    void SetChaosCampaign(bool isChaosCampaign) {
        isChaosCampaign_ = isChaosCampaign;
        if (isChaosCampaign_) {
            isNainCampaign_ = false;
            if (selectedUnitType_ == RangedUnitType::ARCHER ||
                selectedUnitType_ == RangedUnitType::LONGBOWMAN) {
                selectedUnitType_ = RangedUnitType::ECLAIREUR;
            }
        }
    }
    bool IsChaosCampaign() const { return isChaosCampaign_; }

    void OpenAt(Vector2 buildingPos);
    void Close();
    void ToggleAt(Vector2 buildingPos);
    bool IsOpen() const { return isOpen_; }

    void SetRecruitCallback(RecruitCallback cb) { onRecruit_ = std::move(cb); }
    void SetRallyCallback(RallyCallback cb) { onRally_ = std::move(cb); }

    RangedUnitType GetSelectedUnitType() const { return selectedUnitType_; }

    void UpdateFeedback(float dt);
    bool HandleInput(Vector2 mouse, int gold, int wood, int stone, int totalFood);
    void Draw(Vector2 mouse, int gold, int wood, int stone, int totalFood) const;

private:
    bool CanAfford(const UnitCost& cost, int gold, int wood, int stone, int totalFood) const;
    bool TrySelectAndRecruit(const RangedUnitInfo& info, int gold, int wood, int stone, int totalFood);

    std::vector<RangedUnitInfo> GetDisplayedUnits() const;
    std::string GetDisplayUnitName(const RangedUnitInfo& info) const;
    std::string GetDisplayUnitDescription(const RangedUnitInfo& info) const;

    Rectangle GetPanelRect() const;
    Rectangle GetCloseButtonRect() const;
    Rectangle GetRallyButtonRect() const;
    Rectangle GetCardRect(int index, int count) const;
    Rectangle GetRecruitButtonRect(const Rectangle& card) const;

    int screenWidth_ = 1280;
    int screenHeight_ = 720;
    bool isOpen_ = false;
    bool isNainCampaign_ = false;
    bool isChaosCampaign_ = false;
    bool settingRallyPoint_ = false;
    Vector2 buildingPos_{ 0.0f, 0.0f };
    Vector2 spawnPos_{ 0.0f, 0.0f };
    RangedUnitType selectedUnitType_ = RangedUnitType::ARCHER;
    std::string feedbackMessage_;
    bool feedbackError_ = false;
    float feedbackTimer_ = 0.0f;
    RecruitCallback onRecruit_;
    RallyCallback onRally_;
};