//
// Created by pmboulnois on 02/12/2026.
//

#include "ChaineEconomiqueNourriture.h"
#include <cmath>
#include <cstdio>
#include "raymath.h"

namespace {

bool EstPositionValide(Vector2 pos) {
    return std::isfinite(pos.x) && std::isfinite(pos.y) &&
           std::fabs(pos.x) < 20000.0f && std::fabs(pos.y) < 20000.0f;
}

Vector2 TrouverCibleRessourceProche(
    Vector2 originPos,
    ResourceType rType,
    const std::vector<ResourceNode>& nodes,
    Vector2 fallbackPos
) {
    float bestDist = 999999.0f;
    Vector2 bestPos = EstPositionValide(fallbackPos) ? fallbackPos : originPos;
    for (const auto& node : nodes) {
        if (node.type == rType && node.active && EstPositionValide(node.position)) {
            const float d = Vector2Distance(originPos, node.position);
            if (d < bestDist) {
                bestDist = d;
                bestPos = node.position;
            }
        }
    }
    return bestPos;
}

int TrouverPaysanSousSouris(Vector2 pos, const std::vector<Peasant>& peasants, float rayon = 24.0f) {
    for (int i = static_cast<int>(peasants.size()) - 1; i >= 0; --i) {
        if (!peasants[i].alive || !EstPositionValide(peasants[i].position)) continue;
        if (Vector2Distance(pos, peasants[i].position) <= rayon) {
            return i;
        }
    }
    return -1;
}

bool TrouverBatimentSousSouris(
    Vector2 pos,
    const BuildingSystem& bSystem,
    BuildingType& outType,
    Vector2& outPos,
    float rayon = 44.0f
) {
    const auto& buildings = bSystem.GetCompletedBuildings();
    for (int i = static_cast<int>(buildings.size()) - 1; i >= 0; --i) {
        const auto& b = buildings[i];
        if (!EstPositionValide(b.position)) continue;
        if (Vector2Distance(pos, b.position) <= rayon) {
            outType = b.type;
            outPos = b.position;
            return true;
        }
    }
    return false;
}

void AssignerPaysanAuBatiment(
    Peasant& p,
    BuildingType bType,
    Vector2 bPos,
    const std::vector<ResourceNode>& nodes,
    GameState& state
) {
    const Vector2 safeBuildingPos = EstPositionValide(bPos) ? bPos : p.position;
    p.selected = false;
    p.assignedBuildingPos = safeBuildingPos;
    p.workTimer = 0.0f;
    p.carriedAmount = 0;

    switch (bType) {
        case BuildingType::SCIERIE:
            p.carriedResource = ResourceType::WOOD;
            p.assignedNodePos = TrouverCibleRessourceProche(
                safeBuildingPos, ResourceType::WOOD, nodes, { safeBuildingPos.x - 45.0f, safeBuildingPos.y }
            );
            p.targetPosition = p.assignedNodePos;
            p.state = PeasantState::GOING_TO_RESOURCE;
            state.TriggerLimitBanner("Paysan assigne a la Scierie : couper du bois");
            break;
        case BuildingType::CARRIERE:
            p.carriedResource = ResourceType::STONE;
            p.assignedNodePos = TrouverCibleRessourceProche(
                safeBuildingPos, ResourceType::STONE, nodes, { safeBuildingPos.x + 45.0f, safeBuildingPos.y }
            );
            p.targetPosition = p.assignedNodePos;
            p.state = PeasantState::GOING_TO_RESOURCE;
            state.TriggerLimitBanner("Paysan assigne a la Carriere : extraire de la pierre");
            break;
        case BuildingType::MOULIN:
            p.carriedResource = ResourceType::WHEAT;
            p.assignedNodePos = TrouverCibleRessourceProche(
                safeBuildingPos, ResourceType::WHEAT, nodes, { safeBuildingPos.x, safeBuildingPos.y + 35.0f }
            );
            p.targetPosition = p.assignedNodePos;
            p.state = PeasantState::GOING_TO_RESOURCE;
            state.TriggerLimitBanner("Paysan assigne au Moulin : moudre le ble");
            break;
        case BuildingType::BOULANGERIE:
            p.carriedResource = ResourceType::WHEAT;
            p.assignedNodePos = TrouverCibleRessourceProche(
                safeBuildingPos, ResourceType::WHEAT, nodes, { safeBuildingPos.x, safeBuildingPos.y - 35.0f }
            );
            p.targetPosition = p.assignedNodePos;
            p.state = PeasantState::GOING_TO_RESOURCE;
            state.TriggerLimitBanner("Paysan assigne a la Boulangerie : preparer le pain");
            break;
        default:
            p.carriedResource = ResourceType::NONE;
            p.assignedNodePos = safeBuildingPos;
            p.targetPosition = { safeBuildingPos.x + 14.0f, safeBuildingPos.y + 10.0f };
            p.state = PeasantState::GOING_TO_RESOURCE;
            state.TriggerLimitBanner("Paysan dirige vers le batiment");
            break;
    }
}

} // namespace

void ChaineEconomiqueNourriture::ReinitialiserCompteurs(GameState& state) {
    state.flourSacks = 0;
    state.bread = 0;
    state.millUnlocked = false;
    state.bakeryUnlocked = false;
    m_paysanSelectionneIndex = -1;
    m_batimentArmeType = BuildingType::COUNT;
    m_batimentArmePos = { 0.0f, 0.0f };
}

void ChaineEconomiqueNourriture::MettreAJourChaineBleFarinePain(GameState& state) {
    // En campagne du Chaos, pas de chaine Ble -> Farine -> Pain
    if (state.IsChaosCampaign()) {
        state.flourSacks = 0;
        state.bread = 0;
        return;
    }

    if (!state.millUnlocked && state.wheat >= BLE_SEUIL_MOULIN) {
        state.millUnlocked = true;
        state.TriggerLimitBanner("250 ble atteints : le batiment Moulin est debloque !");
    }
    if (state.millUnlocked && state.wheat > BLE_SEUIL_MOULIN) {
        const int bleDisponibleAuMoulin = state.wheat - BLE_SEUIL_MOULIN;
        const int nouveauxSacs = bleDisponibleAuMoulin / BLE_PAR_SAC_FARINE;
        if (nouveauxSacs > 0) {
            state.wheat -= nouveauxSacs * BLE_PAR_SAC_FARINE;
            state.flourSacks += nouveauxSacs;
        }
    }
    if (!state.bakeryUnlocked && state.flourSacks >= SACS_SEUIL_BOULANGERIE) {
        state.bakeryUnlocked = true;
        state.TriggerLimitBanner("Seuil de sacs de farine atteint : la Boulangerie est debloquee !");
    }
    if (state.bakeryUnlocked && state.flourSacks > 0) {
        const int painsProduits = state.flourSacks * PAINS_PAR_SAC_FARINE;
        state.bread += painsProduits;
        state.food += painsProduits;
        state.flourSacks = 0;
    }
}

void ChaineEconomiqueNourriture::MettreAJourRecompensesDepotPierre(std::vector<Peasant>& peasants, int& stoneRef) {
    for (auto& p : peasants) {
        if (!p.alive || p.carriedResource != ResourceType::STONE || p.carriedAmount <= 0) continue;
        if (!EstPositionValide(p.position)) {
            p.position = EstPositionValide(p.assignedBuildingPos) ? p.assignedBuildingPos : Vector2{ 528.0f, 397.0f };
        }
        if (p.state == PeasantState::RETURNING_TO_BUILDING) {
            const Vector2 dropTarget = EstPositionValide(p.targetPosition) ? p.targetPosition : p.assignedBuildingPos;
            if (Vector2Distance(p.position, dropTarget) <= 4.0f) {
                stoneRef += p.carriedAmount;
                printf("[DEPOT PIERRE] +%d pierre (Total : %d)\n", p.carriedAmount, stoneRef);
                p.carriedAmount = 0;
            }
        }
    }
}

void ChaineEconomiqueNourriture::GererOrdresEtConstructionPaysan(
    GameState& state,
    Vector2 mouse,
    bool leftClickPressed,
    bool anyShopOpen,
    bool placingBuilding,
    std::vector<Peasant>& peasants,
    const BuildingSystem& bSystem,
    const std::vector<ResourceNode>& nodes
) {
    if (m_paysanSelectionneIndex >= static_cast<int>(peasants.size()) ||
        (m_paysanSelectionneIndex >= 0 && !peasants[m_paysanSelectionneIndex].alive)) {
        m_paysanSelectionneIndex = -1;
    }
    if (!anyShopOpen && !placingBuilding && m_paysanSelectionneIndex >= 0) {
        BuildingType typeAConstruire = BuildingType::COUNT;
        if (IsKeyPressed(KEY_H)) typeAConstruire = BuildingType::MAISON;
        else if (IsKeyPressed(KEY_F)) typeAConstruire = BuildingType::FERME;
        else if (IsKeyPressed(KEY_S)) typeAConstruire = BuildingType::SCIERIE;
        else if (IsKeyPressed(KEY_C)) typeAConstruire = BuildingType::CARRIERE;
        else if (IsKeyPressed(KEY_M) && state.millUnlocked) typeAConstruire = BuildingType::MOULIN;
        else if (IsKeyPressed(KEY_B) && state.bakeryUnlocked) typeAConstruire = BuildingType::BOULANGERIE;
        if (typeAConstruire != BuildingType::COUNT) {
            state.activePlacingBuildingType = typeAConstruire;
            state.TriggerLimitBanner("Paysan assigne a la construction : placez le batiment sur la carte");
            return;
        }
    }
    if (anyShopOpen || placingBuilding || !leftClickPressed) {
        return;
    }
    const int clickedPeasant = TrouverPaysanSousSouris(mouse, peasants);
    BuildingType clickedBuildingType = BuildingType::COUNT;
    Vector2 clickedBuildingPos{ 0.0f, 0.0f };
    const bool clickedBuilding = TrouverBatimentSousSouris(mouse, bSystem, clickedBuildingType, clickedBuildingPos);
    if (clickedPeasant != -1 && m_batimentArmeType != BuildingType::COUNT) {
        AssignerPaysanAuBatiment(peasants[clickedPeasant], m_batimentArmeType, m_batimentArmePos, nodes, state);
        m_paysanSelectionneIndex = -1;
        m_batimentArmeType = BuildingType::COUNT;
        return;
    }
    if (clickedPeasant != -1) {
        for (auto& p : peasants) {
            p.selected = false;
        }
        m_paysanSelectionneIndex = clickedPeasant;
        peasants[m_paysanSelectionneIndex].selected = true;
        state.TriggerLimitBanner("Paysan selectionne (rond bleu) : choisissez un batiment ou cliquez un batiment puis le paysan");
        return;
    }
    if (clickedBuilding) {
        m_batimentArmeType = clickedBuildingType;
        m_batimentArmePos = clickedBuildingPos;
        state.TriggerLimitBanner("Batiment cible selectionne : cliquez maintenant sur un paysan");
        return;
    }
    for (auto& p : peasants) {
        p.selected = false;
    }
    m_paysanSelectionneIndex = -1;
    m_batimentArmeType = BuildingType::COUNT;
}

void ChaineEconomiqueNourriture::DessinerSelectionEtCible(const std::vector<Peasant>& peasants) const {
    if (m_paysanSelectionneIndex >= 0 && m_paysanSelectionneIndex < static_cast<int>(peasants.size())) {
        const auto& p = peasants[m_paysanSelectionneIndex];
        if (p.alive && EstPositionValide(p.position)) {
            DrawCircleLines(static_cast<int>(p.position.x), static_cast<int>(p.position.y), 20.0f, SKYBLUE);
            DrawCircle(static_cast<int>(p.position.x), static_cast<int>(p.position.y), 5.0f, BLUE);
        }
    }
    if (m_batimentArmeType != BuildingType::COUNT && EstPositionValide(m_batimentArmePos)) {
        DrawCircleLines(static_cast<int>(m_batimentArmePos.x), static_cast<int>(m_batimentArmePos.y), 38.0f, GOLD);
    }
}