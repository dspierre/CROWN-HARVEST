//
// Created by pmboulnois on 08/12/2026.
//
#ifndef UNTITLED2_RANGEDINTERFACEMANAGERELFE_H
#define UNTITLED2_RANGEDINTERFACEMANAGERELFE_H

#include <array>
#include <functional>
#include <string>
#include <vector>
#include "RangedUnitDataElfe.h"
#include "raylib.h"

class ElfRangedInterfaceManager {
public:
    using RecruitCallback = std::function<void(ElfRangedUnitType, Vector2 spawnPos)>;
    using PointCallback   = std::function<void(Vector2 worldPos)>;

    ElfRangedInterfaceManager(int screenWidth, int screenHeight);
    ~ElfRangedInterfaceManager();

    void SetScreenSize(int screenWidth, int screenHeight);
    void LoadIcons(const std::string& folderPath);
    void UnloadIcons();

    void OpenAt(Vector2 buildingPos);
    void Close();
    [[nodiscard]] bool IsOpen() const { return isOpen_; }

    void Update(float dt);
    bool HandleInput(Vector2 mouse, int gold, int wood, int stone, int totalFood);
    void Draw(Vector2 mouse, int gold, int wood, int stone, int totalFood) const;

    void DrawWorldRallyPreview() const;
    void DrawWorldMarkers() const;

    void SetDeployedCount(int count) { deployedCount_ = count; }
    void SetOnRecruitCallback(RecruitCallback cb) { onRecruit_ = std::move(cb); }
    void SetOnRallyPointCallback(PointCallback cb) { onRally_ = std::move(cb); }
    void SetOnRetreatPointCallback(PointCallback cb) { onRetreat_ = std::move(cb); }
    void SetOnOrderRetreatCallback(std::function<void()> cb) { onOrderRetreat_ = std::move(cb); }

    void SetRallyPoint(Vector2 pos) { rallyPoint_ = pos; hasRallyPoint_ = true; }
    [[nodiscard]] Vector2 GetRallyPoint() const { return rallyPoint_; }
    [[nodiscard]] bool HasRallyPoint() const { return hasRallyPoint_; }

    void SetRetreatPoint(Vector2 pos) { retreatPoint_ = pos; hasRetreatPoint_ = true; }
    [[nodiscard]] Vector2 GetRetreatPoint() const { return retreatPoint_; }
    [[nodiscard]] bool HasRetreatPoint() const { return hasRetreatPoint_; }

    [[nodiscard]] ElfRangedUnitType GetLastSelectedType() const { return lastSelectedType_; }

private:
    struct QueueEntry {
        ElfRangedUnitType type = ElfRangedUnitType::ECLAIREUR_AETHELGARD;
        std::string name;
        float elapsed = 0.0f;
        float duration = 2.0f;
    };

    [[nodiscard]] Rectangle GetPanelRect() const;
    [[nodiscard]] Rectangle GetCardRect(int index) const;
    [[nodiscard]] Rectangle GetRallyButtonRect() const;
    [[nodiscard]] Rectangle GetRetreatPlaceButtonRect() const;
    [[nodiscard]] Rectangle GetRetreatOrderButtonRect() const;
    [[nodiscard]] Rectangle GetCloseButtonRect() const;

    void EnqueueUnit(const ElfRangedUnitInfo& info);
    void UpdateQueue(float dt);
    void DrawQueueBar(Rectangle panel) const;

    int screenWidth_ = 1280;
    int screenHeight_ = 720;
    bool isOpen_ = false;
    bool settingRallyMode_ = false;
    bool settingRetreatMode_ = false;
    bool iconsLoaded_ = false;

    int deployedCount_ = 0;
    float feedbackTimer_ = 0.0f;
    std::string feedbackMessage_;
    Vector2 pavilionPosition_{ 640.0f, 360.0f };

    Vector2 rallyPoint_{ 760.0f, 360.0f };
    bool hasRallyPoint_ = false;

    Vector2 retreatPoint_{ 340.0f, 520.0f };
    bool hasRetreatPoint_ = false;

    ElfRangedUnitType lastSelectedType_ = ElfRangedUnitType::ECLAIREUR_AETHELGARD;
    std::array<Texture2D, static_cast<size_t>(ElfRangedUnitType::COUNT)> icons_{};
    std::vector<QueueEntry> queue_;

    RecruitCallback onRecruit_;
    PointCallback onRally_;
    PointCallback onRetreat_;
    std::function<void()> onOrderRetreat_;
};

#endif // UNTITLED2_RANGEDINTERFACEMANAGERELFE_H