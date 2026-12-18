#pragma once

#include "raylib.h"
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

struct CouleurRGBA {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
};

struct RectUI {
    float x;
    float y;
    float w;
    float h;

    [[nodiscard]] bool Contient(float px, float py) const {
        return px >= x && px <= (x + w) && py >= y && py <= (y + h);
    }
};

enum class TypeDegat {
    PhysiqueAffaiblissement,
    MagiqueDrain,
    PhysiqueLourdZone,
    CorruptionZoneDebuff,
    PhysiqueMassifSiege,
    AbyssalZoneRalentissement,
    FeuBrulureZone,
    DestructionExecutionSiege,
    VeninCorruptionMajeure
};

struct DemonCarteData {
    std::string idTexture;
    std::string nom;
    int coutFaveurs = 180;
    std::string degatsIndicatifs;
    std::string typeDegatsLabel;
    std::string cibleIdeale;
    TypeDegat typeDegat = TypeDegat::PhysiqueAffaiblissement;
    int degatsBase = 40;
    int degatsSecondaires = 10;
    float bonusSpecial = 0.0f;
    CouleurRGBA couleurAccent{ 180, 75, 235, 255 };
};

class InterfaceDemonsChaos {
public:
    int& faveursDieuxSombres;
    int seuilOuverture = 180;
    bool fermerApresInvocation = false;

    std::string idIconeHud       = "hud_icon_autel_chaos";
    RectUI rectBoutonHud         = { 1400.0f, 16.0f, 82.0f, 62.0f };
    RectUI rectBoutonInvoquer    = { 32.0f, 434.0f, 200.0f, 34.0f };
    float tailleBoutonFermer    = 26.0f;

    CouleurRGBA couleurFondPanneau    = { 20, 16, 28, 225 };
    CouleurRGBA couleurBordureOr      = { 218, 175, 55, 255 };
    CouleurRGBA couleurCarteDispo     = { 38, 26, 58, 240 };
    CouleurRGBA couleurCarteBloquee   = { 24, 24, 30, 205 };
    CouleurRGBA couleurSelection      = { 255, 215, 90, 255 };
    CouleurRGBA couleurBoutonFermer   = { 140, 32, 48, 255 };
    CouleurRGBA couleurBoutonHudActif = { 52, 24, 82, 245 };

    std::vector<DemonCarteData> catalogue;

    explicit InterfaceDemonsChaos(int& refFaveurs);

    void MettreAJour();
    void Ouvrir();
    void Fermer();
    void Basculer();
    void SelectionnerIndex(std::size_t index);

    [[nodiscard]] bool EstDebloquee() const;
    [[nodiscard]] bool EstOuverte() const;
    [[nodiscard]] bool EstBoutonHudVisible() const;
    [[nodiscard]] bool PeutInvoquer(std::size_t index) const;
    [[nodiscard]] int FaveursManquantes(std::size_t index) const;
    [[nodiscard]] int CompterDemonsInvocables() const;

    [[nodiscard]] RectUI CalculerRectPanneau(int screenW, int screenH) const;
    [[nodiscard]] RectUI CalculerRectBoutonFermer(RectUI panneau) const;
    [[nodiscard]] static RectUI CalculerRectCarte(std::size_t index, RectUI zoneGrille, float espacement = 10.0f);

    bool ClicBoutonHud(float sourisX, float sourisY);
    bool ClicBoutonFermer(float sourisX, float sourisY, RectUI panneau);
    void SurvolSouris(float sourisX, float sourisY, RectUI zoneGrille);
    bool ClicSouris(float sourisX, float sourisY, RectUI zoneGrille);
    bool ClicBoutonInvoquer(float sourisX, float sourisY, DemonCarteData* outDemonInvoque = nullptr);
    bool TenterInvocation(std::size_t index, DemonCarteData* outDemonInvoque = nullptr);

    [[nodiscard]] const DemonCarteData& DemonSelectionne() const;
    [[nodiscard]] std::size_t IndexSelectionne() const;
    [[nodiscard]] std::size_t IndexSurvol() const;

    template <typename ExternalRect>
    [[nodiscard]] static RectUI DepuisRectExterne(const ExternalRect& r) {
        return RectUI{
            static_cast<float>(r.x),
            static_cast<float>(r.y),
            static_cast<float>(r.width),
            static_cast<float>(r.height)
        };
    }

    template <typename ExternalRect>
    [[nodiscard]] static ExternalRect VersRectExterne(const RectUI& r) {
        return ExternalRect{ r.x, r.y, r.w, r.h };
    }

    template <typename ExternalColor>
    [[nodiscard]] static ExternalColor VersCouleurExterne(const CouleurRGBA& c) {
        return ExternalColor{ c.r, c.g, c.b, c.a };
    }

private:
    std::size_t indexSelectionne_ = 0;
    std::size_t indexSurvol_ = static_cast<std::size_t>(-1);
    bool ouverte_ = false;
    bool dejaOuverteAutomatiquement_ = false;
    bool fermeeManuellement_ = false;

    void InitialiserCatalogue();
    [[nodiscard]] RectUI CalculerZoneGrille(RectUI panneau) const;
    [[nodiscard]] RectUI CalculerRectBoutonInvoquerZone(RectUI panneau, float colGaucheW) const;
};