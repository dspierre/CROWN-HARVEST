#include "InterfaceDemonsChaos.h"

#include <algorithm>
#include <cmath>

InterfaceDemonsChaos::InterfaceDemonsChaos(int& refFaveurs)
    : faveursDieuxSombres(refFaveurs) {
    InitialiserCatalogue();
}

void InterfaceDemonsChaos::InitialiserCatalogue() {
    catalogue.clear();

    catalogue.push_back(DemonCarteData{
        "demon_azazel", "Azazel", 180,
        "45 dmg + 12 affaiblissement", "Physique + Affaiblissement", "Tirailleurs, isoles",
        TypeDegat::PhysiqueAffaiblissement, 45, 12, 0.15f, { 185, 55, 220, 255 }
    });

    catalogue.push_back(DemonCarteData{
        "demon_lilith", "Lilith", 195,
        "38 dmg + 18 drain", "Magique + Drain", "Cibles rapides, elites",
        TypeDegat::MagiqueDrain, 38, 18, 0.20f, { 220, 45, 130, 255 }
    });

    catalogue.push_back(DemonCarteData{
        "demon_asmodee", "Asmodee", 210,
        "62 dmg zone", "Physique Lourd + Zone", "Groupes d'infanterie",
        TypeDegat::PhysiqueLourdZone, 62, 24, 0.18f, { 195, 45, 185, 255 }
    });

    catalogue.push_back(DemonCarteData{
        "demon_belzebuth", "Belzebuth", 225,
        "34 dmg + 20 corruption", "Corruption + Zone Debuff", "Tours et lignes densees",
        TypeDegat::CorruptionZoneDebuff, 34, 20, 0.25f, { 110, 195, 65, 255 }
    });

    catalogue.push_back(DemonCarteData{
        "demon_behemoth", "Behemoth", 250,
        "95 dmg siege", "Physique Massif + Siege", "Fortifications et portes",
        TypeDegat::PhysiqueMassifSiege, 95, 35, 0.30f, { 215, 55, 45, 255 }
    });

    catalogue.push_back(DemonCarteData{
        "demon_leviathan", "Leviathan", 270,
        "70 dmg + ralentissement", "Abyssal + Ralentissement", "Vagues avancees",
        TypeDegat::AbyssalZoneRalentissement, 70, 22, 0.35f, { 75, 145, 235, 255 }
    });

    catalogue.push_back(DemonCarteData{
        "demon_moloch", "Moloch", 290,
        "85 dmg + 28 brulure", "Feu + Brulure Zone", "Masses ennemies",
        TypeDegat::FeuBrulureZone, 85, 28, 0.30f, { 245, 110, 30, 255 }
    });

    catalogue.push_back(DemonCarteData{
        "demon_abaddon", "Abaddon", 320,
        "120 dmg execution", "Destruction + Execution", "Cibles blessees et tours",
        TypeDegat::DestructionExecutionSiege, 120, 45, 0.40f, { 230, 35, 55, 255 }
    });

    catalogue.push_back(DemonCarteData{
        "demon_samael", "Samael", 350,
        "105 dmg + 32 venin", "Venin + Corruption Majeure", "Tous ennemis en zone",
        TypeDegat::VeninCorruptionMajeure, 105, 32, 0.45f, { 155, 50, 205, 255 }
    });
}

void InterfaceDemonsChaos::MettreAJour() {
    if (faveursDieuxSombres < seuilOuverture) {
        ouverte_ = false;
        dejaOuverteAutomatiquement_ = false;
        fermeeManuellement_ = false;
        return;
    }

    if (!dejaOuverteAutomatiquement_ && !fermeeManuellement_) {
        ouverte_ = true;
        dejaOuverteAutomatiquement_ = true;
    }
}

void InterfaceDemonsChaos::Ouvrir() {
    if (EstDebloquee()) {
        ouverte_ = true;
        fermeeManuellement_ = false;
    }
}

void InterfaceDemonsChaos::Fermer() {
    ouverte_ = false;
    fermeeManuellement_ = true;
}

void InterfaceDemonsChaos::Basculer() {
    if (ouverte_) {
        Fermer();
    } else {
        Ouvrir();
    }
}

void InterfaceDemonsChaos::SelectionnerIndex(std::size_t index) {
    if (!catalogue.empty() && index < catalogue.size()) {
        indexSelectionne_ = index;
    }
}

bool InterfaceDemonsChaos::EstDebloquee() const {
    return faveursDieuxSombres >= seuilOuverture;
}

bool InterfaceDemonsChaos::EstOuverte() const {
    return EstDebloquee() && ouverte_;
}

bool InterfaceDemonsChaos::EstBoutonHudVisible() const {
    return EstDebloquee();
}

bool InterfaceDemonsChaos::PeutInvoquer(std::size_t index) const {
    if (!EstDebloquee() || index >= catalogue.size()) {
        return false;
    }
    return faveursDieuxSombres >= catalogue[index].coutFaveurs;
}

int InterfaceDemonsChaos::FaveursManquantes(std::size_t index) const {
    if (index >= catalogue.size()) {
        return 0;
    }
    return std::max(0, catalogue[index].coutFaveurs - faveursDieuxSombres);
}

int InterfaceDemonsChaos::CompterDemonsInvocables() const {
    if (!EstDebloquee()) {
        return 0;
    }
    int total = 0;
    for (std::size_t i = 0; i < catalogue.size(); ++i) {
        if (PeutInvoquer(i)) {
            ++total;
        }
    }
    return total;
}

RectUI InterfaceDemonsChaos::CalculerRectPanneau(int screenW, int screenH) const {
    const float w = static_cast<float>(screenW > 400 ? screenW : 1280);
    const float h = static_cast<float>(screenH > 300 ? screenH : 720);
    const float panelW = std::clamp(w * 0.84f, 760.0f, 1220.0f);
    const float panelH = std::clamp(h * 0.82f, 520.0f, 760.0f);
    return RectUI{
        std::floor((w - panelW) * 0.5f),
        std::floor((h - panelH) * 0.5f),
        panelW,
        panelH
    };
}

RectUI InterfaceDemonsChaos::CalculerZoneGrille(RectUI panneau) const {
    constexpr float outerPad = 18.0f;
    constexpr float headerH = 64.0f;
    constexpr float colGap = 18.0f;
    const float leftW = std::floor((panneau.w - outerPad * 2.0f - colGap) * 0.62f);
    return RectUI{
        panneau.x + outerPad,
        panneau.y + headerH,
        leftW,
        std::max(120.0f, panneau.h - headerH - outerPad)
    };
}

RectUI InterfaceDemonsChaos::CalculerRectBoutonInvoquerZone(RectUI panneau, float colGaucheW) const {
    constexpr float outerPad = 18.0f;
    constexpr float colGap = 18.0f;
    constexpr float btnH = 44.0f;
    constexpr float footerHintH = 22.0f;
    const float rightX = panneau.x + outerPad + colGaucheW + colGap;
    const float rightW = std::max(160.0f, panneau.x + panneau.w - outerPad - rightX);
    return RectUI{
        rightX,
        panneau.y + panneau.h - outerPad - footerHintH - btnH,
        rightW,
        btnH
    };
}

RectUI InterfaceDemonsChaos::CalculerRectBoutonFermer(RectUI panneau) const {
    return RectUI{
        panneau.x + panneau.w - tailleBoutonFermer - 10.0f,
        panneau.y + 10.0f,
        tailleBoutonFermer,
        tailleBoutonFermer
    };
}

RectUI InterfaceDemonsChaos::CalculerRectCarte(std::size_t index, RectUI zoneGrille, float espacement) {
    constexpr std::size_t colonnes = 3;
    const std::size_t rangees = 3;
    const std::size_t col = index % colonnes;
    const std::size_t row = index / colonnes;

    const float carteW = std::max(
        90.0f,
        (zoneGrille.w - espacement * static_cast<float>(colonnes - 1)) / static_cast<float>(colonnes)
    );
    const float carteH = std::max(
        52.0f,
        (zoneGrille.h - espacement * static_cast<float>(rangees - 1)) / static_cast<float>(rangees)
    );

    return RectUI{
        zoneGrille.x + static_cast<float>(col) * (carteW + espacement),
        zoneGrille.y + static_cast<float>(row) * (carteH + espacement),
        carteW,
        carteH
    };
}

bool InterfaceDemonsChaos::ClicBoutonHud(float sourisX, float sourisY) {
    if (!EstBoutonHudVisible()) {
        return false;
    }
    if (rectBoutonHud.Contient(sourisX, sourisY)) {
        Basculer();
        return true;
    }
    return false;
}

bool InterfaceDemonsChaos::ClicBoutonFermer(float sourisX, float sourisY, RectUI panneau) {
    if (!EstOuverte()) {
        return false;
    }
    if (CalculerRectBoutonFermer(panneau).Contient(sourisX, sourisY)) {
        Fermer();
        return true;
    }
    return false;
}

void InterfaceDemonsChaos::SurvolSouris(float sourisX, float sourisY, RectUI zoneGrille) {
    indexSurvol_ = static_cast<std::size_t>(-1);
    for (std::size_t i = 0; i < catalogue.size(); ++i) {
        if (CalculerRectCarte(i, zoneGrille, 10.0f).Contient(sourisX, sourisY)) {
            indexSurvol_ = i;
            return;
        }
    }
}

bool InterfaceDemonsChaos::ClicSouris(float sourisX, float sourisY, RectUI zoneGrille) {
    for (std::size_t i = 0; i < catalogue.size(); ++i) {
        if (CalculerRectCarte(i, zoneGrille, 10.0f).Contient(sourisX, sourisY)) {
            indexSelectionne_ = i;
            return true;
        }
    }
    return false;
}

bool InterfaceDemonsChaos::ClicBoutonInvoquer(float sourisX, float sourisY, DemonCarteData* outDemonInvoque) {
    if (!EstOuverte() || catalogue.empty()) {
        return false;
    }
    if (rectBoutonInvoquer.Contient(sourisX, sourisY)) {
        return TenterInvocation(indexSelectionne_, outDemonInvoque);
    }
    return false;
}

bool InterfaceDemonsChaos::TenterInvocation(std::size_t index, DemonCarteData* outDemonInvoque) {
    if (index >= catalogue.size() || !PeutInvoquer(index)) {
        return false;
    }

    const DemonCarteData& demon = catalogue[index];
    faveursDieuxSombres -= demon.coutFaveurs;
    if (faveursDieuxSombres < 0) {
        faveursDieuxSombres = 0;
    }

    if (outDemonInvoque != nullptr) {
        *outDemonInvoque = demon;
    }
    if (fermerApresInvocation) {
        Fermer();
    }
    return true;
}

const DemonCarteData& InterfaceDemonsChaos::DemonSelectionne() const {
    if (catalogue.empty()) {
        static const DemonCarteData fallback{};
        return fallback;
    }
    const std::size_t safeIdx = std::min(indexSelectionne_, catalogue.size() - 1);
    return catalogue[safeIdx];
}

std::size_t InterfaceDemonsChaos::IndexSelectionne() const {
    if (catalogue.empty()) {
        return 0;
    }
    return std::min(indexSelectionne_, catalogue.size() - 1);
}

std::size_t InterfaceDemonsChaos::IndexSurvol() const {
    return indexSurvol_;
}