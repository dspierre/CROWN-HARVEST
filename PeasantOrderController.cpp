//
// Created by pmboulnois on 02/12/2026.
//
#include "PeasantOrderController.h"
#include <cmath>
#include "BuildingSystem.h"
#include "GameState.h"
#include "raymath.h"

void PeasantOrderController::Reset() {
    selectedPeasantIndex_ = -1;
    armedBuildingType_ = BuildingType::COUNT;
    armedBuildingPos_ = { 0.0f, 0.0f };
}

int PeasantOrderController::FindPeasantAt(Vector2 pos, const std::vector<Peasant>& peasants, float radius) const {
    for (int i = static_cast<int>(peasants.size()) - 1; i >= 0; --i) {
        if (!peasants[i].alive) continue;
        if (Vector2Distance(pos, peasants[i].position) <= radius) {
            return i;
        }
    }
    return -1;
}

bool PeasantOrderController::TryFindBuildingAt(
    Vector2 pos,
    const BuildingSystem& buildingSystem,
    BuildingType& outType,
    Vector2& outPos,
    float radius
) const {
    const auto& buildings = buildingSystem.GetCompletedBuildings();
    for (int i = static_cast<int>(buildings.size()) - 1; i >= 0; --i) {
        const auto& b = buildings[i];
        if (Vector2Distance(pos, b.position) <= radius) {
            outType = b.type;
            outPos = b.position;
            return true;
        }
    }
    return false;
}

void PeasantOrderController::AssignPeasantToBuilding(
    Peasant& peasant,
    BuildingType bType,
    Vector2 bPos,
    GameState& state
) const {
    peasant.selected = false;
    peasant.targetPosition = { bPos.x + 14.0f, bPos.y + 10.0f };
    peasant.state = PeasantState::GOING_TO_RESOURCE;
    peasant.workTimer = 0.0f;

    switch (bType) {
        case BuildingType::SCIERIE:
            peasant.carriedResource = ResourceType::WOOD;
            state.TriggerLimitBanner("Ordre donne : paysan assigne a couper du bois (Scierie)");
            break;

        case BuildingType::CARRIERE:
            peasant.carriedResource = ResourceType::STONE;
            state.TriggerLimitBanner("Ordre donne : paysan assigne a la Carriere (Pierre)");
            break;

        case BuildingType::MOULIN:
            peasant.carriedResource = ResourceType::WHEAT;
            state.TriggerLimitBanner("Ordre donne : paysan assigne au Moulin (Ble / Farine)");
            break;

        case BuildingType::BOULANGERIE:
            peasant.carriedResource = ResourceType::WHEAT;
            state.TriggerLimitBanner("Ordre donne : paysan assigne a la Boulangerie (Pain)");
            break;

        default:
            peasant.carriedResource = ResourceType::NONE;
            peasant.state = PeasantState::IDLE;
            state.TriggerLimitBanner("Paysan dirige vers le batiment");
            break;
    }
}

bool PeasantOrderController::StartBuildingPlacementFromSelectedPeasant(GameState& state, BuildingType buildingType) {
    if (selectedPeasantIndex_ < 0 || selectedPeasantIndex_ >= static_cast<int>(state.maxPopulation) &&
        selectedPeasantIndex_ >= 0) {
        // Vérification de sécurité si aucun paysan valide n'est sélectionné
    }
    if (selectedPeasantIndex_ < 0) {
        return false;
    }
    state.activePlacingBuildingType = buildingType;
    state.TriggerLimitBanner("Mode construction actif : placez le batiment sur la carte");
    return true;
}

void PeasantOrderController::Update(PeasantOrderContext& ctx) {
    if (selectedPeasantIndex_ >= static_cast<int>(ctx.peasants.size()) ||
        (selectedPeasantIndex_ >= 0 && !ctx.peasants[selectedPeasantIndex_].alive)) {
        selectedPeasantIndex_ = -1;
    }

    if (ctx.anyShopOpen || ctx.placingBuilding || !ctx.leftClickPressed) {
        return;
    }

    const int clickedPeasant = FindPeasantAt(ctx.mouse, ctx.peasants);
    BuildingType clickedBuildingType = BuildingType::COUNT;
    Vector2 clickedBuildingPos{ 0.0f, 0.0f };
    const bool clickedBuilding = TryFindBuildingAt(ctx.mouse, ctx.buildingSystem, clickedBuildingType, clickedBuildingPos);

    // Cas 1 : Un bâtiment avait été cliqué en premier, puis on clique sur un paysan -> assignation de tâche
    if (clickedPeasant != -1 && armedBuildingType_ != BuildingType::COUNT) {
        AssignPeasantToBuilding(ctx.peasants[clickedPeasant], armedBuildingType_, armedBuildingPos_, ctx.state);
        selectedPeasantIndex_ = -1;
        armedBuildingType_ = BuildingType::COUNT;
        return;
    }

    // Cas 2 : Clic sur un paysan -> sélection (rond bleu)
    if (clickedPeasant != -1) {
        for (auto& p : ctx.peasants) {
            p.selected = false;
        }
        selectedPeasantIndex_ = clickedPeasant;
        ctx.peasants[selectedPeasantIndex_].selected = true;
        ctx.state.TriggerLimitBanner("Paysan selectionne : choisissez un batiment a construire ou cliquez un batiment puis le paysan");
        return;
    }

    // Cas 3 : Clic sur un bâtiment -> mémorise ce bâtiment pour le prochain clic sur un paysan
    if (clickedBuilding) {
        armedBuildingType_ = clickedBuildingType;
        armedBuildingPos_ = clickedBuildingPos;
        ctx.state.TriggerLimitBanner("Batiment selectionne : cliquez maintenant sur un paysan pour l'assigner");
        return;
    }

    // Cas 4 : Clic dans le vide -> réinitialise la sélection
    for (auto& p : ctx.peasants) {
        p.selected = false;
    }
    selectedPeasantIndex_ = -1;
    armedBuildingType_ = BuildingType::COUNT;
}

void PeasantOrderController::DrawSelectionAndOrderOverlay(const PeasantOrderContext& ctx) const {
    if (selectedPeasantIndex_ >= 0 && selectedPeasantIndex_ < static_cast<int>(ctx.peasants.size())) {
        const auto& p = ctx.peasants[selectedPeasantIndex_];
        if (p.alive) {
            DrawCircleLines(static_cast<int>(p.position.x), static_cast<int>(p.position.y), 20.0f, SKYBLUE);
            DrawCircle(static_cast<int>(p.position.x), static_cast<int>(p.position.y), 5.0f, BLUE);
        }
    }

    if (armedBuildingType_ != BuildingType::COUNT) {
        DrawCircleLines(static_cast<int>(armedBuildingPos_.x), static_cast<int>(armedBuildingPos_.y), 36.0f, GOLD);
        DrawText("Cible preselectionnee -> cliquez un paysan",
                 static_cast<int>(armedBuildingPos_.x) - 90,
                 static_cast<int>(armedBuildingPos_.y) - 48,
                 14,
                 GOLD);
    }
}
