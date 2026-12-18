//
// Created by pmboulnois on 10/12/2026.
//
//
// Created by pmboulnois on 04/12/2026.
//
#include "GameInputController.h"
#include "SpellGameController.h"
#include "NainCampaignSystem.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <limits>
#include <string>
#include <vector>
bool operator==(TypeBatiment lhs, BuildingType rhs);
namespace {
struct CarteNainUI {
    const char* badgeLettre;
    const char* titre;
    const char* sousTitre;
    const char* tagRole;
    const char* description;
    const char* statResume;
    float jaugeGauche;
    const char* labelGauche;
    float jaugeDroite;
    const char* labelDroite;
    int coutOr;
    int coutBois;
    int coutPierre;
    int coutNourriture;
    Color accent;
    Color fondCarte;
    const char* raccourci;
};
EtatMenuNain g_etatMenuNain = EtatMenuNain::Aucun;
Vector2 g_posBatimentNain{ 0.0f, 0.0f };
std::string g_nomBatimentNainActif;
constexpr int COUT_OR_BF_GARDE = 70;
constexpr int COUT_PIERRE_BF_GARDE = 25;
constexpr int COUT_NOURR_BF_GARDE = 20;
constexpr int COUT_OR_BF_MARTEAU = 95;
constexpr int COUT_PIERRE_BF_MARTEAU = 35;
constexpr int COUT_NOURR_BF_MARTEAU = 30;
constexpr int COUT_OR_BF_BASTION = 120;
constexpr int COUT_PIERRE_BF_BASTION = 50;
constexpr int COUT_NOURR_BF_BASTION = 35;
constexpr int COUT_OR_CATAPULTE = 110;
constexpr int COUT_BOIS_CATAPULTE = 70;
constexpr int COUT_PIERRE_CATAPULTE = 45;
constexpr int COUT_OR_TREBUCHET = 175;
constexpr int COUT_BOIS_TREBUCHET = 95;
constexpr int COUT_PIERRE_TREBUCHET = 85;
constexpr int COUT_OR_CANON = 160;
constexpr int COUT_BOIS_CANON = 50;
constexpr int COUT_PIERRE_CANON = 90;
constexpr int COUT_OR_BOMBARDE = 220;
constexpr int COUT_BOIS_BOMBARDE = 80;
constexpr int COUT_PIERRE_BOMBARDE = 120;
const PlacedBuilding* FindBuildingAt(const BuildingSystem& system, Vector2 pos, float halfSize) {
    const float safeHalf = std::max(45.0f, halfSize);
    const float size = safeHalf * 2.0f;
    const PlacedBuilding* bestMatch = nullptr;
    float bestDistSq = std::numeric_limits<float>::max();
    for (const auto& b : system.GetCompletedBuildings()) {
        const Rectangle r = { b.position.x - safeHalf, b.position.y - safeHalf, size, size };
        if (CheckCollisionPointRec(pos, r)) {
            const float dx = b.position.x - pos.x;
            const float dy = b.position.y - pos.y;
            const float distSq = dx * dx + dy * dy;
            if (distSq < bestDistSq) {
                bestDistSq = distSq;
                bestMatch = &b;
            }
        }
    }
    return bestMatch;
}
bool HasAnyOpenShop(const GameInputContext& ctx) {
    return (!ctx.state.IsChaosCampaign() && ctx.buildingShop.IsOpen()) ||
           ctx.techTreeView.IsVisible() ||
           ctx.spellInterfaceManager.IsShopOpen() ||
           ctx.rangerInterfaceManager.IsOpen() ||
           ctx.cavalryInterfaceManager.IsOpen() ||
           ctx.marketManager.IsOpen() ||
           (ctx.state.IsNainCampaign() && g_etatMenuNain != EtatMenuNain::Aucun);
}
bool CanOpenMenuShortcut(const GameInputContext& ctx, bool placingNow) {
    return !ctx.intermission && !placingNow && !HasAnyOpenShop(ctx);
}
bool IsBuildingUnlockedForState(BuildingType type, const GameState& state) {
    if (type == BuildingType::MOULIN) {
        return state.millUnlocked;
    }
    if (type == BuildingType::BOULANGERIE) {
        return state.bakeryUnlocked;
    }
    return true;
}
Vector2 PositionDecaleeAutourBatiment(Vector2 basePos, int index) {
    constexpr float rayon = 48.0f;
    const float angle = static_cast<float>(index) * 1.15f;
    return Vector2{
        basePos.x + std::cos(angle) * rayon,
        basePos.y + std::sin(angle) * rayon
    };
}
void AjouterVarianteBriseFer(NainCampaignSystem& nainSys, Vector2 pos, int variante) {
    const size_t idxAvant = nainSys.infanterie.size();
    nainSys.AjouterInfanterie(pos, true);
    if (idxAvant < nainSys.infanterie.size()) {
        NainInfanterie& u = nainSys.infanterie[idxAvant];
        if (variante == 1) {
            u.pvMax = 380.0f;
            u.pv = 380.0f;
            u.reductionDegats = 0.68f;
            u.degatsMelee = 32.0f;
            u.vitesseDeplacement = 68.0f;
        } else if (variante == 2) {
            u.pvMax = 320.0f;
            u.pv = 320.0f;
            u.reductionDegats = 0.55f;
            u.degatsMelee = 54.0f;
            u.vitesseDeplacement = 76.0f;
        } else {
            u.pvMax = 350.0f;
            u.pv = 350.0f;
            u.reductionDegats = 0.62f;
            u.degatsMelee = 42.0f;
            u.vitesseDeplacement = 82.0f;
        }
    }
}
struct LayoutPanneauNain {
    Rectangle fenetre;
    Rectangle boutonFermer;
    std::vector<Rectangle> cartes;
    std::vector<Rectangle> boutonsRecruter;
};
LayoutPanneauNain CalculerLayoutNain(const GameState& state, int nbCartes) {
    LayoutPanneauNain out{};
    const float sw = static_cast<float>(state.screenWidth);
    const float sh = static_cast<float>(state.screenHeight);
    const float winW = std::min(1260.0f, sw - 48.0f);
    const float winH = std::min(560.0f, sh - 120.0f);
    const float winX = (sw - winW) * 0.5f;
    const float winY = std::max(72.0f, (sh - winH) * 0.5f - 10.0f);
    out.fenetre = { winX, winY, winW, winH };
    out.boutonFermer = { winX + winW - 56.0f, winY + 14.0f, 38.0f, 38.0f };
    constexpr float pad = 18.0f;
    constexpr float gap = 14.0f;
    constexpr float topOffset = 104.0f;
    constexpr float bottomPad = 18.0f;
    const float cardsAreaY = winY + topOffset;
    const float cardsAreaH = winH - topOffset - bottomPad;
    const int nbSafe = std::max(1, nbCartes);
    const float cardW = (winW - pad * 2.0f - gap * static_cast<float>(nbSafe - 1)) /
                        static_cast<float>(nbSafe);
    for (int i = 0; i < nbCartes; ++i) {
        const float cx = winX + pad + static_cast<float>(i) * (cardW + gap);
        Rectangle c = { cx, cardsAreaY, cardW, cardsAreaH };
        Rectangle btn = { cx + 14.0f, cardsAreaY + cardsAreaH - 54.0f, cardW - 28.0f, 40.0f };
        out.cartes.push_back(c);
        out.boutonsRecruter.push_back(btn);
    }
    return out;
}
std::vector<CarteNainUI> ObtenirCartesNain() {
    if (g_etatMenuNain == EtatMenuNain::ForgeBriseFer) {
        return {
            {
                "G", "Brise-fer Garde", "PV 380", "MUR DE PIERRE",
                "Garde d'acier des profondeurs : encaisse les chocs lourds et verrouille la ligne de front.",
                "ATQ 32 | Armure 68% | Vit 68",
                0.68f, "Armure 68%", 0.55f, "Impact 32",
                COUT_OR_BF_GARDE, 0, COUT_PIERRE_BF_GARDE, COUT_NOURR_BF_GARDE,
                Color{ 212, 148, 56, 255 }, Color{ 44, 30, 18, 245 }, "Recruter [1]"
            },
            {
                "M", "Brise-fer Marteau", "PV 320", "FRAPPE LOURDE",
                "Marteau de guerre nain : brise les rangs ennemis avec des coups massifs et constants.",
                "ATQ 54 | Armure 55% | Vit 76",
                0.90f, "Degats 54", 0.55f, "Armure 55%",
                COUT_OR_BF_MARTEAU, 0, COUT_PIERRE_BF_MARTEAU, COUT_NOURR_BF_MARTEAU,
                Color{ 218, 92, 46, 255 }, Color{ 48, 22, 18, 245 }, "Recruter [2]"
            },
            {
                "B", "Brise-fer Bastion", "PV 350", "SENTINELLE RUNIQUE",
                "Equilibre entre solidite en maille naine et cadence de riposte pour tenir les carrefours.",
                "ATQ 42 | Armure 62% | Vit 82",
                0.72f, "Armure 62%", 0.72f, "Polyvalence",
                COUT_OR_BF_BASTION, 0, COUT_PIERRE_BF_BASTION, COUT_NOURR_BF_BASTION,
                Color{ 196, 168, 72, 255 }, Color{ 34, 38, 26, 245 }, "Recruter [3]"
            }
        };
    }
    return {
        {
            "C", "Catapulte Rochers", "ZONE 115", "ARTILLERIE",
            "Lance des blocs de roche en cloche pour ecraser les groupes compacts a longue portee.",
            "ATQ 115 | Portee 450 | Pene 35%",
            0.60f, "Zone 115", 0.35f, "Pene 35%",
            COUT_OR_CATAPULTE, COUT_BOIS_CATAPULTE, COUT_PIERRE_CATAPULTE, 0,
            Color{ 214, 128, 48, 255 }, Color{ 46, 29, 17, 245 }, "Recruter [1]"
        },
        {
            "T", "Trebuchet Nain", "ZONE 145", "SIEGE LOURD",
            "Trajectoire haute et puissance devastatrice pour pulveriser les cibles blindees lointaines.",
            "ATQ 195 | Portee 560 | Pene 55%",
            0.88f, "Puissance 195", 0.55f, "Pene 55%",
            COUT_OR_TREBUCHET, COUT_BOIS_TREBUCHET, COUT_PIERRE_TREBUCHET, 0,
            Color{ 222, 166, 58, 255 }, Color{ 42, 27, 16, 245 }, "Recruter [2]"
        },
        {
            "B", "Canon Bronze", "ZONE 75", "PERCE-BLINDAGE",
            "Tir tendu et rapide coule dans le bronze des fonderies pour transpercer les armures.",
            "ATQ 145 | Portee 490 | Pene 75%",
            0.75f, "Pene 75%", 0.78f, "Cadence",
            COUT_OR_CANON, COUT_BOIS_CANON, COUT_PIERRE_CANON, 0,
            Color{ 228, 184, 72, 255 }, Color{ 48, 36, 18, 245 }, "Recruter [3]"
        },
        {
            "O", "Bombarde Siege", "ZONE 160", "APOCALYPSE",
            "Obus explosif surpuissant a enorme rayon de souffle pour ravager les assauts massifs.",
            "ATQ 230 | Portee 470 | Pene 85%",
            1.00f, "Souffle 160", 0.85f, "Pene 85%",
            COUT_OR_BOMBARDE, COUT_BOIS_BOMBARDE, COUT_PIERRE_BOMBARDE, 0,
            Color{ 208, 66, 52, 255 }, Color{ 44, 20, 20, 245 }, "Recruter [4]"
        }
    };
}
void ExecuterRecrutementNain(GameInputContext& ctx, int indexCarte) {
    auto& s = ctx.state;
    NainCampaignSystem* nainSys = ctx.nainSystem;
    if (nainSys == nullptr) {
        return;
    }
    if (g_etatMenuNain == EtatMenuNain::ForgeBriseFer) {
        const Vector2 spawnPos = PositionDecaleeAutourBatiment(
            g_posBatimentNain,
            static_cast<int>(nainSys->infanterie.size())
        );
        if (indexCarte == 0) {
            if (s.gold >= COUT_OR_BF_GARDE && s.stone >= COUT_PIERRE_BF_GARDE && s.food >= COUT_NOURR_BF_GARDE) {
                s.gold -= COUT_OR_BF_GARDE;
                s.stone -= COUT_PIERRE_BF_GARDE;
                s.food -= COUT_NOURR_BF_GARDE;
                AjouterVarianteBriseFer(*nainSys, spawnPos, 1);
                s.TriggerLimitBanner("Brise-fer Garde recrute");
            } else {
                s.TriggerLimitBanner("Ressources insuffisantes pour Brise-fer Garde");
            }
        } else if (indexCarte == 1) {
            if (s.gold >= COUT_OR_BF_MARTEAU && s.stone >= COUT_PIERRE_BF_MARTEAU && s.food >= COUT_NOURR_BF_MARTEAU) {
                s.gold -= COUT_OR_BF_MARTEAU;
                s.stone -= COUT_PIERRE_BF_MARTEAU;
                s.food -= COUT_NOURR_BF_MARTEAU;
                AjouterVarianteBriseFer(*nainSys, spawnPos, 2);
                s.TriggerLimitBanner("Brise-fer Marteau recrute");
            } else {
                s.TriggerLimitBanner("Ressources insuffisantes pour Brise-fer Marteau");
            }
        } else if (indexCarte == 2) {
            if (s.gold >= COUT_OR_BF_BASTION && s.stone >= COUT_PIERRE_BF_BASTION && s.food >= COUT_NOURR_BF_BASTION) {
                s.gold -= COUT_OR_BF_BASTION;
                s.stone -= COUT_PIERRE_BF_BASTION;
                s.food -= COUT_NOURR_BF_BASTION;
                AjouterVarianteBriseFer(*nainSys, spawnPos, 3);
                s.TriggerLimitBanner("Brise-fer Bastion recrute");
            } else {
                s.TriggerLimitBanner("Ressources insuffisantes pour Brise-fer Bastion");
            }
        }
    } else if (g_etatMenuNain == EtatMenuNain::AtelierSiege) {
        const Vector2 spawnPos = PositionDecaleeAutourBatiment(
            g_posBatimentNain,
            static_cast<int>(nainSys->enginsSiege.size())
        );
        if (indexCarte == 0) {
            if (s.gold >= COUT_OR_CATAPULTE && s.wood >= COUT_BOIS_CATAPULTE && s.stone >= COUT_PIERRE_CATAPULTE) {
                s.gold -= COUT_OR_CATAPULTE;
                s.wood -= COUT_BOIS_CATAPULTE;
                s.stone -= COUT_PIERRE_CATAPULTE;
                nainSys->AjouterEnginSiege(spawnPos, NainEnginSiegeType::CATAPULTE_ROCHERS);
                s.TriggerLimitBanner("Catapulte a rochers construite");
            } else {
                s.TriggerLimitBanner("Ressources insuffisantes pour Catapulte");
            }
        } else if (indexCarte == 1) {
            if (s.gold >= COUT_OR_TREBUCHET && s.wood >= COUT_BOIS_TREBUCHET && s.stone >= COUT_PIERRE_TREBUCHET) {
                s.gold -= COUT_OR_TREBUCHET;
                s.wood -= COUT_BOIS_TREBUCHET;
                s.stone -= COUT_PIERRE_TREBUCHET;
                nainSys->AjouterEnginSiege(spawnPos, NainEnginSiegeType::TREBUCHET_NAIN);
                s.TriggerLimitBanner("Trebuchet nain construit");
            } else {
                s.TriggerLimitBanner("Ressources insuffisantes pour Trebuchet");
            }
        } else if (indexCarte == 2) {
            if (s.gold >= COUT_OR_CANON && s.wood >= COUT_BOIS_CANON && s.stone >= COUT_PIERRE_CANON) {
                s.gold -= COUT_OR_CANON;
                s.wood -= COUT_BOIS_CANON;
                s.stone -= COUT_PIERRE_CANON;
                nainSys->AjouterEnginSiege(spawnPos, NainEnginSiegeType::CANON_BRONZE);
                s.TriggerLimitBanner("Canon de bronze construit");
            } else {
                s.TriggerLimitBanner("Ressources insuffisantes pour Canon");
            }
        } else if (indexCarte == 3) {
            if (s.gold >= COUT_OR_BOMBARDE && s.wood >= COUT_BOIS_BOMBARDE && s.stone >= COUT_PIERRE_BOMBARDE) {
                s.gold -= COUT_OR_BOMBARDE;
                s.wood -= COUT_BOIS_BOMBARDE;
                s.stone -= COUT_PIERRE_BOMBARDE;
                nainSys->AjouterEnginSiege(spawnPos, NainEnginSiegeType::BOMBARDES_SIEGE);
                s.TriggerLimitBanner("Bombarde de siege construite");
            } else {
                s.TriggerLimitBanner("Ressources insuffisantes pour Bombarde");
            }
        }
    }
}

bool GererMenuNain(GameInputContext& ctx) {
    if (!ctx.state.IsNainCampaign() || g_etatMenuNain == EtatMenuNain::Aucun) {
        g_etatMenuNain = EtatMenuNain::Aucun;
        return false;
    }
    if (IsKeyPressed(KEY_ESCAPE)) {
        g_etatMenuNain = EtatMenuNain::Aucun;
        return true;
    }
    const auto cartes = ObtenirCartesNain();
    const LayoutPanneauNain layout = CalculerLayoutNain(ctx.state, static_cast<int>(cartes.size()));
    if (IsKeyPressed(KEY_ONE) && !cartes.empty()) {
        ExecuterRecrutementNain(ctx, 0);
        return true;
    }
    if (IsKeyPressed(KEY_TWO) && cartes.size() >= 2) {
        ExecuterRecrutementNain(ctx, 1);
        return true;
    }
    if (IsKeyPressed(KEY_THREE) && cartes.size() >= 3) {
        ExecuterRecrutementNain(ctx, 2);
        return true;
    }
    if (IsKeyPressed(KEY_FOUR) && cartes.size() >= 4) {
        ExecuterRecrutementNain(ctx, 3);
        return true;
    }
    if (ctx.leftClickPressed) {
        if (CheckCollisionPointRec(ctx.mouse, layout.boutonFermer)) {
            g_etatMenuNain = EtatMenuNain::Aucun;
            return true;
        }
        for (size_t i = 0; i < layout.boutonsRecruter.size(); ++i) {
            if (CheckCollisionPointRec(ctx.mouse, layout.boutonsRecruter[i]) ||
                CheckCollisionPointRec(ctx.mouse, layout.cartes[i])) {
                ExecuterRecrutementNain(ctx, static_cast<int>(i));
                return true;
            }
        }
    }
    return ctx.leftClickPressed && CheckCollisionPointRec(ctx.mouse, layout.fenetre);
}
} // namespace
void GameInputController::HandleFrameInput(GameInputContext& ctx) {
    auto& s = ctx.state;
    bool leftClickConsumed = false;
    bool placingNow = ctx.placingBuilding || ctx.buildingSystem.IsPlacing();
    if (!s.IsNainCampaign()) {
        g_etatMenuNain = EtatMenuNain::Aucun;
    }
    ctx.buildingShop.SetUnlockedBuildings(s.millUnlocked, s.bakeryUnlocked);
    ctx.buildingShop.SetChaosFaction(s.IsChaosCampaign());
    bool toggledTechTreeThisFrame = false;
    if (CanOpenMenuShortcut(ctx, placingNow)) {
        if (IsKeyPressed(KEY_M)) {
            ctx.marketManager.Toggle();
        } else if (IsKeyPressed(KEY_G) || IsKeyPressed(KEY_T)) {
            ctx.spellInterfaceManager.ToggleShop();
        } else if (IsKeyPressed(KEY_U)) {
            ctx.buildingShop.SetOpen(false);
            ctx.marketManager.SetOpen(false);
            if (ctx.spellInterfaceManager.IsShopOpen()) {
                ctx.spellInterfaceManager.ToggleShop();
            }
            ctx.techTreeView.Toggle();
            toggledTechTreeThisFrame = true;
        } else if (IsKeyPressed(KEY_B)) {
            ctx.buildingShop.Toggle();
        }
    }
    if (IsKeyPressed(KEY_ESCAPE)) {
        if (ctx.marketManager.IsOpen()) {
            ctx.marketManager.SetOpen(false);
        }
        if (ctx.buildingShop.IsOpen()) {
            ctx.buildingShop.SetOpen(false);
        }
        s.openChaosShopRequested = false;
        g_etatMenuNain = EtatMenuNain::Aucun;
    }
  if (!ctx.intermission && !placingNow && GererMenuNain(ctx)) {
        return;
    }
    if (!ctx.intermission && !placingNow && ctx.state.IsNainCampaign() && g_etatMenuNain != EtatMenuNain::Aucun) {
        return;
    }
    if (ctx.marketManager.HandleInput(ctx.mouse, ctx.leftClickPressed, ctx.dt, s.gold, s.wood, s.stone, s.food)) {
        leftClickConsumed = true;
        ctx.totalFood = SpellGameController::GetTotalFood(s.food, ctx.economyManager);
    }
    if (!ctx.intermission && !placingNow && ctx.rangerInterfaceManager.IsOpen()) {
        ctx.rangerInterfaceManager.HandleInput(ctx.mouse, s.gold, s.wood, s.stone, ctx.totalFood);
        ctx.totalFood = SpellGameController::GetTotalFood(s.food, ctx.economyManager);
    }
    if (!ctx.intermission && !placingNow && ctx.cavalryInterfaceManager.IsOpen()) {
        ctx.cavalryInterfaceManager.HandleInput(ctx.mouse, s.gold, s.wood, s.stone, ctx.totalFood);
        ctx.totalFood = SpellGameController::GetTotalFood(s.food, ctx.economyManager);
    }
    if (ctx.buildingShop.IsOpen() && !ctx.intermission) {
        const BuildingType purchasedBuilding = ctx.buildingShop.HandleInput(ctx.mouse, s.gold, s.wood, s.stone, ctx.totalFood);
        if (purchasedBuilding != BuildingType::COUNT && !ctx.buildingSystem.IsPlacing()) {
            if (!s.IsChaosCampaign() && !IsBuildingUnlockedForState(purchasedBuilding, s)) {
                const char* msg = (purchasedBuilding == BuildingType::MOULIN)
                    ? "Moulin verrouille : atteignez 250 ble pour le debloquer"
                    : "Boulangerie verrouillee : atteignez le seuil de sacs de farine";
                s.TriggerLimitBanner(msg);
            } else if (GameState::HasSingleBuildLimitReached(purchasedBuilding, ctx.buildingSystem) ||
                       !ctx.buildingSystem.CanBuildMoreOfType(purchasedBuilding)) {
                s.TriggerLimitBanner("Limite de construction deja atteinte");
            } else {
                s.activePlacingBuildingType = purchasedBuilding;
                ctx.buildingSystem.StartPlacing(purchasedBuilding);
                ctx.buildingShop.SetOpen(false);
                ctx.placingBuilding = true;
                return;
            }
        }
    } else if (ctx.buildingSystem.IsPlacing()) {
        const TowerType previewTowerType = GameState::MapBuildingToTowerType(s.activePlacingBuildingType);
        const auto existingTowers = GameState::CollectExistingTowerPositions(ctx.towerManager);
        s.lastPlacementResult = (previewTowerType != TowerType::NONE)
            ? ctx.placementRule.EvaluatePlacement(ctx.mouse, previewTowerType, ctx.env, existingTowers, s.screenWidth, s.screenHeight)
            : PlacementResult::VALID;
        ctx.buildingSystem.HandlePlacementInput(ctx.mouse, s.screenWidth, s.screenHeight, ctx.env.GetResourceNodes());
        if (!ctx.buildingSystem.IsPlacing()) {
            s.activePlacingBuildingType = BuildingType::COUNT;
            ctx.placingBuilding = false;
        }
        return;
    }
    placingNow = ctx.buildingSystem.IsPlacing();
    const bool anyShopOpenNow = HasAnyOpenShop(ctx);
    if (ctx.techTreeView.IsVisible() && !ctx.intermission) {
        const TechnologyType clickedNode = ctx.techTreeView.Update(ctx.mouse, ctx.dt);
        if (clickedNode != TechnologyType::COUNT) {
            const auto& info = TechnologyDatabase::GetInfo(clickedNode);
            const char* treeId = SpellGameController::TechTypeToTreeId(clickedNode);
            if (treeId[0] != '\0' && ctx.techTree.canUnlock(treeId) &&
                ctx.researchManager.CanStart(clickedNode) &&
                SpellGameController::CanAffordTech(info.cost, s.gold, s.wood, s.stone, ctx.totalFood)) {
                SpellGameController::SpendTechCost(info.cost, s.gold, s.wood, s.stone, s.food);
                ctx.totalFood = SpellGameController::GetTotalFood(s.food, ctx.economyManager);
                ctx.researchManager.StartResearch(clickedNode, true);
            }
        }
        if (IsKeyPressed(KEY_ESCAPE) || (!toggledTechTreeThisFrame && IsKeyPressed(KEY_U))) {
            ctx.techTreeView.SetVisible(false);
        }
    }
    if (anyShopOpenNow || placingNow) {
        return;
    }
    const bool clickedOnPeasantPanel = ctx.peasantOrderPanel.HandlePanelClick(
        ctx.mouse,
        ctx.leftClickPressed,
        ctx.economyBridge.GetPeasants(),
        ctx.economyBridge.GetBuildings(),
        ctx.economyBridge.GetResources(),
        ctx.buildingShop,
        leftClickConsumed
    );
    if (clickedOnPeasantPanel) {
        leftClickConsumed = true;
    } else {
        ctx.peasantOrderPanel.TrySelectPeasantOnClick(
            ctx.mouse,
            ctx.leftClickPressed && !leftClickConsumed,
            !ctx.intermission && !placingNow && !anyShopOpenNow,
            ctx.economyBridge.GetPeasants(),
            ctx.peasantManager,
            leftClickConsumed
        );
    }
    if (!leftClickConsumed && ctx.leftClickPressed && !ctx.intermission && !placingNow && !anyShopOpenNow) {
        bool handledClick = false;
        constexpr Rectangle castleRect = { 1080.0f, 450.0f, 140.0f, 130.0f };
        if (CheckCollisionPointRec(ctx.mouse, castleRect)) {
            handledClick = true;
            if (s.IsChaosCampaign() || s.gold >= 50) {
                ctx.buildingShop.SetOpen(true);
            }
        }
        if (!handledClick) {
            handledClick = ctx.arcaneWorldController.TryHandleSorcererClick(ctx.mouse, ctx.spellInterfaceManager);
        }
        if (!handledClick) {
            if (const auto* b = FindBuildingAt(ctx.buildingSystem, ctx.mouse, 45.0f)) {
                if (b->type == BuildingType::ARCHERIE) {
                    handledClick = true;
                    ctx.rangerInterfaceManager.OpenAt(b->position);
                } else if (b->type == BuildingType::ECURIE) {
                    handledClick = true;
                    if (s.IsNainCampaign()) {
                        if (ctx.cavalryInterfaceManager.IsOpen()) {
                            ctx.cavalryInterfaceManager.OpenAt({ -1000.0f, -1000.0f });
                        }
                        g_posBatimentNain = b->position;
                        g_nomBatimentNainActif = "Forge des Brise-fer";
                        g_etatMenuNain = EtatMenuNain::ForgeBriseFer;
                    } else {
                        ctx.cavalryInterfaceManager.OpenAt(b->position);
                    }
                } else if (b->type == BuildingType::PLANTATION_DE_ROSEAUX && s.IsNainCampaign()) {
                    handledClick = true;
                    g_posBatimentNain = b->position;
                    g_nomBatimentNainActif = "Atelier de Siege Nain";
                    g_etatMenuNain = EtatMenuNain::AtelierSiege;
                } else if (b->type == BuildingType::ACADEMIE) {
                    handledClick = true;
                    ctx.buildingShop.SetOpen(false);
                    ctx.marketManager.SetOpen(false);
                    if (ctx.spellInterfaceManager.IsShopOpen()) {
                        ctx.spellInterfaceManager.ToggleShop();
                    }
                    ctx.techTreeView.SetVisible(true);
                } else if (b->type == BuildingType::MARCHE) {
                    handledClick = true;
                    ctx.marketManager.SetOpen(true);
                }
            }
        }
        if (!handledClick) {
            bool clickedOnMenu = false;
            ctx.peasantManager.HandleInput(
                ctx.mouse, ctx.intermission, placingNow, ctx.buildingShop.IsOpen(),
                ctx.techTreeView.IsVisible(), clickedOnMenu, ctx.buildingSystem, ctx.env.GetResourceNodes(), &s
            );
            handledClick = clickedOnMenu;
            if (!handledClick) {
                ctx.buildingInterfaceManager.GererClicSouris(ctx.mouse, ctx.buildingSystem);
                if (ctx.buildingInterfaceManager.IsMenuVisible()) {
                    handledClick = true;
                }
            }
        }
        leftClickConsumed = handledClick;
    }
    if (!anyShopOpenNow && s.lives > 0 && !ctx.intermission) {
        constexpr Rectangle waveBtn = { 320.0f, 26.0f, 170.0f, 36.0f };
        if (!leftClickConsumed && ctx.leftClickPressed &&
            ctx.enemyManager.GetEnemies().empty() && CheckCollisionPointRec(ctx.mouse, waveBtn)) {
            s.wavesStarted = true;
            ctx.levelManager.StartNextWave();
            ctx.unitSystem.SpawnUnit({ 1050.0f, 520.0f }, UnitType::SOLDAT);
        }
    }
}
void GameInputController::DrawOverlay(const GameState& state) const {
    if (!state.IsNainCampaign() || g_etatMenuNain == EtatMenuNain::Aucun) {
        return;
    }
    const auto cartes = ObtenirCartesNain();
    const LayoutPanneauNain layout = CalculerLayoutNain(state, static_cast<int>(cartes.size()));
    const Vector2 mouse = GetMousePosition();
    constexpr Color orNain = Color{ 226, 172, 62, 255 };
    constexpr Color cuivreFonce = Color{ 24, 16, 12, 248 };
    DrawRectangle(0, 0, state.screenWidth, state.screenHeight, Color{ 0, 0, 0, 125 });
    DrawRectangleRounded(layout.fenetre, 0.03f, 10, cuivreFonce);
    DrawRectangleRoundedLinesEx(layout.fenetre, 0.03f, 10, 2.5f, orNain);
    const char* titreBatiment = g_nomBatimentNainActif.empty()
        ? ((g_etatMenuNain == EtatMenuNain::ForgeBriseFer) ? "Forge des Brise-fer" : "Atelier de Siege Nain")
        : g_nomBatimentNainActif.c_str();
    DrawText(titreBatiment, static_cast<int>(layout.fenetre.x) + 20, static_cast<int>(layout.fenetre.y) + 14, 28, orNain);
    const int effectifCount = (g_etatMenuNain == EtatMenuNain::ForgeBriseFer) ? 3 : 4;
    char sousTitreBarre[180];
    std::snprintf(
        sousTitreBarre,
        sizeof(sousTitreBarre),
        "Batiment : %s  |  Variantes : %d  |  [1-%d] Recruter  |  [Echap] Fermer",
        titreBatiment,
        effectifCount,
        static_cast<int>(cartes.size())
    );
    DrawText(sousTitreBarre, static_cast<int>(layout.fenetre.x) + 20, static_cast<int>(layout.fenetre.y) + 46, 15, LIGHTGRAY);
    char barreRessources[180];
    std::snprintf(
        barreRessources,
        sizeof(barreRessources),
        "Or : %d   |   Bois : %d   |   Pierre : %d   |   Nourr. : %d",
        state.gold,
        state.wood,
        state.stone,
        state.food
    );
    const Rectangle resBox = { layout.fenetre.x + 20.0f, layout.fenetre.y + 68.0f, layout.fenetre.width - 40.0f, 26.0f };
    DrawRectangleRounded(resBox, 0.2f, 6, Color{ 34, 23, 16, 235 });
    DrawRectangleRoundedLinesEx(resBox, 0.2f, 6, 1.0f, Color{ 130, 92, 42, 200 });
    DrawText(barreRessources, static_cast<int>(resBox.x) + 12, static_cast<int>(resBox.y) + 6, 15, GOLD);
    const bool hoverFermer = CheckCollisionPointRec(mouse, layout.boutonFermer);
    DrawRectangleRounded(layout.boutonFermer, 0.2f, 6, hoverFermer ? RED : MAROON);
    DrawRectangleRoundedLinesEx(layout.boutonFermer, 0.2f, 6, 1.5f, orNain);
    DrawText("X", static_cast<int>(layout.boutonFermer.x) + 13, static_cast<int>(layout.boutonFermer.y) + 9, 20, WHITE);
    for (size_t i = 0; i < cartes.size(); ++i) {
        const auto& c = cartes[i];
        const Rectangle card = layout.cartes[i];
        const Rectangle btn = layout.boutonsRecruter[i];
        const bool hover = CheckCollisionPointRec(mouse, card) || CheckCollisionPointRec(mouse, btn);
        const bool peutPayer = (state.gold >= c.coutOr) &&
                               (state.wood >= c.coutBois) &&
                               (state.stone >= c.coutPierre) &&
                               (state.food >= c.coutNourriture);

        DrawRectangleRounded(
            { card.x + 3.0f, card.y + (hover ? 6.0f : 4.0f), card.width, card.height },
            0.05f, 8, Color{ 0, 0, 0, static_cast<unsigned char>(hover ? 150 : 105) }
        );
        DrawRectangleRounded(card, 0.05f, 8, c.fondCarte);
        DrawRectangleRoundedLinesEx(card, 0.05f, 8, hover ? 2.5f : 1.5f, hover ? GOLD : c.accent);
        const int cx = static_cast<int>(card.x);
        const int cy = static_cast<int>(card.y);
        const int cw = static_cast<int>(card.width);
        const Rectangle badge = { card.x + 14.0f, card.y + 14.0f, 52.0f, 52.0f };
        DrawRectangleRounded(badge, 0.18f, 6, Color{ 20, 14, 10, 240 });
        DrawRectangleRoundedLinesEx(badge, 0.18f, 6, 1.5f, c.accent);
        DrawText(c.badgeLettre, static_cast<int>(badge.x) + 18, static_cast<int>(badge.y) + 14, 24, WHITE);
        DrawText(c.titre, cx + 76, cy + 14, 18, WHITE);
        DrawText(c.sousTitre, cx + 76, cy + 36, 14, GOLD);
        const Rectangle pill = { card.x + 76.0f, card.y + 54.0f, 132.0f, 20.0f };
        DrawRectangleRounded(pill, 0.3f, 6, Fade(c.accent, 0.25f));
        DrawRectangleRoundedLinesEx(pill, 0.3f, 6, 1.0f, c.accent);
        DrawText(c.tagRole, static_cast<int>(pill.x) + 8, static_cast<int>(pill.y) + 4, 11, WHITE);
        DrawText(c.description, cx + 14, cy + 78, 13, LIGHTGRAY);
        const Rectangle statBox = { card.x + 14.0f, card.y + 142.0f, card.width - 28.0f, 28.0f };
        DrawRectangleRounded(statBox, 0.2f, 6, Color{ 20, 14, 10, 220 });
        DrawRectangleRoundedLinesEx(statBox, 0.2f, 6, 1.0f, Color{ 120, 88, 45, 190 });
        DrawText(c.statResume, static_cast<int>(statBox.x) + 8, static_cast<int>(statBox.y) + 7, 13, GOLD);
        const int barY = cy + 180;
        const int barW = std::max(60, (cw - 36) / 2);
        DrawRectangle(cx + 14, barY, barW, 7, Color{ 40, 32, 26, 255 });
        DrawRectangle(cx + 14, barY, static_cast<int>(static_cast<float>(barW) * std::clamp(c.jaugeGauche, 0.0f, 1.0f)), 7, c.accent);
        DrawText(c.labelGauche, cx + 14, barY + 10, 12, LIGHTGRAY);
        const int barDX = cx + cw - 14 - barW;
        DrawRectangle(barDX, barY, barW, 7, Color{ 40, 32, 26, 255 });
        DrawRectangle(barDX, barY, static_cast<int>(static_cast<float>(barW) * std::clamp(c.jaugeDroite, 0.0f, 1.0f)), 7, GOLD);
        DrawText(c.labelDroite, barDX, barY + 10, 12, LIGHTGRAY);
        DrawText(peutPayer ? "Peut recruter" : "Ressources insuffisantes", cx + 14, cy + 212, 13, peutPayer ? GREEN : RED);
        int coutY = cy + 232;
        char ligneCout[64];
        if (c.coutBois > 0) {
            std::snprintf(ligneCout, sizeof(ligneCout), "* Bois : %d", c.coutBois);
            DrawText(ligneCout, cx + 14, coutY, 13, (state.wood >= c.coutBois) ? LIGHTGRAY : RED);
            coutY += 17;
        }
        if (c.coutPierre > 0) {
            std::snprintf(ligneCout, sizeof(ligneCout), "* Pierre : %d", c.coutPierre);
            DrawText(ligneCout, cx + 14, coutY, 13, (state.stone >= c.coutPierre) ? LIGHTGRAY : RED);
            coutY += 17;
        }
        if (c.coutOr > 0) {
            std::snprintf(ligneCout, sizeof(ligneCout), "* Or : %d", c.coutOr);
            DrawText(ligneCout, cx + 14, coutY, 13, (state.gold >= c.coutOr) ? GOLD : RED);
            coutY += 17;
        }
        if (c.coutNourriture > 0) {
            std::snprintf(ligneCout, sizeof(ligneCout), "* Nourr. : %d", c.coutNourriture);
            DrawText(ligneCout, cx + 14, coutY, 13, (state.food >= c.coutNourriture) ? ORANGE : RED);
        }
        const bool btnHover = CheckCollisionPointRec(mouse, btn);
        const Color btnFill = peutPayer
            ? (btnHover ? Color{ 226, 154, 46, 255 } : Color{ 168, 102, 28, 255 })
            : Color{ 70, 58, 52, 220 };
        DrawRectangleRounded(btn, 0.2f, 6, btnFill);
        DrawRectangleRoundedLinesEx(btn, 0.2f, 6, 1.5f, peutPayer ? GOLD : GRAY);
        const int textW = MeasureText(c.raccourci, 16);
        DrawText(
            c.raccourci,
            static_cast<int>(btn.x + (btn.width - static_cast<float>(textW)) * 0.5f),
            static_cast<int>(btn.y + 11.0f),
            16,
            peutPayer ? WHITE : LIGHTGRAY
        );
    }
}