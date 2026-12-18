//
// Created by pmboulnois on 06/12/2026.
//

#ifndef UNTITLED2_ELFBUILDINGSHOP_H
#define UNTITLED2_ELFBUILDINGSHOP_H

#endif //UNTITLED2_ELFBUILDINGSHOP_H
// ElfBuildingShop.h
#pragma once

#include "BuildingDataElfes.h"
#include "raylib.h"
#include <array>
#include <string>
#include <vector>

class BuildingShopElfe {
public:
    BuildingShopElfe(int screenWidth, int screenHeight);

    void Resize(int screenWidth, int screenHeight);

    void SetTexture(ElfBuildingType type, Texture2D texture);
    void SetTextures(const std::array<Texture2D, static_cast<size_t>(ElfBuildingType::COUNT)>& textures);
    void SetTextures(
        Texture2D refugeArboricole,
        Texture2D pavillonArchersLongs,
        Texture2D sanctuaireSagesse,
        Texture2D enclosGrandsCerfs,
        Texture2D comptoirAube,
        Texture2D miradorSylvestre,
        Texture2D nexusEtoiles,
        Texture2D clairiereNourriciere,
        Texture2D atelierFaconneurs,
        Texture2D bosquetAncien,
        Texture2D veineMithril,
        Texture2D tisseranderieSylvestre,
        Texture2D vergerSeveDoree,
        Texture2D pressoirBaiesEtSeve,
        Texture2D fourPainsVoyage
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
    void Draw(Vector2 mousePos);
    void Draw(Vector2 mousePos, int gold, int wood, int stone, int totalFood);
    void Draw(Vector2 mouse, int gold, int wood, int stone, int total_food) const;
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