//
// Created by pmboulnois on 18/11/2026.
//
#include "PeasantManager.h"
#include "GameState.h"
#include "raymath.h"
#include <cstdio>
#include <algorithm>
#include <cmath>

namespace {
    bool EstPositionValidePeasant(Vector2 pos) {
        return std::isfinite(pos.x) && std::isfinite(pos.y) &&
               std::fabs(pos.x) < 20000.0f && std::fabs(pos.y) < 20000.0f;
    }

    const char* ResourceTypeName(ResourceType type) {
        switch (type) {
            case ResourceType::WOOD:  return "Bois (WOOD)";
            case ResourceType::STONE: return "Pierre (STONE)";
            case ResourceType::WHEAT: return "Ble (WHEAT)";
            default:                  return "Aucune";
        }
    }

    const char* BuildingTypeName(BuildingType type) {
        switch (type) {
            case BuildingType::SCIERIE:     return "Scierie (Bois)";
            case BuildingType::CARRIERE:    return "Carriere (Pierre)";
            case BuildingType::MOULIN:      return "Moulin (Farine/Ble)";
            case BuildingType::BOULANGERIE: return "Boulangerie (Pain/Ble)";
            case BuildingType::FERME:       return "Ferme (Ble)";
            case BuildingType::MAISON:      return "Maison";
            default:                        return "Batiment";
        }
    }

    Vector2 FindNearestNodeOrFallback(
        Vector2 originPos,
        ResourceType rType,
        const std::vector<ResourceNode>& nodes,
        Vector2 fallbackPos
    ) {
        float minDist = 999999.0f;
        Vector2 bestPos = EstPositionValidePeasant(fallbackPos) ? fallbackPos : originPos;
        for (const auto& node : nodes) {
            if (node.type == rType && node.active && EstPositionValidePeasant(node.position)) {
                const float d = Vector2Distance(originPos, node.position);
                if (d < minDist) {
                    minDist = d;
                    bestPos = node.position;
                }
            }
        }
        return bestPos;
    }

    Vector2 ResolveDepositPos(
        const Peasant& peasant,
        ResourceType resType,
        const BuildingSystem& buildingSystem,
        bool hasFinishedBuildingContext,
        Vector2 finishedBuildingPos
    ) {
        BuildingType matchingBuilding = BuildingType::SCIERIE;
        bool hasMatchingType = false;

        if (resType == ResourceType::STONE) {
            matchingBuilding = BuildingType::CARRIERE;
            hasMatchingType = true;
        } else if (resType == ResourceType::WOOD) {
            matchingBuilding = BuildingType::SCIERIE;
            hasMatchingType = true;
        } else if (resType == ResourceType::WHEAT) {
            matchingBuilding = BuildingType::FERME;
            hasMatchingType = true;
        }
        if (hasMatchingType) {
            float bestDist = 999999.0f;
            Vector2 bestPos = { 0.0f, 0.0f };
            bool foundBuilding = false;
            for (const auto& b : buildingSystem.GetCompletedBuildings()) {
                if (b.type == matchingBuilding && EstPositionValidePeasant(b.position)) {
                    float d = Vector2Distance(peasant.position, b.position);
                    if (d < bestDist) {
                        bestDist = d;
                        bestPos = b.position;
                        foundBuilding = true;
                    }
                }
            }
            if (foundBuilding) return bestPos;
        }
        if (hasFinishedBuildingContext && EstPositionValidePeasant(finishedBuildingPos) &&
            (finishedBuildingPos.x != 0.0f || finishedBuildingPos.y != 0.0f)) {
            return finishedBuildingPos;
        }

        return EstPositionValidePeasant(peasant.position) ? peasant.position : Vector2{ 1100.0f, 480.0f };
    }
}

PeasantManager::PeasantManager()
    : selectedPeasant(nullptr),
      hasPendingTarget(false),
      pendingTargetPos{ 0.0f, 0.0f },
      pendingResourceType(ResourceType::NONE),
      hasPendingBuildingTarget(false),
      pendingBuildingPos{ 0.0f, 0.0f },
      pendingBuildingType(BuildingType::COUNT),
      hasFinishedBuildingContext(false),
      finishedBuildingPos{ 0.0f, 0.0f },
      finishedBuildingType(BuildingType::SCIERIE) {
    peasants.push_back({ { 1100.0f, 480.0f }, { 1100.0f, 480.0f }, 100.0f, true, 0.0f, 0, true, false, PeasantState::IDLE, ResourceType::NONE, 0.0f, 0, {0,0}, {0,0} });
    peasants.push_back({ { 1130.0f, 500.0f }, { 1130.0f, 500.0f }, 100.0f, true, 0.0f, 0, true, false, PeasantState::IDLE, ResourceType::NONE, 0.0f, 0, {0,0}, {0,0} });
}

void PeasantManager::ClearSelection() {
    if (selectedPeasant != nullptr) {
        selectedPeasant->selected = false;
        selectedPeasant = nullptr;
    }
    for (auto& p : peasants) {
        p.selected = false;
    }
}

void PeasantManager::AddPeasant(Vector2 pos) {
    Peasant p{};
    p.position = EstPositionValidePeasant(pos) ? pos : Vector2{ 1100.0f, 480.0f };
    p.targetPosition = p.position;
    p.speed = 100.0f;
    p.alive = true;
    p.workTimer = 0.0f;
    p.carriedAmount = 0;
    p.facingRight = true;
    p.selected = false;
    p.state = PeasantState::IDLE;
    p.carriedResource = ResourceType::NONE;
    p.gatherTimer = 0.0f;
    p.assignedNodeIndex = 0;
    p.assignedNodePos = p.position;
    p.assignedBuildingPos = p.position;
    peasants.push_back(p);
}

void PeasantManager::SpawnPeasants(int count, Vector2 aroundPos) {
    if (count <= 0) return;

    const Vector2 basePos = (EstPositionValidePeasant(aroundPos) && (aroundPos.x != 0.0f || aroundPos.y != 0.0f))
        ? aroundPos
        : Vector2{ 1100.0f, 480.0f };

    peasants.reserve(peasants.size() + static_cast<size_t>(count));

    for (int i = 0; i < count; ++i) {
        const float angle = (2.0f * PI * static_cast<float>(i)) / static_cast<float>(count);
        const float radius = 28.0f;
        const Vector2 spawnPos = {
            basePos.x + cosf(angle) * radius,
            basePos.y + sinf(angle) * radius
        };
        AddPeasant(spawnPos);
    }

    selectedPeasant = nullptr;
    for (auto& p : peasants) {
        p.selected = false;
    }

    printf("[MAISON TERMINEE] +%d nouveaux paysans crees autour de (%.1f, %.1f) (Total actifs : %d)\n",
           count, basePos.x, basePos.y, GetActivePeasantsCount());
    fflush(stdout);
}

std::vector<Peasant>& PeasantManager::GetPeasants() {
    return peasants;
}

int PeasantManager::GetActivePeasantsCount() const {
    int count = 0;
    for (const auto& p : peasants) {
        if (p.alive) count++;
    }
    return count;
}

void PeasantManager::AssignPeasantToBuilding(
    Peasant& p,
    BuildingType bType,
    Vector2 bPos,
    const BuildingSystem& buildingSystem,
    const std::vector<ResourceNode>& nodes
) {
    (void)buildingSystem;
    const Vector2 safePos = EstPositionValidePeasant(bPos) ? bPos : p.position;
    p.assignedBuildingPos = safePos;
    p.workTimer = 0.0f;
    p.carriedAmount = 0;

    if (bType == BuildingType::SCIERIE) {
        p.carriedResource = ResourceType::WOOD;
        p.assignedNodePos = FindNearestNodeOrFallback(safePos, ResourceType::WOOD, nodes, { safePos.x - 45.0f, safePos.y });
        p.targetPosition = p.assignedNodePos;
        p.state = PeasantState::GOING_TO_RESOURCE;
    } else if (bType == BuildingType::CARRIERE) {
        p.carriedResource = ResourceType::STONE;
        p.assignedNodePos = FindNearestNodeOrFallback(safePos, ResourceType::STONE, nodes, { safePos.x + 45.0f, safePos.y });
        p.targetPosition = p.assignedNodePos;
        p.state = PeasantState::GOING_TO_RESOURCE;
    } else if (bType == BuildingType::MOULIN || bType == BuildingType::BOULANGERIE || bType == BuildingType::FERME) {
        p.carriedResource = ResourceType::WHEAT;
        p.assignedNodePos = FindNearestNodeOrFallback(safePos, ResourceType::WHEAT, nodes, { safePos.x, safePos.y + 35.0f });
        p.targetPosition = p.assignedNodePos;
        p.state = PeasantState::GOING_TO_RESOURCE;
    } else {
        p.carriedResource = ResourceType::NONE;
        p.assignedNodePos = safePos;
        p.targetPosition = { safePos.x + 15.0f, safePos.y + 12.0f };
        p.state = PeasantState::GOING_TO_RESOURCE;
    }

    p.selected = false;
    selectedPeasant = nullptr;
    hasPendingBuildingTarget = false;
    pendingBuildingType = BuildingType::COUNT;
    hasPendingTarget = false;
    pendingResourceType = ResourceType::NONE;

    printf("[ORDRE BATIMENT -> PAYSAN] %s assigne vers (%.1f, %.1f) | Depot (%.1f, %.1f)\n",
           BuildingTypeName(bType), p.targetPosition.x, p.targetPosition.y, p.assignedBuildingPos.x, p.assignedBuildingPos.y);
    fflush(stdout);
}

void PeasantManager::Update(
    float dt,
    float unitSpeedMultiplier,
    int& woodRef,
    int& stoneRef,
    int& wheatRef,
    const std::vector<ResourceNode>& nodes,
    const BuildingSystem& buildingSystem
) {
    (void)nodes;
    if (buildingSystem.HasFinishedBuildingReady()) {
        const Vector2 lastPos = buildingSystem.GetLastFinishedBuildingPos();
        if (EstPositionValidePeasant(lastPos)) {
            hasFinishedBuildingContext = true;
            finishedBuildingPos = lastPos;
            finishedBuildingType = buildingSystem.GetLastFinishedBuildingType();
        }
    }

    for (auto& p : peasants) {
        if (!p.alive) continue;
        if (!EstPositionValidePeasant(p.position)) {
            p.position = EstPositionValidePeasant(p.assignedBuildingPos) ? p.assignedBuildingPos : Vector2{ 1100.0f, 480.0f };
        }
        if (p.selected) continue;

        switch (p.state) {
            case PeasantState::IDLE:
                break;

            case PeasantState::GOING_TO_RESOURCE: {
                if (!EstPositionValidePeasant(p.targetPosition)) {
                    p.targetPosition = EstPositionValidePeasant(p.assignedNodePos) ? p.assignedNodePos : p.position;
                }
                Vector2 dir = Vector2Subtract(p.targetPosition, p.position);
                float dist = Vector2Length(dir);
                float moveStep = p.speed * unitSpeedMultiplier * dt;

                if (dist > 2.0f && moveStep < dist) {
                    p.position = Vector2Add(p.position, Vector2Scale(Vector2Normalize(dir), moveStep));
                    p.facingRight = (dir.x > 0.0f);
                } else {
                    p.position = p.targetPosition;
                    p.state = PeasantState::GATHERING;
                    p.workTimer = 0.0f;

                    if (p.carriedResource == ResourceType::WHEAT) {
                        printf("[LABOURAGE] Le paysan commence a labourer en (%.1f, %.1f)\n", p.position.x, p.position.y);
                    } else {
                        printf("[MINAGE] Paysan sur la cible en (%.1f, %.1f) - %s\n",
                               p.position.x, p.position.y, ResourceTypeName(p.carriedResource));
                    }
                    fflush(stdout);
                }
                break;
            }

            case PeasantState::GATHERING: {
                p.workTimer += dt;
                if (p.workTimer >= 2.0f) {
                    p.carriedAmount = 15;
                    p.state = PeasantState::RETURNING_TO_BUILDING;

                    Vector2 dropPos = (EstPositionValidePeasant(p.assignedBuildingPos) &&
                                       (p.assignedBuildingPos.x != 0.0f || p.assignedBuildingPos.y != 0.0f))
                                        ? p.assignedBuildingPos
                                        : p.position;
                    p.targetPosition = {
                        dropPos.x + static_cast<float>(GetRandomValue(-20, 20)),
                        dropPos.y + static_cast<float>(GetRandomValue(-20, 20))
                    };
                    printf("[RECOLTE FINIE] Paysan repart vers le depot en (%.1f, %.1f)\n", p.targetPosition.x, p.targetPosition.y);
                    fflush(stdout);
                }
                break;
            }

            case PeasantState::RETURNING_TO_BUILDING: {
                if (!EstPositionValidePeasant(p.targetPosition)) {
                    p.targetPosition = EstPositionValidePeasant(p.assignedBuildingPos) ? p.assignedBuildingPos : p.position;
                }
                Vector2 dir = Vector2Subtract(p.targetPosition, p.position);
                float dist = Vector2Length(dir);
                float moveStep = p.speed * unitSpeedMultiplier * dt;

                if (dist > 2.0f && moveStep < dist) {
                    p.position = Vector2Add(p.position, Vector2Scale(Vector2Normalize(dir), moveStep));
                    p.facingRight = (dir.x > 0.0f);
                } else {
                    p.position = p.targetPosition;

                    if (p.carriedAmount > 0) {
                        if (p.carriedResource == ResourceType::WOOD) {
                            woodRef += p.carriedAmount;
                            printf("[DEPOT] +%d bois (Total : %d)\n", p.carriedAmount, woodRef);
                        } else if (p.carriedResource == ResourceType::STONE) {
                            stoneRef += p.carriedAmount;
                            printf("[DEPOT] +%d pierre (Total : %d)\n", p.carriedAmount, stoneRef);
                        } else if (p.carriedResource == ResourceType::WHEAT) {
                            wheatRef += p.carriedAmount;
                            printf("[DEPOT] +%d ble (Total : %d)\n", p.carriedAmount, wheatRef);
                        }
                        fflush(stdout);
                    }

                    p.carriedAmount = 0;
                    p.targetPosition = EstPositionValidePeasant(p.assignedNodePos) ? p.assignedNodePos : p.position;
                    p.state = PeasantState::GOING_TO_RESOURCE;
                }
                break;
            }

            default:
                break;
        }
    }
}

void PeasantManager::HandleInput(
    Vector2 mouse,
    bool isIntermission,
    bool isPlacing,
    bool isShopOpen,
    bool isTechShopOpen,
    bool& clickedOnAction,
    const BuildingSystem& buildingSystem,
    const std::vector<ResourceNode>& nodes,
    GameState* gameState
) {
    (void)isIntermission;
    if (isPlacing || isShopOpen || isTechShopOpen) return;

    if (HasSelectedPeasant() && gameState != nullptr) {
        BuildingType buildChoice = BuildingType::COUNT;
        if (IsKeyPressed(KEY_H)) buildChoice = BuildingType::MAISON;
        else if (IsKeyPressed(KEY_F)) buildChoice = BuildingType::FERME;
        else if (IsKeyPressed(KEY_S)) buildChoice = BuildingType::SCIERIE;
        else if (IsKeyPressed(KEY_C)) buildChoice = BuildingType::CARRIERE;
        else if (IsKeyPressed(KEY_M) && gameState->millUnlocked) buildChoice = BuildingType::MOULIN;
        else if (IsKeyPressed(KEY_B) && gameState->bakeryUnlocked) buildChoice = BuildingType::BOULANGERIE;

        if (buildChoice != BuildingType::COUNT) {
            gameState->activePlacingBuildingType = buildChoice;
            gameState->TriggerLimitBanner("Construction lancee avec paysan selectionne : cliquez sur la carte");
            clickedOnAction = true;
            return;
        }
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if (selectedPeasant != nullptr) {
            float menuX = selectedPeasant->position.x - 50.0f;
            float menuY = selectedPeasant->position.y - 85.0f;

            Rectangle btnScierie  = { menuX, menuY, 100.0f, 24.0f };
            Rectangle btnCarriere = { menuX, menuY + 28.0f, 100.0f, 24.0f };
            Rectangle btnFerme    = { menuX, menuY + 56.0f, 100.0f, 24.0f };

            auto assignFromMenu = [&](BuildingType bType, ResourceType rType, Vector2 fallbackNodePos) {
                selectedPeasant->carriedResource = rType;
                selectedPeasant->assignedBuildingPos = ResolveDepositPos(
                    *selectedPeasant, rType, buildingSystem, hasFinishedBuildingContext, finishedBuildingPos
                );

                Vector2 bestNodePos = FindNearestNodeOrFallback(
                    selectedPeasant->assignedBuildingPos, rType, nodes, fallbackNodePos
                );

                selectedPeasant->assignedNodePos = bestNodePos;
                selectedPeasant->targetPosition = bestNodePos;
                selectedPeasant->state = PeasantState::GOING_TO_RESOURCE;
                hasPendingTarget = false;
                hasPendingBuildingTarget = false;
                printf("[AFFECTATION MENU] %s vers (%.1f, %.1f) | Depot (%.1f, %.1f)\n",
                       ResourceTypeName(rType), bestNodePos.x, bestNodePos.y,
                       selectedPeasant->assignedBuildingPos.x, selectedPeasant->assignedBuildingPos.y);
                fflush(stdout);
            };

            if (CheckCollisionPointRec(mouse, btnScierie)) {
                assignFromMenu(BuildingType::SCIERIE, ResourceType::WOOD, { 110.0f, 320.0f });
                selectedPeasant->selected = false;
                selectedPeasant = nullptr;
                clickedOnAction = true;
                return;
            }

            if (CheckCollisionPointRec(mouse, btnCarriere)) {
                assignFromMenu(BuildingType::CARRIERE, ResourceType::STONE, { 635.0f, 615.0f });
                selectedPeasant->selected = false;
                selectedPeasant = nullptr;
                clickedOnAction = true;
                return;
            }

            if (CheckCollisionPointRec(mouse, btnFerme)) {
                assignFromMenu(BuildingType::FERME, ResourceType::WHEAT, { 400.0f, 480.0f });
                selectedPeasant->selected = false;
                selectedPeasant = nullptr;
                clickedOnAction = true;
                return;
            }
        }

        for (auto& p : peasants) {
            if (!p.alive || !EstPositionValidePeasant(p.position)) continue;
            Rectangle rect = { p.position.x - 22.0f, p.position.y - 22.0f, 44.0f, 44.0f };
            if (CheckCollisionPointRec(mouse, rect)) {
                if (hasPendingBuildingTarget && pendingBuildingType != BuildingType::COUNT) {
                    AssignPeasantToBuilding(p, pendingBuildingType, pendingBuildingPos, buildingSystem, nodes);
                    clickedOnAction = true;
                    return;
                }

                if (hasPendingTarget && pendingResourceType != ResourceType::NONE) {
                    p.carriedResource = pendingResourceType;
                    p.assignedNodePos = pendingTargetPos;
                    p.targetPosition = pendingTargetPos;
                    p.assignedBuildingPos = ResolveDepositPos(
                        p, pendingResourceType, buildingSystem, hasFinishedBuildingContext, finishedBuildingPos
                    );

                    p.state = PeasantState::GOING_TO_RESOURCE;
                    p.selected = false;
                    selectedPeasant = nullptr;
                    hasPendingTarget = false;
                    clickedOnAction = true;

                    printf("[AFFECTATION DIRECTE] Paysan envoye sur %s en (%.1f, %.1f) | Depot en (%.1f, %.1f)\n",
                           ResourceTypeName(p.carriedResource),
                           p.targetPosition.x,
                           p.targetPosition.y,
                           p.assignedBuildingPos.x,
                           p.assignedBuildingPos.y);
                    fflush(stdout);
                    return;
                }

                for (auto& other : peasants) other.selected = false;
                p.selected = true;
                selectedPeasant = &p;
                clickedOnAction = true;
                printf("[PAYSAN SELECTIONNE] Position (%.1f, %.1f)\n", p.position.x, p.position.y);
                fflush(stdout);
                return;
            }
        }

        if (selectedPeasant != nullptr) {
            selectedPeasant->selected = false;
            selectedPeasant = nullptr;
        }

        for (const auto& b : buildingSystem.GetCompletedBuildings()) {
            if (!EstPositionValidePeasant(b.position)) continue;
            if (Vector2Distance(mouse, b.position) <= 42.0f) {
                hasPendingBuildingTarget = true;
                pendingBuildingPos = b.position;
                pendingBuildingType = b.type;
                hasPendingTarget = false;
                pendingResourceType = ResourceType::NONE;
                clickedOnAction = true;
                printf("[BATIMENT CIBLE] %s en (%.1f, %.1f) -> cliquez sur un paysan\n",
                       BuildingTypeName(b.type), b.position.x, b.position.y);
                fflush(stdout);
                return;
            }
        }

        float bestDist = 55.0f;
        bool pickedResource = false;
        Vector2 pickedPos = { 0.0f, 0.0f };
        ResourceType pickedType = ResourceType::NONE;

        for (const auto& node : nodes) {
            if (!node.active || !EstPositionValidePeasant(node.position)) continue;
            float d = Vector2Distance(mouse, node.position);
            if (d <= bestDist) {
                bestDist = d;
                pickedPos = node.position;
                pickedType = node.type;
                pickedResource = true;
            }
        }

        if (pickedResource) {
            hasPendingTarget = true;
            pendingTargetPos = pickedPos;
            pendingResourceType = pickedType;
            hasPendingBuildingTarget = false;
            pendingBuildingType = BuildingType::COUNT;
            clickedOnAction = true;
            printf("[CIBLE SELECTIONNEE] %s en (%.1f, %.1f)%s -> cliquez sur un paysan\n",
                   ResourceTypeName(pendingResourceType),
                   pendingTargetPos.x,
                   pendingTargetPos.y,
                   hasFinishedBuildingContext ? " [Batiment fini pret]" : "");
            fflush(stdout);
            return;
        }

        hasPendingTarget = false;
        pendingResourceType = ResourceType::NONE;
        hasPendingBuildingTarget = false;
        pendingBuildingType = BuildingType::COUNT;
    }
}
void PeasantManager::Draw(Texture2D peasantTexture, Vector2 mouse, const BuildingSystem& buildingSystem) {
    (void)buildingSystem;
    const float time = static_cast<float>(GetTime());

    if (hasPendingBuildingTarget && pendingBuildingType != BuildingType::COUNT && EstPositionValidePeasant(pendingBuildingPos)) {
        DrawRing(pendingBuildingPos, 24.0f, 28.0f, 0.0f, 360.0f, 24, GOLD);
        DrawText(
            TextFormat("%s -> Cliquez un paysan", BuildingTypeName(pendingBuildingType)),
            static_cast<int>(pendingBuildingPos.x) - 75,
            static_cast<int>(pendingBuildingPos.y) - 44,
            12,
            GOLD
        );
    }

    if (hasPendingTarget && EstPositionValidePeasant(pendingTargetPos)) {
        DrawRing(pendingTargetPos, 18.0f, 22.0f, 0.0f, 360.0f, 24, YELLOW);
        const char* label = "Cible choisie -> Paysan";
        if (pendingResourceType == ResourceType::STONE) label = "Pierre choisie -> Paysan";
        else if (pendingResourceType == ResourceType::WOOD) label = "Bois choisi -> Paysan";
        else if (pendingResourceType == ResourceType::WHEAT) label = "Ble choisi -> Paysan";
        DrawText(
            label,
            static_cast<int>(pendingTargetPos.x) - 65,
            static_cast<int>(pendingTargetPos.y) - 36,
            10,
            YELLOW
        );
    }

    for (const auto& p : peasants) {
        if (!p.alive || !EstPositionValidePeasant(p.position)) continue;

        const float progress = Clamp(p.workTimer / 2.0f, 0.0f, 1.0f);

        if (p.state == PeasantState::GATHERING) {
            const float pulse = 14.0f + sinf(time * 10.0f) * 3.0f;
            DrawRingLines(
                p.position,
                pulse - 2.0f,
                pulse,
                0.0f,
                360.0f,
                20,
                (p.carriedResource == ResourceType::WHEAT) ? GOLD : YELLOW
            );

            if (p.carriedResource == ResourceType::WHEAT) {
                const int furrowWidth = static_cast<int>(30.0f * progress);
                DrawRectangle(
                    static_cast<int>(p.position.x) - 15,
                    static_cast<int>(p.position.y) + 8,
                    furrowWidth,
                    4,
                    Color{ 110, 72, 34, 255 }
                );
                DrawRectangle(
                    static_cast<int>(p.position.x) - 15,
                    static_cast<int>(p.position.y) + 14,
                    furrowWidth,
                    4,
                    Color{ 88, 56, 26, 255 }
                );
            }

            DrawRectangle(static_cast<int>(p.position.x) - 16, static_cast<int>(p.position.y) - 16, 32, 4, DARKGRAY);
            DrawRectangle(
                static_cast<int>(p.position.x) - 16,
                static_cast<int>(p.position.y) - 16,
                static_cast<int>(32.0f * progress),
                4,
                GOLD
            );
        }

        Vector2 drawPos = p.position;
        if (p.state == PeasantState::GATHERING) {
            drawPos.x += sinf(time * 14.0f) * 2.5f;
        }

        const bool hasValidTexture = (peasantTexture.id > 0 && peasantTexture.width > 0 && peasantTexture.height > 0);
        if (hasValidTexture) {
            const Rectangle source = {
                0.0f,
                0.0f,
                static_cast<float>(peasantTexture.width),
                static_cast<float>(peasantTexture.height)
            };
            const Rectangle dest = { drawPos.x, drawPos.y, 32.0f, 32.0f };
            const Vector2 origin = { 16.0f, 16.0f };
            DrawTexturePro(peasantTexture, source, dest, origin, 0.0f, WHITE);
        } else {
            DrawCircleV(drawPos, 10.0f, BLUE);
            DrawCircleLines(static_cast<int>(drawPos.x), static_cast<int>(drawPos.y), 11.0f, WHITE);
        }

        if (p.selected) {
            DrawRing(p.position, 15.0f, 18.0f, 0.0f, 360.0f, 24, SKYBLUE);
            DrawCircleLines(static_cast<int>(p.position.x), static_cast<int>(p.position.y), 20.0f, BLUE);

            const float menuX = p.position.x - 50.0f;
            const float menuY = p.position.y - 85.0f;

            DrawRectangle(static_cast<int>(menuX), static_cast<int>(menuY), 100, 80, Fade(DARKGRAY, 0.9f));
            DrawRectangleLines(static_cast<int>(menuX), static_cast<int>(menuY), 100, 80, GOLD);

            const Rectangle btnScierie = { menuX, menuY, 100.0f, 24.0f };
            const bool hoverScierie = CheckCollisionPointRec(mouse, btnScierie);
            DrawRectangleRec(btnScierie, hoverScierie ? DARKBLUE : BLUE);
            DrawText("-> Scierie", static_cast<int>(menuX) + 15, static_cast<int>(menuY) + 5, 10, WHITE);

            const Rectangle btnCarriere = { menuX, menuY + 28.0f, 100.0f, 24.0f };
            const bool hoverCarriere = CheckCollisionPointRec(mouse, btnCarriere);
            DrawRectangleRec(btnCarriere, hoverCarriere ? MAROON : BROWN);
            DrawText("-> Carriere", static_cast<int>(menuX) + 15, static_cast<int>(menuY) + 33, 10, WHITE);

            const Rectangle btnFerme = { menuX, menuY + 56.0f, 100.0f, 24.0f };
            const bool hoverFerme = CheckCollisionPointRec(mouse, btnFerme);
            DrawRectangleRec(btnFerme, hoverFerme ? DARKGREEN : GREEN);
            DrawText("-> Ferme", static_cast<int>(menuX) + 25, static_cast<int>(menuY) + 61, 10, WHITE);
        }

        const int textX = static_cast<int>(p.position.x);
        const int textY = static_cast<int>(p.position.y) - 28;

        if (p.state == PeasantState::GOING_TO_RESOURCE) {
            if (p.carriedResource == ResourceType::WOOD) {
                DrawText("[Hache] Bois", textX - 32, textY, 10, YELLOW);
            } else if (p.carriedResource == ResourceType::STONE) {
                DrawText("[Pioche] Pierre", textX - 35, textY, 10, YELLOW);
            } else if (p.carriedResource == ResourceType::WHEAT) {
                DrawText("[Rateau] Ble", textX - 32, textY, 10, YELLOW);
            }
        } else if (p.state == PeasantState::GATHERING) {
            if (p.carriedResource == ResourceType::WHEAT) {
                DrawText("[Laboure] Ble", textX - 36, textY, 10, GOLD);
            } else if (p.carriedResource == ResourceType::STONE) {
                const float hit = fabsf(sinf(time * 16.0f));
                const Vector2 toTarget = Vector2Subtract(p.assignedNodePos, p.position);
                const Vector2 dirToRock = (Vector2Length(toTarget) > 0.001f) ? Vector2Normalize(toTarget) : Vector2{ 1.0f, 0.0f };
                const Vector2 impactPos = Vector2Add(p.position, Vector2Scale(dirToRock, 10.0f + hit * 6.0f));

                DrawCircleV(impactPos, 3.0f + hit * 2.5f, LIGHTGRAY);
                DrawLineEx(p.position, impactPos, 2.5f, YELLOW);
                DrawText("[Mine] Pierre", textX - 35, textY, 10, YELLOW);
            } else if (p.carriedResource == ResourceType::WOOD) {
                const float swing = sinf(time * 12.0f);
                const float chipOffset = fabsf(swing) * 14.0f;
                DrawCircleV(Vector2{ p.position.x - chipOffset, p.position.y - 4.0f - chipOffset * 0.4f }, 2.5f, Color{ 139, 90, 43, 255 });
                DrawCircleV(Vector2{ p.position.x + chipOffset, p.position.y - 2.0f - chipOffset * 0.4f }, 2.5f, Color{ 160, 110, 55, 255 });
                DrawText("[Coupe] Bois", textX - 32, textY, 10, GREEN);
            }
        } else if (p.state == PeasantState::RETURNING_TO_BUILDING) {
            DrawText("Depot", textX - 15, textY, 10, GREEN);
        } else if (p.state == PeasantState::IDLE) {
            DrawText("Inactif", textX - 15, textY, 10, LIGHTGRAY);
        }
    }
}