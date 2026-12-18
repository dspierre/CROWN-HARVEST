
//
// Created by pmboulnois on 17/12/2026.
//
#include <algorithm>
#include <array>
#include <cmath>
#include <memory>
#include <set>
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include "NexusElfiqueApp.h"
#include "EcranSelectionPeuple.h"
#include "raylib.h"
#include "raymath.h"
#include "GameState.h"
#include "AssetStore.h"
#include "GameInputController.h"
#include "GameWorldRenderer.h"
#include "Environment.h"
#include "TowerManager.h"
#include "TowerPlacementRule.h"
#include "EnemyManager.h"
#include "LevelManager.h"
#include "HUD.h"
#include "Menu.h"
#include "BuildingShop.h"
#include "BuildingSystem.h"
#include "BuildingData.h"
#include "BuildingDataElfes.h"
#include "BuildingSystemElfe.h"
#include "BuildingInterfaceManagerElfe.h"
#include "UnitSystem.h"
#include "EconomyManager.h"
#include "PeasantManager.h"
#include "BuildingInterfaceManager.h"
#include "EconomyBridge.h"
#include "PeasantOrderPanel.h"
#include "MarketManager.h"
#include "SpellData.h"
#include "SpellSystem.h"
#include "SpellInterfaceManager.h"
#include "SpellGameController.h"
#include "ArcaneWorldController.h"
#include "RangedUnitData.h"
#include "RangedUnitSystem.h"
#include "RangedUnitRenderer.h"
#include "RangerInterfaceManager.h"
#include "RangedInterfaceManagerElfe.h"
#include "RangedSquadControllerElfe.h"
#include "CavalryUnitData.h"
#include "CavalryUnitSystem.h"
#include "CavalryUnitRenderer.h"
#include "CavalryInterfaceManager.h"
#include "ChaosBarracksData.h"
#include "ChaosMarauderSystem.h"
#include "ChaosMarauderRenderer.h"
#include "ChaosMarauderInterfaceManager.h"
#include "FactionTechResolver.h"
#include "ChaosMaterialBar.h"
#include "ChaosInvocationController.h"
#include "InterfaceDemonsChaos.h"
#include "TechnologyData.h"
#include "technologyTree.h"
#include "TechnologyShop.h"
#include "TechnologyTreeView.h"
#include "ResearchManager.h"
#include "TechnologyEffects.h"
#include "CompterLignes.h"
#include "CalendrierSurvieSystem.h"
#include "CavalryInterfaceElfe.h"
#include "CavalryUnitSystemElfe.h"
#include "EcranAccueilMenu.h"
#include "ChaineEconomiqueNourriture.h"
#include "NainCampaignSystem.h"
#include "InterfaceCampagneNain.h"
#include "NexusElfiqueApp.h"

class NexusElfiqueApp;

namespace {
BuildingSystem buildingSystem;
BuildingSystemElfe buildingSystemElfe;
BuildingInterfaceManagerElfe elfBuildingInterface;
ElfRangedInterfaceManager elfRangedInterface(1920, 1080);
ElfRangedSquadController elfRangedSquad;
UnitSystem unitSystem;
EconomyManager economyManager;
PeasantManager peasantManager;
BuildingInterfaceManager buildingInterfaceManager;
SpellSystem spellSystem;
SpellInterfaceManager spellInterfaceManager;
ArcaneWorldController arcaneWorldController;
EconomyBridge economyBridge;
PeasantOrderPanel peasantOrderPanel;
ChaineEconomiqueNourriture chaineEconomie;
NainCampaignSystem nainSystem;
InterfaceCampagneNain interfaceNain;
ChaosMarauderSystem chaosMarauderSystem;
ChaosMarauderRenderer chaosMarauderRenderer;
ChaosMarauderInterfaceManager chaosMarauderInterface(1920, 1080);
ChaosMaterials chaosMaterials;
ChaosMaterialBar chaosMaterialBar;
ChaosInvocationController chaosInvocationController(chaosMaterials.faveursDieuxSombres);
SelectionPeuple::Peuple g_peupleActif = SelectionPeuple::Peuple::HOMMES;
bool* g_elfShopOpenPtr = nullptr;
bool g_elfArcherBuildingPendingOpen = false;
Vector2 g_elfArcherBuildingPos{ 0.0f, 0.0f };

bool EstBatimentArcherElfe(const ElfBuildingInfo& info) {
    return info.name.find("Archer") != std::string::npos ||
           info.name.find("Ranger") != std::string::npos ||
           info.name.find("Pavillon") != std::string::npos;
}
    int researchManagerId = 0;
Vector2 CalculerPositionSpawnDecalee(Vector2 basePos, int indexUnite) {
    constexpr float rayonOffset = 22.0f;
    const float angle = static_cast<float>(indexUnite) * 1.15f;
    return Vector2{
        basePos.x + std::cos(angle) * rayonOffset,
        basePos.y + std::sin(angle) * rayonOffset
    };
}
SelectionPeuple::Peuple ExecuterSelectionPeuple(float largeur, float hauteur) {
    const unsigned int largU = largeur > 0.0f ? static_cast<unsigned int>(largeur) : 1920U;
    const unsigned int hautU = hauteur > 0.0f ? static_cast<unsigned int>(hauteur) : 1080U;
    sf::RenderWindow fenetreSelection(
        sf::VideoMode(largU, hautU),
        "Couronne & Moisson — Choix du Peuple"
    );
    fenetreSelection.setFramerateLimit(60);
    EcranSelectionPeuple ecranSelection;
    ecranSelection.Initialiser(static_cast<float>(largU), static_cast<float>(hautU));
    bool partieLancee = false;
    bool clicPrecedent = false;
    sf::Clock horloge;
    while (fenetreSelection.isOpen() && !partieLancee) {
        sf::Event evenement{};
        while (fenetreSelection.pollEvent(evenement)) {
            if (evenement.type == sf::Event::Closed) {
                fenetreSelection.close();
                return SelectionPeuple::Peuple::HOMMES;
            }
        }
        const float dt = horloge.restart().asSeconds();
        const sf::Vector2i pixelSouris = sf::Mouse::getPosition(fenetreSelection);
        const sf::Vector2f posSouris = fenetreSelection.mapPixelToCoords(pixelSouris);
        const bool clicActuel = sf::Mouse::isButtonPressed(sf::Mouse::Left);
        const bool clicGaucheJustePresse = clicActuel && !clicPrecedent;
        clicPrecedent = clicActuel;
        if (ecranSelection.MettreAJour(posSouris, clicGaucheJustePresse, dt)) {
            partieLancee = true;
        }
        fenetreSelection.clear(sf::Color(12, 12, 10));
        ecranSelection.Dessiner(fenetreSelection);
        fenetreSelection.display();
    }
    const SelectionPeuple::Peuple peupleChoisi = ecranSelection.GetPeupleSelectionne();
    if (fenetreSelection.isOpen()) {
        fenetreSelection.close();
    }
    return peupleChoisi;
}
int DeterminerNiveauCampagne(SelectionPeuple::Peuple peuple, const GameState& state) {
    if (state.campaignConfig.levelStartId > 0) {
        return state.campaignConfig.levelStartId;
    }
    switch (peuple) {
        case SelectionPeuple::Peuple::HOMMES:
            return 1;
        case SelectionPeuple::Peuple::ELFES:
            return 2;
        case SelectionPeuple::Peuple::NAINS:
            return 3;
        case SelectionPeuple::Peuple::CHAOS:
            return 4;
        default:
            return 1;
    }
}
int NormaliserIdNiveau(int idBrut, int fallback) {
    if (idBrut <= 0) {
        return std::max(1, fallback);
    }
    return idBrut;
}
void InitialiserMateriauxChaos(
    const GameState& state,
    int faveursInitiales = 50,
    int cranesInitiaux = 0,
    int seuilDemon = 180
) {
    chaosMaterials.orRessource = std::max(0, state.gold);
    chaosMaterials.bois = std::max(0, state.wood);
    chaosMaterials.pierre = std::max(0, state.stone);
    chaosMaterials.cranes = std::max(0, cranesInitiaux);
    chaosMaterials.faveursDieuxSombres = std::max(0, faveursInitiales);
    chaosMaterials.seuilInvocationDemon = std::max(1, seuilDemon);
}
void ConfigurerContexteChaos(GameState& state, int& niveauCampagne) {
    if (niveauCampagne <= 0) {
        niveauCampagne = 4;
    }
    state.campaignConfig.allowCavalry = true;
    InitialiserMateriauxChaos(state, 50, 0, 180);
    state.TriggerLimitBanner(("Campagne du Chaos — Bataille #" + std::to_string(niveauCampagne)).c_str());
}
void SynchroniserSystemeChaos(bool isChaosFaction, bool& chaosInitialise) {
    if (!isChaosFaction) {
        if (chaosInitialise) {
            chaosMarauderSystem.Clear();
            chaosMarauderInterface.Close();
            chaosInitialise = false;
        }
        return;
    }
    chaosInitialise = true;
}
void SynchroniserSystemeNain(
    const GameState& state,
    bool& nainInitialise,
    RangerInterfaceManager* rangerInterfaceManager = nullptr
);
void SynchroniserSystemeNain(
    const GameState& state,
    bool& nainInitialise,
    RangerInterfaceManager* rangerInterfaceManager
) {
    const bool isNain = state.IsNainCampaign();
    if (rangerInterfaceManager != nullptr) {
        rangerInterfaceManager->SetNainCampaign(isNain);
    }
    if (!isNain) {
        if (nainInitialise) {
            nainSystem.Clear();
            interfaceNain.FermerTout();
            nainInitialise = false;
        }
        return;
    }
    if (!nainInitialise) {
        nainSystem.InitialiserUnitesDefaut(
            static_cast<float>(state.screenWidth),
            static_cast<float>(state.screenHeight)
        );
        nainInitialise = true;
    }
}
void GererSelectionEnginSiegeAuClic(Vector2 mouse) {
    if (!nainSystem.enginsSiege.empty()) {
        int indexTrouve = -1;
        float meilleureDistance = 36.0f;
        for (size_t i = 0; i < nainSystem.enginsSiege.size(); ++i) {
            const float d = Vector2Distance(mouse, nainSystem.enginsSiege[i].position);
            if (d <= meilleureDistance) {
                meilleureDistance = d;
                indexTrouve = static_cast<int>(i);
            }
        }
        if (indexTrouve >= 0) {
            nainSystem.SelectionnerEnginSiege(indexTrouve);
        }
    }
}
void DessinerFenetreBatimentsElfes(
    GameState& state,
    BuildingSystemElfe& elfSys,
    BuildingInterfaceManagerElfe& elfUi,
    bool& menuOuvert
) {
    if (!menuOuvert) {
        return;
    }
    const auto& buildings = ElfBuildingDatabase::GetAllBuildings();
    if (buildings.empty()) {
        return;
    }
    const float sw = static_cast<float>(state.screenWidth);
    const float sh = static_cast<float>(state.screenHeight);
    const Vector2 mouse = GetMousePosition();
    const bool clicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    DrawRectangle(0, 0, state.screenWidth, state.screenHeight, Color{ 0, 0, 0, 145 });
    const float panelW = std::min(1220.0f, sw - 48.0f);
    const float panelH = std::min(760.0f, sh - 48.0f);
    const float panelX = (sw - panelW) * 0.5f;
    const float panelY = (sh - panelH) * 0.5f;
    const Rectangle panelRect{ panelX, panelY, panelW, panelH };
    DrawRectangleRounded(panelRect, 0.03f, 8, Color{ 16, 26, 22, 248 });
    DrawRectangleRoundedLines(panelRect, 0.03f, 8, Color{ 195, 152, 52, 255 });
    DrawText(
        "Bâtiments & Infrastructures — Elfes",
        static_cast<int>(panelX + 20.0f),
        static_cast<int>(panelY + 14.0f),
        26,
        Color{ 235, 192, 68, 255 }
    );
    const Rectangle closeRect{ panelX + panelW - 48.0f, panelY + 12.0f, 34.0f, 34.0f };
    const bool hoverClose = CheckCollisionPointRec(mouse, closeRect);
    DrawRectangleRounded(closeRect, 0.2f, 6, hoverClose ? Color{ 185, 55, 45, 255 } : Color{ 130, 42, 35, 230 });
    DrawRectangleRoundedLines(closeRect, 0.2f, 6, Color{ 210, 165, 65, 255 });
    DrawText("X", static_cast<int>(closeRect.x + 11.0f), static_cast<int>(closeRect.y + 7.0f), 20, RAYWHITE);
    if ((clicked && hoverClose) || IsKeyPressed(KEY_ESCAPE)) {
        menuOuvert = false;
        elfUi.SetMenuVisible(false);
        return;
    }
    constexpr int cols = 4;
    const float gridTop = panelY + 58.0f;
    const float gridBottom = panelY + panelH - 18.0f;
    const float gridLeft = panelX + 18.0f;
    const float gridRight = panelX + panelW - 18.0f;
    constexpr float gapX = 12.0f;
    constexpr float gapY = 12.0f;
    const int rows = static_cast<int>((buildings.size() + cols - 1) / cols);
    const float cardW = ((gridRight - gridLeft) - gapX * static_cast<float>(cols - 1)) / static_cast<float>(cols);
    const float cardH = std::max(138.0f, ((gridBottom - gridTop) - gapY * static_cast<float>(rows - 1)) / static_cast<float>(rows));
    BeginScissorMode(
        static_cast<int>(gridLeft),
        static_cast<int>(gridTop),
        static_cast<int>(gridRight - gridLeft),
        static_cast<int>(gridBottom - gridTop)
    );
    for (size_t i = 0; i < buildings.size(); ++i) {
        const auto& info = buildings[i];
        const int col = static_cast<int>(i) % cols;
        const int row = static_cast<int>(i) / cols;
        const float cx = gridLeft + static_cast<float>(col) * (cardW + gapX);
        const float cy = gridTop + static_cast<float>(row) * (cardH + gapY);
        const Rectangle card{ cx, cy, cardW, cardH };
        const bool hovered = CheckCollisionPointRec(mouse, card);
        const bool isSelected = elfUi.HasSelectedBuildingType() && elfUi.GetSelectedBuildingType() == info.type;
        const bool canBuildMore = elfSys.CanBuildMoreOfType(info.type);
        const bool enoughResources =
            state.wood >= info.cost.wood &&
            state.stone >= info.cost.stone &&
            state.gold >= info.cost.gold &&
            state.food >= info.cost.food;
        const bool canConstruct = canBuildMore && enoughResources;
        DrawRectangleRounded(
            card,
            0.06f,
            6,
            hovered ? Color{ 28, 44, 38, 245 } : Color{ 20, 32, 28, 235 }
        );
        DrawRectangleRoundedLines(
            card,
            0.06f,
            6,
            isSelected ? GOLD : (hovered ? Color{ 115, 195, 235, 255 } : Color{ 62, 92, 82, 220 })
        );
        const Rectangle iconBox{ cx + 10.0f, cy + 10.0f, 34.0f, 34.0f };
        if (info.HasTexture()) {
            Rectangle src{ 0.0f, 0.0f, static_cast<float>(info.texture.width), static_cast<float>(info.texture.height) };
            DrawTexturePro(info.texture, src, iconBox, { 0.0f, 0.0f }, 0.0f, WHITE);
        } else {
            DrawRectangleRounded(iconBox, 0.18f, 6, info.placeholderColor);
            DrawRectangleRoundedLines(iconBox, 0.18f, 6, RAYWHITE);
            const std::string tag = info.name.size() >= 2 ? info.name.substr(0, 2) : info.name;
            DrawText(tag.c_str(), static_cast<int>(iconBox.x + 8.0f), static_cast<int>(iconBox.y + 9.0f), 14, RAYWHITE);
        }
        DrawText(
            info.name.c_str(),
            static_cast<int>(cx + 52.0f),
            static_cast<int>(cy + 14.0f),
            16,
            Color{ 240, 198, 72, 255 }
        );
        float textY = cy + 48.0f;
        if (info.isUnique) {
            DrawText(
                canBuildMore ? "Unique (1/1)" : "Unique (1/1 — Construit)",
                static_cast<int>(cx + 10.0f),
                static_cast<int>(textY),
                12,
                canBuildMore ? Color{ 95, 215, 235, 255 } : Color{ 235, 105, 95, 255 }
            );
            textY += 16.0f;
        }
        DrawText(
            info.shortDescription.c_str(),
            static_cast<int>(cx + 10.0f),
            static_cast<int>(textY),
            12,
            Color{ 205, 215, 210, 255 }
        );
        const float costY = cy + cardH - 54.0f;
        float costX = cx + 10.0f;
        if (info.cost.wood > 0) {
            const std::string txt = "Bois:" + std::to_string(info.cost.wood);
            DrawText(txt.c_str(), static_cast<int>(costX), static_cast<int>(costY), 12, state.wood >= info.cost.wood ? Color{ 225, 175, 85, 255 } : RED);
            costX += static_cast<float>(MeasureText(txt.c_str(), 12)) + 10.0f;
        }
        if (info.cost.stone > 0) {
            const std::string txt = "Pierre:" + std::to_string(info.cost.stone);
            DrawText(txt.c_str(), static_cast<int>(costX), static_cast<int>(costY), 12, state.stone >= info.cost.stone ? Color{ 195, 205, 215, 255 } : RED);
            costX += static_cast<float>(MeasureText(txt.c_str(), 12)) + 10.0f;
        }
        if (info.cost.gold > 0) {
            const std::string txt = "Or:" + std::to_string(info.cost.gold);
            DrawText(txt.c_str(), static_cast<int>(costX), static_cast<int>(costY), 12, state.gold >= info.cost.gold ? GOLD : RED);
            costX += static_cast<float>(MeasureText(txt.c_str(), 12)) + 10.0f;
        }
        if (info.cost.food > 0) {
            const std::string txt = "Nourr:" + std::to_string(info.cost.food);
            DrawText(txt.c_str(), static_cast<int>(costX), static_cast<int>(costY), 12, state.food >= info.cost.food ? Color{ 95, 215, 125, 255 } : RED);
        }
        const Rectangle btnRect{ cx + 10.0f, cy + cardH - 34.0f, cardW - 20.0f, 26.0f };
        const bool hoverBtn = CheckCollisionPointRec(mouse, btnRect);
        Color btnColor = !canConstruct
            ? Color{ 55, 70, 62, 200 }
            : (hoverBtn ? Color{ 72, 205, 118, 255 } : Color{ 56, 168, 96, 240 });
        DrawRectangleRounded(btnRect, 0.16f, 6, btnColor);
        const char* btnLabel = !canBuildMore ? "Déjà construit" : (!enoughResources ? "Ressources insuffisantes" : "Construire");
        const int labelW = MeasureText(btnLabel, 14);
        DrawText(
            btnLabel,
            static_cast<int>(btnRect.x + (btnRect.width - static_cast<float>(labelW)) * 0.5f),
            static_cast<int>(btnRect.y + 6.0f),
            14,
            canConstruct ? Color{ 12, 24, 16, 255 } : LIGHTGRAY
        );
        if (clicked && hoverBtn && canConstruct) {
            elfUi.SelectBuildingType(info.type);
            elfSys.StartPlacing(info.type);
            menuOuvert = false;
            elfUi.SetMenuVisible(false);
            if (EstBatimentArcherElfe(info)) {
                g_elfArcherBuildingPendingOpen = true;
            }
            state.TriggerLimitBanner(("Placement : " + info.name).c_str());
            break;
        }
    }
    EndScissorMode();
}
} // namespace
void DessinerOverlayElfesActif(GameState& state, float time, Vector2 mouse) {
    if (g_peupleActif != SelectionPeuple::Peuple::ELFES) {
        return;
    }
    elfBuildingInterface.Draw(mouse, time, state.gold, buildingSystemElfe, true);
    if (g_elfShopOpenPtr != nullptr && *g_elfShopOpenPtr) {
        DessinerFenetreBatimentsElfes(state, buildingSystemElfe, elfBuildingInterface, *g_elfShopOpenPtr);
    }
    if (elfRangedInterface.IsOpen()) {
        const int totalFood = SpellGameController::GetTotalFood(state.food, economyManager);
        elfRangedInterface.Draw(mouse, state.gold, state.wood, state.stone, totalFood);
    }
}
int ExecuterCarteHommes();
int ExecuterCarteElfes();
int ExecuterCarteNains();
int ExecuterCarteChaos();
int main() {
    GameState state;
    chaineEconomie.ReinitialiserCompteurs(state);
    SelectionPeuple::Peuple peupleSelectionne = SelectionPeuple::Peuple::HOMMES;
    bool demarrerDirectementJeu = false;
    int niveauCampagne = 1;
    bool nainInitialise = false;
    bool chaosInitialise = false;
    ElvenCavalryUnitSystem elvenCavalrySystem;
    CavalryRendererElfe elvenCavalryRenderer;
    CavalryInterfaceElfe elvenCavalryUI;
    Vector2 stagEnclosurePos{ 360.0f, 360.0f };
    bool stagEnclosureNotified = false;
    while (true) {
        peupleSelectionne = ExecuterSelectionPeuple(
            static_cast<float>(state.screenWidth),
            static_cast<float>(state.screenHeight)
        );
        g_peupleActif = peupleSelectionne;
        state.ApplyCampaignFromRace(peupleSelectionne);
        chaineEconomie.ReinitialiserCompteurs(state);
        nainSystem.Clear();
        interfaceNain.FermerTout();
        nainInitialise = false;
        chaosMarauderSystem.Clear();
        chaosMarauderInterface.Close();
        chaosInitialise = false;
        elvenCavalrySystem.Clear();
        elvenCavalryUI.Close();
        stagEnclosureNotified = false;
        buildingSystemElfe.Clear();
        elfBuildingInterface.ClearSelection();
        elfBuildingInterface.SetMenuVisible(false);
        elfRangedInterface.Close();
        g_elfArcherBuildingPendingOpen = false;
        InitialiserMateriauxChaos(state, 50, 0, 180);
        niveauCampagne = DeterminerNiveauCampagne(peupleSelectionne, state);
        demarrerDirectementJeu = false;
        SetConfigFlags(FLAG_MSAA_4X_HINT);
        InitWindow(state.screenWidth, state.screenHeight, "Chronicles of Aethelgard — Tower Defense");
        SetTargetFPS(60);
        afficherNombreDeLignes();
        int batailleChoisie = 0;
        if (peupleSelectionne == SelectionPeuple::Peuple::HOMMES) {
            batailleChoisie = ExecuterCarteHommes();
        } else if (peupleSelectionne == SelectionPeuple::Peuple::ELFES) {
            batailleChoisie = ExecuterCarteElfes();
        } else if (peupleSelectionne == SelectionPeuple::Peuple::NAINS) {
            batailleChoisie = ExecuterCarteNains();
        } else if (peupleSelectionne == SelectionPeuple::Peuple::CHAOS) {
            batailleChoisie = ExecuterCarteChaos();
        }
        if (batailleChoisie == -1) {
            if (IsWindowReady()) {
                CloseWindow();
            }
            continue;
        }
        if (!IsWindowReady() || WindowShouldClose()) {
            if (IsWindowReady()) {
                CloseWindow();
            }
            return 0;
        }
        if (batailleChoisie > 0) {
            niveauCampagne = NormaliserIdNiveau(batailleChoisie, niveauCampagne);
            demarrerDirectementJeu = true;
        }
        if (peupleSelectionne == SelectionPeuple::Peuple::CHAOS) {
            ConfigurerContexteChaos(state, niveauCampagne);
        }
        SynchroniserSystemeNain(state, nainInitialise);
        SynchroniserSystemeChaos(
            (peupleSelectionne == SelectionPeuple::Peuple::CHAOS) || state.IsChaosCampaign(),
            chaosInitialise
        );
        break;
    }
    EcranAccueilMenu ecranAccueil;
    ecranAccueil.ChargerTexture();
    AssetStore assets;
    assets.LoadAll();
    MarketManager marketManager(state.screenWidth, state.screenHeight);
    spellInterfaceManager.LoadAssets("asset/spells");
    RangedUnitSystem rangedUnitSystem;
    RangedUnitRenderer rangedUnitRenderer;
    rangedUnitRenderer.LoadTextures("asset/units/ranged");
    RangerInterfaceManager rangerInterfaceManager(state.screenWidth, state.screenHeight);
    rangerInterfaceManager.SetNainCampaign(state.IsNainCampaign());
    elfRangedInterface.SetScreenSize(state.screenWidth, state.screenHeight);
    elfRangedInterface.LoadIcons("asset/elfes/rangers");
    CavalryUnitSystem cavalryUnitSystem;
    CavalryUnitRenderer cavalryUnitRenderer;
    cavalryUnitRenderer.LoadTextures("asset/units/cavalry");
    CavalryInterfaceManager cavalryInterfaceManager(state.screenWidth, state.screenHeight);
    cavalryInterfaceManager.LoadIcons("asset/units/cavalry/icons");
    elvenCavalryRenderer.LoadTextures("asset/units/cavalry/elves");
    elvenCavalryUI.SetBounds(Rectangle{
        20.0f,
        std::max(120.0f, static_cast<float>(state.screenHeight) - 210.0f),
        430.0f,
        185.0f
    });
    chaosMarauderInterface.SetScreenSize(state.screenWidth, state.screenHeight);
    chaosMarauderRenderer.LoadTextures("asset/units/chaos_marauders");
    chaosMarauderInterface.LoadIcons("asset/units/chaos_marauders/icons");
    chaosMaterialBar.SetBounds({
        16.0f,
        62.0f,
        std::min(1160.0f, static_cast<float>(state.screenWidth) - 32.0f),
        42.0f
    });
    const bool chaosInit = (peupleSelectionne == SelectionPeuple::Peuple::CHAOS) || state.IsChaosCampaign();
    cavalryInterfaceManager.SetFaction(
        chaosInit ? CavalryFaction::CHAOS : CavalryFaction::HOMMES_ELFES
    );
    int chaosFavor = chaosMaterials.faveursDieuxSombres;
    bool invoquerDemonBasique = false; // true = invoque aussi le démon le plus basique dès 180 ; false = ne l'invoque pas
    chaosInvocationController.Interface().seuilOuverture = 180;
    chaosInvocationController.SetScreenSize(state.screenWidth, state.screenHeight);
    chaosInvocationController.SetOnSpawnCallback([&](const DemonCarteData& demon, Vector2 spawnPos) {
        const bool isBasicDemon =
            (chaosInvocationController.Interface().IndexSelectionne() == 0) ||
            (demon.coutFaveurs <= 180 && (demon.nom.find("Basique") != std::string::npos ||
                                          demon.nom.find("basique") != std::string::npos ||
                                          demon.nom.find("Imp") != std::string::npos ||
                                          demon.nom.find("imp") != std::string::npos));
        if (isBasicDemon && !invoquerDemonBasique) {
            state.TriggerLimitBanner("Demon basique ignore : invocation non effectuee pour ce choix.");
            return;
        }
        if (chaosMaterials.faveursDieuxSombres < 180) {
            state.TriggerLimitBanner("Seuil de 180 Faveurs requis pour invoquer un demon.");
            return;
        }
        const Vector2 pos = CalculerPositionSpawnDecalee(spawnPos, chaosMarauderSystem.GetActiveUnitCount());
        chaosMarauderSystem.SpawnUnit(pos, ChaosMarauderType::BLOOD_BERSERKER);
        chaosFavor = chaosMaterials.faveursDieuxSombres;
        state.TriggerLimitBanner(
            ("Invocation : " + demon.nom + " (" + demon.degatsIndicatifs + ")").c_str()
        );
    });
    BuildingShop buildingShop(state.screenWidth, state.screenHeight);
    buildingShop.Resize(state.screenWidth, state.screenHeight);
    buildingShop.SetNainCampaign(state.IsNainCampaign());
    buildingShop.SetChaosFaction(chaosInit);
    buildingShop.SetChaosFavor(chaosFavor);
    assets.ApplyToShop(buildingShop);
    TechnologyTree techTree;
    TechnologyShop techShop(state.screenWidth, state.screenHeight, &techTree);
    techShop.SetOpen(false);
    TechnologyTreeView techTreeView(state.screenWidth, state.screenHeight, &techTree);
    techTreeView.SetVisible(false);
    ResearchManager researchManager(&techTree, &techShop);
    FactionTechResolver factionTechResolver(&techTree, &researchManager, &techShop);
    techTreeView.SetFactionResolver(&factionTechResolver);
    TechnologyEffects techEffects;
    techEffects.Recalculate(techTree);
    researchManager.SetOnCompletedCallback([&](TechnologyType completedType) {
        techEffects.Recalculate(techTree);
        techShop.MarkUnlocked(completedType);
        techShop.SyncFromTree();
    });
    Environment env(state.screenWidth, state.screenHeight);
    TowerManager towerManager;
    TowerPlacementRule placementRule(TowerPlacementMode::StandardProximity);
    EnemyManager enemyManager;
    LevelManager levelManager;
    HUD hud(state.screenWidth, state.screenHeight);
    Menu menu;
    menu.Load();
    GameInputController inputController;
    GameWorldRenderer worldRenderer;
    economyBridge.Initialize(state.gold, state.wood, state.stone, state.food, state.maxPopulation, 5);
    size_t nombreMaisonsTraitees = 0;
    (void)nombreMaisonsTraitees;
    bool elfShopOpen = false;
    g_elfShopOpenPtr = &elfShopOpen;
    auto SetElfShopOpen = [&](bool open) {
        elfShopOpen = open;
        elfBuildingInterface.SetMenuVisible(open);
        if (open) {
            buildingShop.SetOpen(false);
            elfRangedInterface.Close();
            elvenCavalryUI.Close();
        }
    };
    auto ConvertirTypeArcherElfe = [](ElfRangedUnitType elfType) -> RangedUnitType {
        switch (elfType) {
            case ElfRangedUnitType::ECLAIREUR_AETHELGARD:
                return RangedUnitType::ARCHER;
            case ElfRangedUnitType::ARCHER_LONG_ARC_SYLVESTRE:
                return RangedUnitType::LONGBOWMAN;
            case ElfRangedUnitType::SENTINELLE_ETOILE_D_ARGENT:
                return RangedUnitType::ARBALETRIER;
            default:
                return RangedUnitType::ARCHER;
        }
    };
    elfRangedInterface.SetOnRecruitCallback([&](ElfRangedUnitType type, Vector2 spawnPos) {
        const auto& units = ElfRangedUnitDatabase::GetAllUnits();
        const size_t idx = static_cast<size_t>(type);
        if (idx >= units.size()) {
            return;
        }
        const auto& info = units[idx];
        const int currentTotalFood = SpellGameController::GetTotalFood(state.food, economyManager);
        const bool enoughResources =
            state.gold >= info.cost.gold &&
            state.wood >= info.cost.wood &&
            state.stone >= info.cost.stone &&
            currentTotalFood >= info.cost.food;
        if (!enoughResources) {
            state.TriggerLimitBanner("Ressources insuffisantes pour recruter cet archer elfe");
            return;
        }
        SpellGameController::SpendUnitCost(info.cost, state.gold, state.wood, state.stone, state.food);
        const Vector2 base = (g_elfArcherBuildingPos.x != 0.0f || g_elfArcherBuildingPos.y != 0.0f)
            ? g_elfArcherBuildingPos
            : spawnPos;
        const Vector2 pos = CalculerPositionSpawnDecalee(base, rangedUnitSystem.GetActiveUnitCount());
        rangedUnitSystem.SpawnUnit(pos, ConvertirTypeArcherElfe(type), RangedFaction::ELFES);
        Vector2 rally = elfRangedInterface.GetRallyPoint();
        elfRangedSquad.SpawnUnit(type, pos, elfRangedInterface.HasRallyPoint() ? &rally : nullptr);
        state.TriggerLimitBanner(("Recruté : " + info.name).c_str());
    });
    elfRangedInterface.SetOnRallyPointCallback([&](Vector2 rallyPos) {
        rangedUnitSystem.SetRallyPoint(rallyPos);
        elfRangedSquad.OrderMoveSelected(rallyPos);
    });
    elfRangedInterface.SetOnRetreatPointCallback([&](Vector2 retreatPos) {
        elfRangedSquad.SetRetreatPoint(retreatPos);
    });
    elfRangedInterface.SetOnOrderRetreatCallback([&]() {
        elfRangedSquad.OrderRetreatSelected();
    });
    rangerInterfaceManager.SetRecruitCallback([&](RangedUnitType type, Vector2 spawnPos) {
        const auto& info = RangedUnitDatabase::GetInfo(type);
        const int currentTotalFood = SpellGameController::GetTotalFood(state.food, economyManager);
        if (state.gold >= info.cost.gold && state.wood >= info.cost.wood &&
            state.stone >= info.cost.stone && currentTotalFood >= info.cost.food) {
            SpellGameController::SpendUnitCost(info.cost, state.gold, state.wood, state.stone, state.food);
            InitialiserMateriauxChaos(
                state,
                chaosMaterials.faveursDieuxSombres,
                chaosMaterials.cranes,
                chaosMaterials.seuilInvocationDemon
            );
            const Vector2 pos = CalculerPositionSpawnDecalee(spawnPos, rangedUnitSystem.GetActiveUnitCount());
            rangedUnitSystem.SpawnUnit(pos, type, RangedFaction::HOMMES);
        } else {
            state.TriggerLimitBanner("Ressources insuffisantes pour recruter cette unite a distance");
        }
    });
    rangerInterfaceManager.SetRallyCallback([&](Vector2 rallyPos) {
        rangedUnitSystem.SetRallyPoint(rallyPos);
    });
    cavalryInterfaceManager.SetOnRecruitCallback([&](CavalryUnitType type, Vector2 spawnPos) {
        if (!state.campaignConfig.allowCavalry) {
            state.TriggerLimitBanner("Cavalerie indisponible pour ce peuple");
            return;
        }
        const auto& info = CavalryUnitDatabase::GetInfo(type);
        const int currentTotalFood = SpellGameController::GetTotalFood(state.food, economyManager);
        if (state.gold >= info.cost.gold && state.wood >= info.cost.wood &&
            state.stone >= info.cost.stone && currentTotalFood >= info.cost.food) {
            SpellGameController::SpendCavalryCost(info.cost, state.gold, state.wood, state.stone, state.food);
            InitialiserMateriauxChaos(
                state,
                chaosMaterials.faveursDieuxSombres,
                chaosMaterials.cranes,
                chaosMaterials.seuilInvocationDemon
            );
            const Vector2 pos = CalculerPositionSpawnDecalee(spawnPos, cavalryUnitSystem.GetActiveUnitCount());
            cavalryUnitSystem.SpawnUnit(pos, type);
        } else {
            state.TriggerLimitBanner("Ressources insuffisantes pour recruter cette cavalerie");
        }
    });
    chaosMarauderInterface.SetOnRecruitCallback([&](ChaosMarauderType type, Vector2 spawnPos) {
        const auto& info = ChaosMarauderDatabase::GetInfo(type);
        const int currentTotalFood = SpellGameController::GetTotalFood(state.food, economyManager);
        const int skullCost = (type == ChaosMarauderType::BLOOD_BERSERKER) ? 2 : 0;
        const int favorCost = (type == ChaosMarauderType::BLOOD_BERSERKER) ? 5 : 0;
        if (state.gold >= info.cost.gold && state.wood >= info.cost.wood &&
            state.stone >= info.cost.stone && currentTotalFood >= info.cost.food &&
            chaosMaterials.cranes >= skullCost && chaosMaterials.faveursDieuxSombres >= favorCost) {
            SpellGameController::SpendUnitCost(info.cost, state.gold, state.wood, state.stone, state.food);
            chaosMaterials.cranes = std::max(0, chaosMaterials.cranes - skullCost);
            chaosMaterials.faveursDieuxSombres = std::max(0, chaosMaterials.faveursDieuxSombres - favorCost);
            chaosMaterials.orRessource = std::max(0, state.gold);
            chaosMaterials.bois = std::max(0, state.wood);
            chaosMaterials.pierre = std::max(0, state.stone);
            chaosFavor = chaosMaterials.faveursDieuxSombres;
            const Vector2 pos = CalculerPositionSpawnDecalee(spawnPos, chaosMarauderSystem.GetActiveUnitCount());
            if (type == ChaosMarauderType::RAGGED_FANATIC) {
                chaosMarauderSystem.SpawnSquad(pos, type, 3, 20.0f);
            } else {
                chaosMarauderSystem.SpawnUnit(pos, type);
            }
        } else {
            state.TriggerLimitBanner("Materiaux du Chaos insuffisants (Or/Bois/Pierre/Crane/Faveur)");
        }
    });
    chaosMarauderInterface.SetOnRallyPointCallback([&](Vector2 rallyPos) {
        chaosMarauderSystem.SetRallyPoint(rallyPos);
    });
    spellSystem.Reset();
    spellSystem.SetMageCount(0);
    spellInterfaceManager.SetAvailableMages(spellSystem.GetMageCount());
    std::array<float, static_cast<size_t>(SpellType::COUNT)> spellCooldownTimers{};
    std::vector<WorldSpellVisualEffect> activeSpellEffects;
    levelManager.LoadLevel(niveauCampagne);
    chaineEconomie.ReinitialiserCompteurs(state);
    bool menuDemarre = demarrerDirectementJeu;
    bool menuQuitte = false;
    CalendrierSurvieSystem calendrierSurvie;
    calendrierSurvie.Initialiser(state, state.unitSpeedMultiplier);
    while (!WindowShouldClose() && !menu.ShouldQuit() && !menuQuitte) {
        if (ecranAccueil.MettreAJourEtDessiner(menu, menuDemarre, menuQuitte)) {
            continue;
        }
        const float dt = GetFrameTime();
        const auto time = static_cast<float>(GetTime());
        const Vector2 mouse = GetMousePosition();
        const bool leftClickPressed = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
        const bool rightClickPressed = IsMouseButtonPressed(MOUSE_BUTTON_RIGHT);
        const bool isChaosActive = (peupleSelectionne == SelectionPeuple::Peuple::CHAOS) || state.IsChaosCampaign();
        const bool isElfeActive = (peupleSelectionne == SelectionPeuple::Peuple::ELFES);
        g_peupleActif = peupleSelectionne;
        state.UpdateTimers(dt);
        SynchroniserSystemeNain(state, nainInitialise, &rangerInterfaceManager);
        SynchroniserSystemeChaos(isChaosActive, chaosInitialise);
        rangerInterfaceManager.SetChaosCampaign(isChaosActive);
        buildingShop.SetNainCampaign(state.IsNainCampaign());
        buildingShop.SetChaosFaction(isChaosActive);
        cavalryInterfaceManager.SetFaction(
            isChaosActive ? CavalryFaction::CHAOS : CavalryFaction::HOMMES_ELFES
        );
        if (isChaosActive) {
            chaosMaterials.seuilInvocationDemon = 180;
            chaosMaterials.orRessource = std::max(0, state.gold);
            chaosMaterials.bois = std::max(0, state.wood);
            chaosMaterials.pierre = std::max(0, state.stone);
            chaosMaterials.faveursDieuxSombres = std::max(0, chaosMaterials.faveursDieuxSombres);
            chaosInvocationController.SetScreenSize(state.screenWidth, state.screenHeight);
            chaosInvocationController.SetSpawnPosition({
                static_cast<float>(state.screenWidth) * 0.50f,
                static_cast<float>(state.screenHeight) * 0.50f
            });
            chaosInvocationController.MettreAJour(true);
            if (IsKeyPressed(KEY_I)) {
                chaosInvocationController.Interface().Basculer();
            }
            chaosMaterialBar.Update(chaosMaterials, mouse, leftClickPressed);
            if (chaosMaterialBar.WasSummonButtonClicked() && chaosMaterials.ConsumeDemonSummon()) {
                const Vector2 summonPos = {
                    static_cast<float>(state.screenWidth) * 0.50f,
                    static_cast<float>(state.screenHeight) * 0.50f
                };
                chaosMarauderSystem.SpawnSquad(summonPos, ChaosMarauderType::BLOOD_BERSERKER, 2, 28.0f);
                state.TriggerLimitBanner("Invocation de demons declenchee (180 Faveurs) !");
            }
            chaosFavor = chaosMaterials.faveursDieuxSombres;
        } else {
            chaosInvocationController.MettreAJour(false);
        }
        buildingShop.SetChaosFavor(chaosFavor);
        if (isChaosActive && (IsKeyPressed(KEY_C) || state.openChaosShopRequested)) {
            buildingShop.SetOpen(true);
            state.openChaosShopRequested = false;
        }
        if (!buildingSystem.IsPlacing()) {
            state.activePlacingBuildingType = BuildingType::COUNT;
        }
        int activePeasants = peasantManager.GetActivePeasantsCount();
        const bool intermission = levelManager.IsIntermissionActive();
        const bool waveActive = !enemyManager.GetEnemies().empty() || levelManager.IsWaveInProgress();
        const bool placingBuilding = buildingSystem.IsPlacing() || buildingSystemElfe.IsPlacing();
        int totalFood = SpellGameController::GetTotalFood(state.food, economyManager);

        elfRangedInterface.SetScreenSize(state.screenWidth, state.screenHeight);
        elfRangedInterface.SetDeployedCount(
            std::max(rangedUnitSystem.GetActiveUnitCount(), elfRangedSquad.GetActiveCount())
        );
        elfRangedInterface.Update(dt);

        const bool elfRangedWasOpen = elfRangedInterface.IsOpen();
        bool elfRangedConsumedInput = false;
        if (isElfeActive && elfRangedWasOpen) {
            elfRangedConsumedInput = elfRangedInterface.HandleInput(
                mouse, state.gold, state.wood, state.stone, totalFood
            );
        }

        bool chaosUiConsumedInput = false;
        if (isChaosActive) {
            chaosUiConsumedInput = chaosMarauderInterface.HandleInput(
                mouse, state.gold, state.wood, state.stone, totalFood
            );
        }

        if (isChaosActive && leftClickPressed && !chaosUiConsumedInput && !placingBuilding) {
            for (const auto& b : buildingSystem.GetBuildings()) {
                if (b.type == BuildingType::CASERNE_CHAOS && Vector2Distance(mouse, b.position) <= 80.0f) {
                    state.TriggerLimitBanner("CASERNE CHAOS TROUVEE");
                    buildingShop.SetOpen(false);
                    rangerInterfaceManager.Close();
                    cavalryInterfaceManager.Close();
                    chaosMarauderInterface.OpenAt(b.position);
                    chaosUiConsumedInput = true;
                    break;
                }
            }
        }
        if (isElfeActive && buildingShop.IsOpen()) {
            SetElfShopOpen(true);
        }
        const bool anyShopOpen = (!isElfeActive && buildingShop.IsOpen()) ||
                               elfShopOpen ||
                               elfBuildingInterface.IsMenuVisible() ||
                               elfRangedInterface.IsOpen() ||
                               (isElfeActive && elvenCavalryUI.IsOpen()) ||
                               techTreeView.IsVisible() ||
                               spellInterfaceManager.IsShopOpen() ||
                               rangerInterfaceManager.IsOpen() ||
                               cavalryInterfaceManager.IsOpen() ||
                               chaosMarauderInterface.IsOpen() ||
                               marketManager.IsOpen() ||
                               interfaceNain.EstOuvert();

        if (isElfeActive && leftClickPressed && !placingBuilding && !anyShopOpen && !elfRangedConsumedInput) {
            bool batimentArcherClique = false;
            for (const auto& b : buildingSystemElfe.GetBuildings()) {
                const auto& elfInfo = ElfBuildingDatabase::GetInfo(b.type);
                if (EstBatimentArcherElfe(elfInfo) && Vector2Distance(mouse, b.position) <= 75.0f) {
                    g_elfArcherBuildingPos = b.position;
                    elfRangedInterface.OpenAt(b.position);
                    state.TriggerLimitBanner(("Recrutement : " + elfInfo.name).c_str());
                    batimentArcherClique = true;
                    break;
                }
            }
            if (!batimentArcherClique) {
                const auto& waypoints = env.GetWaypoints();
                bool chateauClique = false;
                if (!waypoints.empty() && Vector2Distance(mouse, waypoints.front()) <= 85.0f) {
                    chateauClique = true;
                }
                for (const auto& b : buildingSystem.GetBuildings()) {
                    if (Vector2Distance(mouse, b.position) <= 75.0f) {
                        chateauClique = true;
                        break;
                    }
                }
                if (chateauClique) {
                    SetElfShopOpen(true);
                    state.TriggerLimitBanner("Château elfique sélectionné : choisissez un bâtiment elfique");
                }
            }
        }
        calendrierSurvie.MettreAJour(
            dt,
            anyShopOpen,
            state,
            activePeasants,
            rangedUnitSystem.GetActiveUnitCount(),
            cavalryUnitSystem.GetActiveUnitCount(),
            spellSystem.GetMageCount()
        );
        researchManager.Update(dt * techEffects.GetResearchSpeedMultiplier());
        ResearchStatus status = researchManager.GetActiveResearchStatus();
        const ActiveResearchInfo activeResearch{ status.type, status.progress01 };
        if (activeResearch.type != TechnologyType::COUNT) {
            techTreeView.SetActiveResearch(activeResearch.type, activeResearch.progress01);
        } else {
            techTreeView.ClearActiveResearch();
        }
        const int goldBeforeEconomy = state.gold;
        bool canRecruit = true;
        economyManager.Update(
            dt, !enemyManager.GetEnemies().empty(), intermission, activePeasants,
            peasantManager.GetPeasants(), buildingSystem, state.wood, state.stone, state.food, state.wheat, state.gold,
            canRecruit, state.unitSpeedMultiplier
        );
        if (state.gold > goldBeforeEconomy) {
            state.gold = goldBeforeEconomy;
        }

        totalFood = SpellGameController::GetTotalFood(state.food, economyManager);

        if (cavalryInterfaceManager.IsOpen()) {
            cavalryInterfaceManager.HandleInput(mouse, state.gold, state.wood, state.stone, totalFood);
            cavalryInterfaceManager.Update(dt);
        }
        if (isChaosActive || chaosMarauderInterface.IsOpen()) {
            chaosMarauderInterface.SetDeployedCount(chaosMarauderSystem.GetActiveUnitCount());
            chaosMarauderInterface.Update(dt);
        }

        rangerInterfaceManager.UpdateFeedback(dt);
        spellSystem.Update(dt);

        SpellGameplayContext spellCtx{
            dt, mouse, intermission, placingBuilding, anyShopOpen,
            state.lives, state.gold, state.wood, state.stone, state.food, totalFood,
            economyManager, enemyManager, spellSystem, spellInterfaceManager,
            techTreeView, rangerInterfaceManager, cavalryInterfaceManager,
            spellCooldownTimers, activeSpellEffects
        };
        SpellGameController::UpdateAndCast(spellCtx);

        GameInputContext inputCtx{
            state, dt, mouse, leftClickPressed, intermission, placingBuilding, anyShopOpen, totalFood,
            buildingSystem, buildingShop, buildingInterfaceManager, env, towerManager, placementRule,
            enemyManager, levelManager, unitSystem, peasantManager, peasantOrderPanel, economyBridge,
            economyManager, marketManager, spellSystem, spellInterfaceManager, arcaneWorldController,
            rangerInterfaceManager, cavalryInterfaceManager, techTree, techTreeView, researchManager,
            &nainSystem
        };
        if (!chaosUiConsumedInput && !elfRangedConsumedInput && !elfShopOpen) {
            inputController.HandleFrameInput(inputCtx);
        }
        if (isChaosActive && state.openChaosShopRequested) {
            buildingShop.SetOpen(true);
            state.openChaosShopRequested = false;
        }
        bool elfCavalryUiConsumedInput = false;
        if (isElfeActive) {
            const bool elfBuildingPlaced = elfBuildingInterface.Update(
                dt, mouse, elfShopOpen, state.gold, buildingSystemElfe, &economyManager, true
            );
            if (leftClickPressed && !placingBuilding && !elfRangedConsumedInput) {
                for (const auto& b : buildingSystemElfe.GetBuildings()) {
                    const auto& elfInfo = ElfBuildingDatabase::GetInfo(b.type);
                    const bool isStagEnclosure =
                        (b.type == ElfBuildingType::ENCLOS_DES_GRANDS_CERFS) ||
                        (elfInfo.name.find("Cerf") != std::string::npos) ||
                        (elfInfo.name.find("cerf") != std::string::npos);
                    if (isStagEnclosure && !b.underConstruction && Vector2Distance(mouse, b.position) <= 150.0f) {
                        stagEnclosurePos = b.position;
                        if (!stagEnclosureNotified) {
                            stagEnclosureNotified = true;
                            elvenCavalrySystem.OnStagEnclosureConstructed(stagEnclosurePos, 2);
                        }
                        elfRangedInterface.Close();
                        SetElfShopOpen(false);
                        cavalryInterfaceManager.Close();
                        elvenCavalryUI.OpenAt(b.position);
                        elfCavalryUiConsumedInput = true;
                        state.TriggerLimitBanner("Enclos des Grands Cerfs : recrutement ouvert");
                        break;
                    }
                }
            }
            if (g_elfArcherBuildingPendingOpen && !buildingSystemElfe.IsPlacing()) {
                for (const auto& b : buildingSystemElfe.GetBuildings()) {
                    const auto& elfInfo = ElfBuildingDatabase::GetInfo(b.type);
                    if (EstBatimentArcherElfe(elfInfo)) {
                        g_elfArcherBuildingPos = b.position;
                        elfRangedInterface.OpenAt(b.position);
                        g_elfArcherBuildingPendingOpen = false;
                        state.TriggerLimitBanner(("Pavillon d'archers prêt : " + elfInfo.name).c_str());
                        break;
                    }
                }
            }
            if (leftClickPressed && !placingBuilding && !elfRangedConsumedInput) {
                for (const auto& b : buildingSystemElfe.GetBuildings()) {
                    const auto& elfInfo = ElfBuildingDatabase::GetInfo(b.type);
                    const bool isStagEnclosure =
                        (b.type == ElfBuildingType::ENCLOS_DES_GRANDS_CERFS) ||
                        (elfInfo.name.find("Cerf") != std::string::npos) ||
                        (elfInfo.name.find("cerf") != std::string::npos);
                    if (isStagEnclosure && !b.underConstruction && Vector2Distance(mouse, b.position) <= 150.0f) {
                        stagEnclosurePos = b.position;
                        if (!stagEnclosureNotified) {
                            stagEnclosureNotified = true;
                            elvenCavalrySystem.OnStagEnclosureConstructed(stagEnclosurePos, 2);
                        }
                        elfRangedInterface.Close();
                        SetElfShopOpen(false);
                        cavalryInterfaceManager.Close();
                        elvenCavalryUI.OpenAt(b.position);
                        elfCavalryUiConsumedInput = true;
                        state.TriggerLimitBanner("Enclos des Grands Cerfs : recrutement ouvert");
                        break;
                    }
                }
            }
            const auto& elfWaypoints = env.GetWaypoints();
            auto& mutableEnemies = enemyManager.GetEnemies();
            elfCavalryUiConsumedInput = elvenCavalryUI.Update(
                dt,
                mouse,
                leftClickPressed,
                elvenCavalrySystem,
                elvenCavalryRenderer,
                stagEnclosurePos,
                (!elfWaypoints.empty() ? elfWaypoints.front() : stagEnclosurePos),
                mutableEnemies,
                state.gold,
                state.wood,
                totalFood
            ) || elfCavalryUiConsumedInput;
            elvenCavalrySystem.Update(dt, state.unitSpeedMultiplier, mutableEnemies);
        }
        chaineEconomie.GererOrdresEtConstructionPaysan(
            state, mouse, leftClickPressed, anyShopOpen || elfCavalryUiConsumedInput, placingBuilding,
            peasantManager.GetPeasants(), buildingSystem, env.GetResourceNodes()
        );
        if (!chaosUiConsumedInput && !elfRangedConsumedInput && !elfCavalryUiConsumedInput && !anyShopOpen && !placingBuilding) {
            const Vector2 fallbackRetreatPos = {
                static_cast<float>(state.screenWidth) * 0.20f,
                static_cast<float>(state.screenHeight) * 0.50f
            };
            const bool anyArcherSelected = rangedUnitSystem.HasSelectedUnit() || (isElfeActive && elfRangedSquad.GetSelectedCount() > 0);
            const bool anyCavalrySelected = cavalryUnitSystem.HasSelectedUnit() || (isElfeActive && elvenCavalrySystem.HasSelectedUnit());
            const bool anyMarauderSelected = chaosMarauderSystem.HasSelectedUnit();
            if (leftClickPressed) {
                bool ennemiNainClique = false;
                if (state.IsNainCampaign()) {
                    for (const auto& e : enemyManager.GetEnemies()) {
                        if (!e.active || e.health <= 0.0f) continue;
                        const float rayonClic = std::max(20.0f, e.radius + 12.0f);
                        if (Vector2Distance(mouse, e.position) <= rayonClic) {
                            nainSystem.DonnerOrdreTirSurCible(e.position, 4.0f);
                            ennemiNainClique = true;
                            break;
                        }
                    }
                }
                if (!ennemiNainClique) {
                    if (isElfeActive && elvenCavalrySystem.SelectUnitAt(mouse)) {
                        rangedUnitSystem.ClearSelection();
                        cavalryUnitSystem.ClearSelection();
                        chaosMarauderSystem.ClearSelection();
                    } else if (rangedUnitSystem.SelectUnitAt(mouse)) {
                        if (isElfeActive) elvenCavalrySystem.ClearSelection();
                        cavalryUnitSystem.ClearSelection();
                        chaosMarauderSystem.ClearSelection();
                    } else if (cavalryUnitSystem.SelectUnitAt(mouse)) {
                        if (isElfeActive) elvenCavalrySystem.ClearSelection();
                        rangedUnitSystem.ClearSelection();
                        chaosMarauderSystem.ClearSelection();
                    } else if (isChaosActive && chaosMarauderSystem.SelectUnitAt(mouse)) {
                        if (isElfeActive) elvenCavalrySystem.ClearSelection();
                        rangedUnitSystem.ClearSelection();
                        cavalryUnitSystem.ClearSelection();
                    } else if (!isElfeActive || elfRangedSquad.GetSelectedCount() == 0) {
                        if (isElfeActive) elvenCavalrySystem.ClearSelection();
                        rangedUnitSystem.ClearSelection();
                        cavalryUnitSystem.ClearSelection();
                        chaosMarauderSystem.ClearSelection();
                        if (state.IsNainCampaign()) {
                            GererSelectionEnginSiegeAuClic(mouse);
                        }
                    }
                }
            }
            if (rightClickPressed) {
                if (anyArcherSelected) {
                    rangedUnitSystem.OrderAdvance(mouse, true);
                    if (isElfeActive) {
                        elfRangedSquad.OrderMoveSelected(mouse);
                    }
                } else if (anyCavalrySelected) {
                    cavalryUnitSystem.OrderAdvance(mouse, true);
                    if (isElfeActive) {
                        elvenCavalrySystem.OrderAdvance(mouse, true);
                    }
                } else if (anyMarauderSelected) {
                    chaosMarauderSystem.OrderAdvance(mouse, true);
                } else {
                    rangedUnitSystem.SetRallyPoint(mouse);
                    if (isElfeActive) {
                        elfRangedSquad.OrderMoveSelected(mouse);
                        elvenCavalrySystem.SetRallyPoint(mouse);
                    }
                    cavalryUnitSystem.SetRallyPoint(mouse);
                    if (isChaosActive) {
                        chaosMarauderSystem.SetRallyPoint(mouse);
                    }
                }
                if (state.IsNainCampaign()) {
                    nainSystem.DonnerOrdreAttaqueInfanterie(mouse);
                }
            }

            if (state.IsNainCampaign() && IsKeyPressed(KEY_T) && !nainSystem.enginsSiege.empty()) {
                nainSystem.DeplacerOuRepositionnerEnginSiege(0, mouse);
                state.TriggerLimitBanner("Engin de siege nain repositionne");
            }
            if (IsKeyPressed(KEY_F)) {
                if (anyArcherSelected) {
                    rangedUnitSystem.OrderAdvance(mouse, true);
                    if (isElfeActive) {
                        elfRangedSquad.OrderMoveSelected(mouse);
                    }
                } else if (anyCavalrySelected) {
                    cavalryUnitSystem.OrderAdvance(mouse, true);
                    if (isElfeActive) {
                        elvenCavalrySystem.OrderAdvance(mouse, true);
                    }
                } else if (anyMarauderSelected) {
                    chaosMarauderSystem.OrderAdvance(mouse, true);
                } else {
                    rangedUnitSystem.OrderAdvance(mouse, false);
                    if (isElfeActive) {
                        elfRangedSquad.OrderMoveSelected(mouse);
                        elvenCavalrySystem.OrderAdvance(mouse, false);
                    }
                    cavalryUnitSystem.OrderAdvance(mouse, false);
                    if (isChaosActive) {
                        chaosMarauderSystem.OrderAdvance(mouse, false);
                    }
                }
            }
            if (IsKeyPressed(KEY_B)) {
                if (anyArcherSelected) {
                    rangedUnitSystem.OrderRetreatStep(85.0f, true);
                    if (isElfeActive) {
                        elfRangedSquad.OrderStepBackSelected(mouse, 85.0f);
                    }
                } else if (anyCavalrySelected) {
                    cavalryUnitSystem.OrderRetreatStep(90.0f, true);
                    if (isElfeActive) {
                        elvenCavalrySystem.OrderRetreatStep(90.0f, true);
                    }
                } else if (anyMarauderSelected) {
                    chaosMarauderSystem.OrderTacticalRetreat(fallbackRetreatPos, 1.5f);
                } else {
                    rangedUnitSystem.OrderRetreatStep(85.0f, false);
                    if (isElfeActive) {
                        elfRangedSquad.OrderStepBackSelected(mouse, 85.0f);
                        elvenCavalrySystem.OrderRetreatStep(90.0f, false);
                    }
                    cavalryUnitSystem.OrderRetreatStep(90.0f, false);
                    if (isChaosActive) {
                        chaosMarauderSystem.OrderTacticalRetreat(fallbackRetreatPos, 1.5f);
                    }
                }
            }
            if (IsKeyPressed(KEY_A)) {
                if (anyArcherSelected) {
                    rangedUnitSystem.OrderAttackNearestEnemy(enemyManager.GetEnemies(), true);
                } else if (anyCavalrySelected) {
                    cavalryUnitSystem.OrderAttackNearestEnemy(enemyManager.GetEnemies(), true);
                    if (isElfeActive) {
                        elvenCavalrySystem.OrderAttackNearestEnemy(enemyManager.GetEnemies(), true);
                    }
                } else if (anyMarauderSelected) {
                    chaosMarauderSystem.OrderAttackNearestEnemy(enemyManager.GetEnemies(), true);
                } else {
                    rangedUnitSystem.OrderAttackNearestEnemy(enemyManager.GetEnemies(), false);
                    cavalryUnitSystem.OrderAttackNearestEnemy(enemyManager.GetEnemies(), false);
                    if (isElfeActive) {
                        elvenCavalrySystem.OrderAttackNearestEnemy(enemyManager.GetEnemies(), false);
                    }
                    if (isChaosActive) {
                        chaosMarauderSystem.OrderAttackNearestEnemy(enemyManager.GetEnemies(), false);
                    }
                }
            }
            if (IsKeyPressed(KEY_R)) {
                rangedUnitSystem.OrderTacticalRetreat(fallbackRetreatPos, 2.5f);
                if (isElfeActive) {
                    elfRangedSquad.SetRetreatPoint(fallbackRetreatPos);
                    elfRangedSquad.OrderRetreatSelected();
                    elvenCavalrySystem.OrderTacticalRetreat(fallbackRetreatPos, 2.5f);
                }
                cavalryUnitSystem.OrderTacticalRetreat(fallbackRetreatPos, 2.5f);
                if (isChaosActive) {
                    chaosMarauderSystem.OrderTacticalRetreat(fallbackRetreatPos, 2.5f);
                }
                state.TriggerLimitBanner("Repli tactique : troupes rappellees vers le point de ralliement");
            }
        }
        const int stoneAvantUpdate = state.stone;
        peasantManager.Update(dt, state.unitSpeedMultiplier, state.wood, state.stone, state.wheat, env.GetResourceNodes(), buildingSystem);
        if (state.stone == stoneAvantUpdate) {
            chaineEconomie.MettreAJourRecompensesDepotPierre(peasantManager.GetPeasants(), state.stone);
        }
        chaineEconomie.MettreAJourChaineBleFarinePain(state);
        buildingShop.SetUnlockedBuildings(state.millUnlocked, state.bakeryUnlocked);
        const int goldBeforeBridge = state.gold;
        economyBridge.Update(
            dt, activePeasants, state.maxPopulation, state.gold, state.wood, state.stone, state.food, state.unitSpeedMultiplier
        );
        if (state.gold > goldBeforeBridge) {
            state.gold = goldBeforeBridge;
        }
        if (!anyShopOpen && state.lives > 0) {
            env.Update(dt);
            if (!intermission && state.wavesStarted) {
                levelManager.Update(dt, enemyManager.GetEnemies(), env.GetWaypoints());
                auto& enemies = enemyManager.GetEnemies();
                const auto& waypoints = env.GetWaypoints();
                for (auto& e : enemies) {
                    if (!e.active) continue;
                    if (e.health <= 0.0f) {
                        GameState::HandleEnemyDefeated(e, state.gold, techEffects.GetGoldGatherMultiplier());
                        if (isChaosActive) {
                            chaosMaterials.AddResources(0, 0, 0, 1, 5);
                        }
                        e.active = false;
                        continue;
                    }
                    if (e.currentWaypointIndex < static_cast<int>(waypoints.size()) - 1) {
                        const Vector2 target = waypoints[e.currentWaypointIndex + 1];
                        const Vector2 dir = Vector2Subtract(target, e.position);
                        const float dist = Vector2Length(dir);
                        const float moveStep = e.speed * e.speedMultiplier * dt;
                        if (dist <= moveStep) {
                            e.position = target;
                            e.currentWaypointIndex++;
                        } else {
                            e.position = Vector2Add(e.position, Vector2Scale(Vector2Normalize(dir), moveStep));
                        }
                    } else {
                        e.active = false;
                        state.lives--;
                    }
                }
                enemies.erase(
                    std::remove_if(enemies.begin(), enemies.end(), [](const Enemy& e) { return !e.active; }),
                    enemies.end()
                );
            }
            if (!intermission) {
                const bool clickedHUD = hud.Update(mouse);
                if (isChaosActive && hud.ConsumeChaosShopRequest()) {
                    buildingShop.SetOpen(true);
                }
                towerManager.Update(dt, mouse, clickedHUD, hud.GetSelectedTowerType(), state.gold);
            }
        }
        static std::set<int> dejaDeclenches;
        buildingSystem.UpdateSites(dt, state.maxPopulation, state.gold);
        BuildingType finishedType = BuildingType::COUNT;
        Vector2 finishedPos{ 0.0f, 0.0f };
        while (buildingSystem.ConsumeFinishedBuilding(finishedType, finishedPos)) {
            const int id = buildingSystem.FindBuildingAtPosition(finishedPos, 20.0f);
            const PlacedBuilding* fb = (id != -1) ? buildingSystem.GetBuildingById(id) : nullptr;
            const bool isHouseOrRefuge =
                (finishedType == BuildingType::MAISON ||
                 finishedType == BuildingType::House) ||
                (fb != nullptr &&
                 (fb->label == "Refuge Arbaricole" ||
                  fb->label == "Maison Elfique")) ||
                isElfeActive;
            if (isHouseOrRefuge && (id == -1 || dejaDeclenches.insert(id).second)) {
                peasantManager.SpawnPeasants(BuildingSystem::kPeasantsPerCompletedHouse, finishedPos);
                state.TriggerLimitBanner("+5 paysans : Refuge Arbaricole termine");
            }
        }
        const auto completedBuildings = buildingSystem.GetCompletedBuildings();
        for (const auto& b : completedBuildings) {
            if (b.label == "Refuge Arbaricole" && dejaDeclenches.insert(b.id).second) {
                state.maxPopulation += BuildingSystem::kPeasantsPerCompletedHouse;
                peasantManager.SpawnPeasants(BuildingSystem::kPeasantsPerCompletedHouse, b.position);
                state.TriggerLimitBanner("+5 paysans : Refuge Arbaricole");
            }
            const TowerType mappedType = GameState::MapBuildingToTowerType(b.type);
            if (mappedType != TowerType::NONE && towerManager.FindTowerAtPosition(b.position) == -1) {
                towerManager.TryPlaceTower(b.position, mappedType, env, economyManager, placementRule, &levelManager);
            }
        }
        peasantManager.Update(
            dt,
            state.unitSpeedMultiplier,
            state.wood,
            state.stone,
            state.food,
            env.GetResourceNodes(),
            buildingSystem
        );

        bool clickedOnPeasantAction = false;
        peasantManager.HandleInput(
            mouse,
            intermission,
            buildingSystem.IsPlacing(),
            anyShopOpen,
            false,
            clickedOnPeasantAction,
            buildingSystem,
            env.GetResourceNodes(),
            &state
        );
        activePeasants = peasantManager.GetActivePeasantsCount();
        if (state.lives > 0) {
            towerManager.UpdateCombat(dt, enemyManager.GetEnemies());
        }
        arcaneWorldController.UpdateArcaneTowersAndMages(
            buildingSystem, spellSystem, spellInterfaceManager, peasantManager, state.maxPopulation
        );
        spellSystem.SetMageCount(spellSystem.GetMageCount());
        spellInterfaceManager.SetAvailableMages(spellSystem.GetMageCount());
        unitSystem.Update(dt);
        rangedUnitSystem.Update(dt, state.unitSpeedMultiplier, enemyManager.GetEnemies());
        cavalryUnitSystem.Update(dt, state.unitSpeedMultiplier, enemyManager.GetEnemies());
        if (isElfeActive) {
            auto& liveEnemies = enemyManager.GetEnemies();
            std::vector<Enemy*> activeEnemyPtrs;
            std::vector<ElfEnemyTarget> elfCombatTargets;
            activeEnemyPtrs.reserve(liveEnemies.size());
            elfCombatTargets.reserve(liveEnemies.size());
            int idCounter = 1;
            for (auto& e : liveEnemies) {
                if (!e.active || e.health <= 0.0f) continue;
                activeEnemyPtrs.push_back(&e);
                elfCombatTargets.push_back(ElfEnemyTarget{
                    idCounter++,
                    e.position,
                    std::max(12.0f, e.radius),
                    e.health,
                    0.15f,
                    true
                });
            }
            std::vector<float> hpInitials;
            hpInitials.reserve(elfCombatTargets.size());
            for (const auto& t : elfCombatTargets) {
                hpInitials.push_back(t.health);
            }
            elfRangedSquad.Update(
                dt,
                mouse,
                anyShopOpen || elfRangedConsumedInput || placingBuilding,
                elfCombatTargets
            );
            for (size_t i = 0; i < elfCombatTargets.size(); ++i) {
                Enemy* realEnemy = activeEnemyPtrs[i];
                if (realEnemy == nullptr || !realEnemy->active) continue;
                const float degatsSubis = std::max(0.0f, hpInitials[i] - elfCombatTargets[i].health);
                if (degatsSubis > 0.0f) {
                    realEnemy->health = std::max(0.0f, realEnemy->health - degatsSubis);
                }
            }
        }
        if (isChaosActive) {
            chaosMarauderSystem.Update(dt, state.unitSpeedMultiplier, enemyManager.GetEnemies());
            const int lootGold = chaosMarauderSystem.ConsumeCollectedLootGold();
            state.gold += lootGold;
            if (lootGold > 0) {
                chaosMaterials.AddResources(0, 0, 0, 1, std::max(1, lootGold / 5));
            }
            chaosMaterials.orRessource = std::max(0, state.gold);
            chaosMaterials.bois = std::max(0, state.wood);
            chaosMaterials.pierre = std::max(0, state.stone);
        }
        nainSystem.Update(state, enemyManager, dt);
        interfaceNain.MettreAJour(state, nainSystem, mouse, leftClickPressed);
        chaosFavor = isChaosActive ? chaosMaterials.faveursDieuxSombres : buildingShop.GetChaosFavor();
        totalFood = SpellGameController::GetTotalFood(state.food, economyManager);
        hud.SetChaosMode(isChaosActive);
        hud.SetChaosMaterials(
            state.wood,
            state.stone,
            chaosMaterials.cranes,
            chaosMaterials.faveursDieuxSombres,
            chaosMaterials.seuilInvocationDemon
        );
        GameRenderContext renderCtx{
            state, assets, time, mouse, intermission, waveActive, activePeasants, totalFood,
            activeResearch, activeSpellEffects, env, towerManager, enemyManager, levelManager,
            hud, buildingShop, buildingSystem, buildingInterfaceManager, unitSystem, economyManager,
            economyBridge, peasantManager, peasantOrderPanel, marketManager, spellSystem,
            spellInterfaceManager, arcaneWorldController, rangedUnitSystem, rangedUnitRenderer,
            rangerInterfaceManager, cavalryUnitSystem, cavalryUnitRenderer, cavalryInterfaceManager,
            techTreeView, &nainSystem, &inputController
        };
        renderCtx.chaosMaterials = {
            chaosMaterials.cranes,
            chaosMaterials.faveursDieuxSombres,
            chaosMaterials.seuilInvocationDemon
        };
        renderCtx.chaosMarauderSystem = &chaosMarauderSystem;
        renderCtx.chaosMarauderRenderer = &chaosMarauderRenderer;
        renderCtx.chaosMaterialBar = &chaosMaterialBar;
        renderCtx.chaosMaterialsPtr = &chaosMaterials;
        renderCtx.chaosInvocationController = &chaosInvocationController;
        renderCtx.chaosInvocationController = &chaosInvocationController;
        renderCtx.isElfeActive = isElfeActive;
        renderCtx.elvenCavalrySystem = &elvenCavalrySystem;
        renderCtx.elvenCavalryRenderer = &elvenCavalryRenderer;
        renderCtx.elvenCavalryUI = &elvenCavalryUI;
        worldRenderer.RenderFrame(renderCtx);
        if (isElfeActive && elvenCavalryUI.IsOpen()) {
            elvenCavalryUI.Draw(elvenCavalrySystem, elvenCavalryRenderer);
        }
        if (isElfeActive) {
            for (const auto& unit : elvenCavalrySystem.GetUnits()) {
                if (!unit.active || unit.health <= 0) {
                    continue;
                }
                bool isHovered = false;
                elvenCavalryRenderer.DrawElvenUnit(
                    unit.type,
                    unit.position,
                    static_cast<float>(unit.health),
                    isHovered,
                    unit.selected
                );
                if (unit.shotVisualTimer > 0.0f) {
                    elvenCavalryRenderer.DrawElvenShotEffect(
                        unit.position,
                        unit.lastShotTarget,
                        unit.shotVisualTimer,
                        ElvenCavalryUnitSystem::kShotVisualDuration
                    );
                }
            }
            if (elvenCavalryUI.IsOpen()) {
                elvenCavalryUI.Draw(elvenCavalrySystem, elvenCavalryRenderer);
            }
        }
        if (isChaosActive) {
            chaosMarauderRenderer.Draw(chaosMarauderSystem, mouse);
            chaosMarauderRenderer.DrawSelectedMarauderOverlay(chaosMarauderSystem);
            chaosMaterialBar.Draw(chaosMaterials, state.lives);
        }
    } // <-- Fin de la boucle while (!WindowShouldClose() && !menu.ShouldQuit() && !menuQuitte)
    if (IsWindowReady()) {
        elvenCavalryRenderer.UnloadTextures();
        elfRangedInterface.UnloadIcons();
        ElfBuildingDatabase::ClearTextures();
        chaosMarauderInterface.UnloadIcons();
        chaosMarauderInterface.UnloadCustomFont();
        chaosMarauderRenderer.UnloadTextures();
        ecranAccueil.DechargerTexture();
        assets.UnloadAll();
        menu.Unload();
        CloseWindow();
    }
    return 0;
}