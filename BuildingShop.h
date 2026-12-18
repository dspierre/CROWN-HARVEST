#pragma once
#include "BuildingData.h"
#include "raylib.h"
#include <array>
#include <string>
#include <vector>

class BuildingShop {
public:
    BuildingShop(int screenWidth, int screenHeight);

    void Resize(int screenWidth, int screenHeight);

    void SetTexture(BuildingType type, Texture2D texture);
    void SetTextures(const std::array<Texture2D, static_cast<size_t>(BuildingType::COUNT)>& textures);
    void SetTextures(
        Texture2D maison,
        Texture2D archerie,
        Texture2D academie,
        Texture2D ecurie,
        Texture2D forge,
        Texture2D marche,
        Texture2D tourDef,
        Texture2D toursArcane,
        Texture2D ferme,
        Texture2D scierie,
        Texture2D carriere,
        Texture2D mine,
        Texture2D fabriqueDeSoie,
        Texture2D vigne,
        Texture2D plantationDeRoseaux
    );

    void SetUnlockedBuildings(bool millUnlocked, bool bakeryUnlocked);
    bool IsMillUnlocked() const;
    bool IsBakeryUnlocked() const;

    void SetNainCampaign(bool isNainCampaign);
    bool IsNainCampaign() const;

    void SetChaosFaction(bool isChaosFaction);
    bool IsChaosFaction() const;

    void SetChaosFavor(int favor);
    int GetChaosFavor() const;

    void SetBuildingLimitReached(const std::array<bool, static_cast<size_t>(BuildingType::COUNT)>& reached);
    void SetBuildingLimitReached(BuildingType type, bool reached);
    bool IsBuildingLimitReached(BuildingType type) const;

    void ShowAlert(const std::string& message, float duration = 2.5f);
    void ClearAlert();
    void UpdateAlert(float dt);
    bool HasActiveAlert() const;
    const std::string& GetAlertMessage() const;

    void Toggle();
    void SetOpen(bool open);
    bool IsOpen() const;
    void Close();

    BuildingType HandleInput(Vector2 mousePos, int& gold, int& wood, int& stone, int& food);
    void Draw(Vector2 mousePos);
    void Draw(Vector2 mousePos, int gold, int wood, int stone, int totalFood);
    void Draw(Vector2 mouse, int gold, int wood, int stone, int total_food) const;

private:
    bool m_chaosFaction = false;
    int m_chaosFavor = 0;
    bool isOpen = false;
    Rectangle panelBounds{};
    std::array<Texture2D, static_cast<size_t>(BuildingType::COUNT)> m_textures{};
    std::array<bool, static_cast<size_t>(BuildingType::COUNT)> m_limitReached{};
    bool m_millUnlocked = false;
    bool m_bakeryUnlocked = false;
    bool m_nainCampaign = false;
    std::string m_alertMessage;
    float m_alertTimer = 0.0f;
    float m_alertDuration = 2.5f;
};