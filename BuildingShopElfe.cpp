// BuildingShopElfe.h
#pragma once

#include "BuildingDataElfes.h"
#include "raylib.h"
#include <array>
#include <string>

class BuildingShopElfe {
public:
    BuildingShopElfe(int screenWidth, int screenHeight);

    void Resize(int screenWidth, int screenHeight);

    void SetTexture(ElfBuildingType type, const Texture2D& texture);
    void SetTextures(const std::array<Texture2D, static_cast<size_t>(ElfBuildingType::COUNT)>& textures);
    void SetTextures(
        const Texture2D& refugeArboricole,
        const Texture2D& pavillonArchersLongs,
        const Texture2D& sanctuaireSagesse,
        const Texture2D& enclosGrandsCerfs,
        const Texture2D& comptoirAube,
        const Texture2D& miradorSylvestre,
        const Texture2D& nexusEtoiles,
        const Texture2D& clairiereNourriciere,
        const Texture2D& atelierFaconneurs,
        const Texture2D& bosquetAncien,
        const Texture2D& veineMithril,
        const Texture2D& tisseranderieSylvestre,
        const Texture2D& vergerSeveDoree,
        const Texture2D& pressoirBaiesEtSeve
    );

    void SetUnlockedBuildings(bool pressUnlocked, bool bakeryUnlocked);
    bool IsPressUnlocked() const;
    bool IsBakeryUnlocked() const;

    void SetElfFaction(bool isElfFaction);
    bool IsElfFaction() const;

    void SetElfGrace(int grace);
    int GetElfGrace() const;

    void SetBuildingLimitReached(const std::array<bool, static_cast<size_t>(ElfBuildingType::COUNT)>& reached);
    void SetBuildingLimitReached(ElfBuildingType type, bool reached);
    bool IsBuildingLimitReached(ElfBuildingType type) const;

    void ShowAlert(const std::string& message, float duration = 2.5f);
    void ClearAlert();
    void UpdateAlert(float dt);
    bool HasActiveAlert() const;
    const std::string& GetAlertMessage() const;

    void Toggle();
    void SetOpen(bool open);
    bool IsOpen() const;
    void Close();

    ElfBuildingType HandleInput(Vector2 mousePos, int& gold, int& wood, int& stone, int& food);
    void Draw(Vector2 mousePos) const;
    void Draw(Vector2 mousePos, int gold, int wood, int stone, int totalFood) const;

private:
    bool m_elfFaction = true;
    int m_elfGrace = 0;
    bool isOpen = false;
    Rectangle panelBounds{};
    std::array<Texture2D, static_cast<size_t>(ElfBuildingType::COUNT)> m_textures{};
    std::array<bool, static_cast<size_t>(ElfBuildingType::COUNT)> m_limitReached{};
    bool m_pressUnlocked = false;
    bool m_bakeryUnlocked = false;
    std::string m_alertMessage;
    float m_alertTimer = 0.0f;
    float m_alertDuration = 2.5f;
};