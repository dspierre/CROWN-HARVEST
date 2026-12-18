#include "ArcaneWorldController.h"

#include <algorithm>
#include "BuildingData.h"
#include "BuildingSystem.h"
#include "EconomyManager.h"
#include "PeasantManager.h"
#include "SpellInterfaceManager.h"
#include "SpellSystem.h"

namespace {
constexpr int JOURS_PAR_SAISON_BARRE = 90;

const char* ObtenirSaisonDepuisJour(int jour) {
    // Commence toujours par Printemps (1re saison), 90 jours par saison
    const int jourNormalise = std::max(1, jour);
    const int indexSaison = ((jourNormalise - 1) / JOURS_PAR_SAISON_BARRE) % 4;
    switch (indexSaison) {
        case 0:
            return "Printemps";
        case 1:
            return "Ete";
        case 2:
            return "Automne";
        case 3:
            return "Hiver";
        default:
            return "Printemps";
    }
}
} // namespace

void ArcaneWorldController::UpdateArcaneTowersAndMages(
    const BuildingSystem& buildingSystem,
    SpellSystem& spellSystem,
    SpellInterfaceManager& spellInterfaceManager,
    PeasantManager& peasantManager,
    int& maxPopulation
) {
    int nombreToursActuelles = 0;
    Vector2 derniereTourPos = { 0.0f, 0.0f };

    int nombreMaisonsActuelles = 0;
    Vector2 derniereMaisonPos = { 0.0f, 0.0f };

    for (const auto& b : buildingSystem.GetCompletedBuildings()) {
        if (b.type == BuildingType::TOURS_ARCANE) {
            ++nombreToursActuelles;
            derniereTourPos = b.position;
        } else if (b.type == BuildingType::MAISON) {
            ++nombreMaisonsActuelles;
            derniereMaisonPos = b.position;
        }
    }

    if (nombreToursActuelles > m_nombreToursArcanesConnues) {
        const int nouvellesTours = nombreToursActuelles - m_nombreToursArcanesConnues;
        m_nombreToursArcanesConnues = nombreToursActuelles;

        for (int i = 0; i < nouvellesTours; ++i) {
            spellSystem.AddMage(1);
            spellInterfaceManager.SetAvailableMages(spellSystem.GetMageCount());
            m_sorciersActifs.push_back(SorcierActif{
                Vector2{
                    derniereTourPos.x + 48.0f + static_cast<float>(i) * 24.0f,
                    derniereTourPos.y + 12.0f
                }
            });
        }
    }

    if (nombreMaisonsActuelles > m_nombreMaisonsConnues) {
        const int nouvellesMaisons = nombreMaisonsActuelles - m_nombreMaisonsConnues;
        m_nombreMaisonsConnues = nombreMaisonsActuelles;

        constexpr int paysansParMaison = 5;
        for (int m = 0; m < nouvellesMaisons; ++m) {
            maxPopulation += paysansParMaison;
            peasantManager.SpawnPeasants(paysansParMaison, derniereMaisonPos);
        }
    }
}

bool ArcaneWorldController::TryHandleSorcererClick(
    Vector2 mouse,
    SpellInterfaceManager& spellInterfaceManager
) const {
    for (const auto& sorcier : m_sorciersActifs) {
        if (CheckCollisionPointCircle(mouse, sorcier.position, 24.0f)) {
            spellInterfaceManager.OpenShop();
            return true;
        }
    }
    return false;
}

void ArcaneWorldController::DrawSorcerers() const {
    for (const auto& sorcier : m_sorciersActifs) {
        DrawCircleV(sorcier.position, 14.0f, SKYBLUE);
        DrawCircleLines(
            static_cast<int>(sorcier.position.x),
            static_cast<int>(sorcier.position.y),
            14.0f,
            GOLD
        );
        DrawText(
            "Sorcier",
            static_cast<int>(sorcier.position.x) - 22,
            static_cast<int>(sorcier.position.y) - 28,
            12,
            GOLD
        );
    }
}

void ArcaneWorldController::DrawResourceBar(
    Vector2 /*mouse*/,
    int gold,
    int wood,
    int stone,
    int food,
    int totalFood,
    int wheat,
    int activePeasants,
    int lives,
    const EconomyManager& economyManager,
    int currentDay
) {
    constexpr Rectangle resourceBar = { 20.0f, 78.0f, 1220.0f, 42.0f };
    DrawRectangleRounded(resourceBar, 0.35f, 4, Color{ 20, 24, 33, 255 });
    DrawRectangleLinesEx(resourceBar, 2.0f, Color{ 212, 175, 55, 255 });

    int x = static_cast<int>(resourceBar.x) + 15;
    constexpr int y = static_cast<int>(resourceBar.y) + 12;

    auto drawStat = [&](const char* txt, Color col, int nextOffset) {
        DrawText(txt, x, y, 15, col);
        DrawText("|", x + nextOffset, y, 15, DARKGRAY);
        x += nextOffset + 15;
    };

    const int jourAffiche = std::max(1, currentDay);
    const char* saisonAffichee = ObtenirSaisonDepuisJour(jourAffiche);

    drawStat(TextFormat("Or: %d", gold), YELLOW, 75);
    drawStat(TextFormat("Bois: %d", wood), Color{ 200, 150, 90, 255 }, 95);
    drawStat(TextFormat("Pierre: %d", stone), LIGHTGRAY, 100);
    drawStat(TextFormat("Nourriture: %d (%d+%d)", totalFood, food, economyManager.GetBread()), GREEN, 195);
    drawStat(TextFormat("Ble: %d", wheat), YELLOW, 85);
    drawStat(TextFormat("Saison: %s (Jour %d)", saisonAffichee, jourAffiche), ORANGE, 205);
    drawStat(TextFormat("Paysans: %d", activePeasants), Color{ 100, 200, 255, 255 }, 100);
    DrawText(TextFormat("Vies: %d", lives), x, y, 15, Color{ 230, 70, 70, 255 });
}