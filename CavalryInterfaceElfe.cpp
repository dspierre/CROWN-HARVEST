//
// Created by pmboulnois on 10/12/2026.
//

#include "CavalryInterfaceElfe.h"
#include <algorithm>
#include <cstdio>

namespace {
constexpr Color kBgDark        = Color{ 13, 24, 21, 250 };
constexpr Color kCardBg        = Color{ 16, 30, 26, 255 };
constexpr Color kInnerBoxBg    = Color{ 12, 22, 19, 255 };
constexpr Color kGoldBorder    = Color{ 176, 142, 54, 255 };
constexpr Color kSubtleBorder  = Color{ 52, 84, 72, 255 };
constexpr Color kTitleGold     = Color{ 232, 194, 78, 255 };
constexpr Color kAccentGreen   = Color{ 62, 168, 102, 255 };
constexpr Color kAccentAmber   = Color{ 196, 148, 42, 255 };
constexpr Color kAccentBlue    = Color{ 48, 138, 164, 255 };
constexpr Color kAccentRed     = Color{ 168, 56, 48, 255 };
constexpr Color kMutedText     = Color{ 158, 182, 172, 255 };
constexpr Color kStatTeal      = Color{ 78, 216, 174, 255 };

bool DrawActionButton(
    Rectangle rect,
    const char* label,
    Vector2 mousePos,
    bool mousePressed,
    bool enabled,
    Color baseColor,
    int fontSize = 14
) {
    bool hovered = enabled && CheckCollisionPointRec(mousePos, rect);
    Color fillColor = !enabled
        ? Color{ 36, 44, 42, 255 }
        : (hovered
            ? Color{
                static_cast<unsigned char>(std::min(255, baseColor.r + 28)),
                static_cast<unsigned char>(std::min(255, baseColor.g + 28)),
                static_cast<unsigned char>(std::min(255, baseColor.b + 28)),
                255
            }
            : Color{ baseColor.r, baseColor.g, baseColor.b, 255 });

    DrawRectangleRec(rect, fillColor);
    DrawRectangleLinesEx(rect, 1.5f, enabled ? kGoldBorder : Color{ 85, 95, 92, 255 });

    int textWidth = MeasureText(label, fontSize);
    int textX = static_cast<int>(rect.x + (rect.width - static_cast<float>(textWidth)) * 0.5f);
    int textY = static_cast<int>(rect.y + (rect.height - static_cast<float>(fontSize)) * 0.5f);
    DrawText(label, textX, textY, fontSize, enabled ? RAYWHITE : Color{ 140, 150, 148, 255 });

    return hovered && mousePressed;
}

void DrawStatBar(Rectangle barRect, float ratio01, Color fillColor) {
    float clamped = std::clamp(ratio01, 0.0f, 1.0f);
    DrawRectangleRec(barRect, Color{ 24, 36, 33, 255 });
    if (clamped > 0.0f) {
        DrawRectangleRec(Rectangle{ barRect.x, barRect.y, barRect.width * clamped, barRect.height }, fillColor);
    }
    DrawRectangleLinesEx(barRect, 1.0f, Color{ 58, 86, 76, 255 });
}

bool TrySpendGoldWoodFood(const ElvenCavalryCost& cost, int& gold, int& wood, int totalFood) {
    if (gold < cost.gold || wood < cost.wood || totalFood < cost.food) {
        return false;
    }
    gold -= cost.gold;
    wood -= cost.wood;
    return true;
}

const char* ShortUnitName(CavalryTypeElfe type) {
    switch (type) {
        case CavalryTypeElfe::ECLAIREUR_SYLVESTRE:
            return "Eclaireur";
        case CavalryTypeElfe::CAVALIER_GRAND_CERF:
            return "Grand Cerf";
        case CavalryTypeElfe::ARCHER_MONTE_AVELORN:
            return "Archer Monte";
        default:
            return "Cavalier";
    }
}

struct CardLayout {
    Rectangle panel;
    Rectangle closeBtn;
    Rectangle btnAdvance;
    Rectangle btnRetreatStep;
    Rectangle btnAttack;
    Rectangle btnTacticalRetreat;
    Rectangle btnSelectAll;
    Rectangle btnClearSel;
    Rectangle cardRect[3];
    Rectangle recruitBtn[3];
};

CardLayout ComputeLayout(int screenW, int screenH) {
    float marginX = 24.0f;
    float marginTop = 52.0f;
    float marginBottom = 24.0f;

    float panelW = std::max(680.0f, static_cast<float>(screenW) - marginX * 2.0f);
    float panelH = std::max(430.0f, static_cast<float>(screenH) - marginTop - marginBottom);
    float px = (static_cast<float>(screenW) - panelW) * 0.5f;
    float py = marginTop;

    CardLayout layout{};
    layout.panel = Rectangle{ px, py, panelW, panelH };

    // Croix de fermeture [X] en haut à droite
    float closeSize = 28.0f;
    layout.closeBtn = Rectangle{
        px + panelW - closeSize - 14.0f,
        py + 12.0f,
        closeSize,
        closeSize
    };

    // Boutons tactiques en haut à droite (décalés à gauche de la croix)
    float tBtnW = 116.0f;
    float tBtnH = 26.0f;
    float tGapX = 8.0f;
    float tGapY = 6.0f;
    float rightStartX = layout.closeBtn.x - 14.0f - (tBtnW * 3.0f + tGapX * 2.0f);
    float topBtnsY = py + 12.0f;

    layout.btnAdvance         = Rectangle{ rightStartX,                        topBtnsY,                  tBtnW, tBtnH };
    layout.btnRetreatStep     = Rectangle{ rightStartX + (tBtnW + tGapX),      topBtnsY,                  tBtnW, tBtnH };
    layout.btnAttack          = Rectangle{ rightStartX + (tBtnW + tGapX) * 2.0f, topBtnsY,              tBtnW, tBtnH };
    layout.btnTacticalRetreat = Rectangle{ rightStartX,                        topBtnsY + tBtnH + tGapY,  tBtnW, tBtnH };
    layout.btnSelectAll       = Rectangle{ rightStartX + (tBtnW + tGapX),      topBtnsY + tBtnH + tGapY,  tBtnW, tBtnH };
    layout.btnClearSel        = Rectangle{ rightStartX + (tBtnW + tGapX) * 2.0f, topBtnsY + tBtnH + tGapY, tBtnW, tBtnH };

    // 3 cartes d'unités en dessous du bandeau de ressources
    float cardsTopY = py + 126.0f;
    float bottomPad = 16.0f;
    float cardH = std::max(250.0f, (py + panelH - bottomPad) - cardsTopY);
    float cardGap = 16.0f;
    float cardsTotalW = panelW - 36.0f;
    float cardW = (cardsTotalW - cardGap * 2.0f) / 3.0f;
    float cardsStartX = px + 18.0f;

    float recruitH = 36.0f;
    for (int i = 0; i < 3; ++i) {
        float cx = cardsStartX + static_cast<float>(i) * (cardW + cardGap);
        layout.cardRect[i] = Rectangle{ cx, cardsTopY, cardW, cardH };
        layout.recruitBtn[i] = Rectangle{
            cx + 14.0f,
            cardsTopY + cardH - recruitH - 12.0f,
            cardW - 28.0f,
            recruitH
        };
    }

    return layout;
}
} // namespace

ElvenCavalryCost CavalryInterfaceElfe::GetUnitCost(CavalryTypeElfe type) {
    switch (type) {
        case CavalryTypeElfe::ECLAIREUR_SYLVESTRE:
            return ElvenCavalryCost{ 60, 25, 2, 3.0f };
        case CavalryTypeElfe::CAVALIER_GRAND_CERF:
            return ElvenCavalryCost{ 110, 45, 3, 4.5f };
        case CavalryTypeElfe::ARCHER_MONTE_AVELORN:
            return ElvenCavalryCost{ 85, 35, 2, 3.8f };
        default:
            return ElvenCavalryCost{ 60, 25, 2, 3.0f };
    }
}

void CavalryInterfaceElfe::OpenAt(Vector2 buildingPos) {
    buildingPos_ = buildingPos;
    CardLayout layout = ComputeLayout(GetScreenWidth(), GetScreenHeight());
    panelBounds_ = layout.panel;
    open_ = true;
    awaitMoveTarget_ = false;
}

void CavalryInterfaceElfe::Close() {
    open_ = false;
    awaitMoveTarget_ = false;
}

void CavalryInterfaceElfe::AdvanceTrainingQueue(float dt, ElvenCavalryUnitSystem& unitSystem, Vector2 spawnBase) {
    if (dt <= 0.0f || trainingQueue_.empty()) {
        currentTrainingTimer_ = 0.0f;
        currentTrainingDuration_ = 0.0f;
        return;
    }

    if (currentTrainingDuration_ <= 0.0f) {
        ElvenCavalryCost cost = GetUnitCost(trainingQueue_.front());
        currentTrainingDuration_ = std::max(0.2f, cost.trainTime);
        currentTrainingTimer_ = currentTrainingDuration_;
    }

    currentTrainingTimer_ -= dt;
    if (currentTrainingTimer_ <= 0.0f) {
        CavalryTypeElfe finishedType = trainingQueue_.front();
        trainingQueue_.pop_front();

        bool stagBuilt = unitSystem.IsStagEnclosureBuilt();
        if (finishedType == CavalryTypeElfe::CAVALIER_GRAND_CERF) {
            unitSystem.SpawnStagCavalryBatch(spawnBase, 1, 28.0f);
        } else if (finishedType == CavalryTypeElfe::ECLAIREUR_SYLVESTRE) {
            Vector2 spawnPos = { spawnBase.x + (stagBuilt ? 0.0f : 36.0f), spawnBase.y + 32.0f };
            unitSystem.SpawnUnit(spawnPos, finishedType);
        } else {
            Vector2 spawnPos = { spawnBase.x - 36.0f, spawnBase.y + 32.0f };
            unitSystem.SpawnUnit(spawnPos, finishedType);
        }

        if (!trainingQueue_.empty()) {
            ElvenCavalryCost nextCost = GetUnitCost(trainingQueue_.front());
            currentTrainingDuration_ = std::max(0.2f, nextCost.trainTime);
            currentTrainingTimer_ = currentTrainingDuration_;
        } else {
            currentTrainingTimer_ = 0.0f;
            currentTrainingDuration_ = 0.0f;
        }
    }
}

bool CavalryInterfaceElfe::Update(
    float dt,
    Vector2 mousePos,
    bool mousePressed,
    ElvenCavalryUnitSystem& unitSystem,
    const CavalryRendererElfe& renderer,
    Vector2 enclosurePos,
    Vector2 defaultTargetPos,
    const std::vector<Enemy>& enemies,
    int& gold,
    int& wood,
    int totalFood
) {
    Vector2 spawnBase = (buildingPos_.x != 0.0f || buildingPos_.y != 0.0f) ? buildingPos_ : enclosurePos;
    AdvanceTrainingQueue(dt, unitSystem, spawnBase);

    if (!open_) {
        return false;
    }

    CardLayout layout = ComputeLayout(GetScreenWidth(), GetScreenHeight());
    panelBounds_ = layout.panel;

    if (IsKeyPressed(KEY_ESCAPE)) {
        Close();
        return true;
    }

    bool insidePanel = CheckCollisionPointRec(mousePos, layout.panel);

    if (awaitMoveTarget_ && mousePressed && !insidePanel) {
        bool onlySelected = unitSystem.HasSelectedUnit();
        unitSystem.OrderAdvance(mousePos, onlySelected);
        awaitMoveTarget_ = false;
        return true;
    }

    if (!mousePressed || !insidePanel) {
        return false;
    }

    if (DrawActionButton(layout.closeBtn, "X", mousePos, mousePressed, true, kAccentRed, 15)) {
        Close();
        return true;
    }

    bool stagUnlocked = unitSystem.IsStagEnclosureBuilt();
    const size_t maxQueueSize = 6;
    bool queueHasRoom = trainingQueue_.size() < maxQueueSize;

    const CavalryTypeElfe types[3] = {
        CavalryTypeElfe::ECLAIREUR_SYLVESTRE,
        CavalryTypeElfe::CAVALIER_GRAND_CERF,
        CavalryTypeElfe::ARCHER_MONTE_AVELORN
    };
    const bool unlocked[3] = { true, stagUnlocked, true };

    for (int i = 0; i < 3; ++i) {
        ElvenCavalryCost cost = GetUnitCost(types[i]);
        bool canAfford = unlocked[i] && queueHasRoom
            && gold >= cost.gold
            && wood >= cost.wood
            && totalFood >= cost.food;

        if (DrawActionButton(layout.recruitBtn[i], "Former", mousePos, mousePressed, canAfford, kAccentGreen, 14)) {
            if (TrySpendGoldWoodFood(cost, gold, wood, totalFood)) {
                trainingQueue_.push_back(types[i]);
            }
            return true;
        }
    }

    bool hasUnits = unitSystem.GetActiveUnitCount() > 0;
    bool onlySelected = unitSystem.HasSelectedUnit();

    if (DrawActionButton(layout.btnAdvance, "Avancer", mousePos, mousePressed, hasUnits, Color{ 44, 112, 74, 255 }, 12)) {
        awaitMoveTarget_ = true;
        return true;
    }

    if (DrawActionButton(layout.btnRetreatStep, "Recul bref", mousePos, mousePressed, hasUnits, Color{ 78, 92, 62, 255 }, 12)) {
        unitSystem.OrderRetreatStep(90.0f, onlySelected);
        return true;
    }

    if (DrawActionButton(layout.btnAttack, "Attaquer", mousePos, mousePressed, hasUnits, kAccentRed, 12)) {
        unitSystem.OrderAttackNearestEnemy(enemies, onlySelected);
        return true;
    }

    if (DrawActionButton(layout.btnTacticalRetreat, "Repli", mousePos, mousePressed, hasUnits, Color{ 118, 84, 34, 255 }, 12)) {
        unitSystem.OrderTacticalRetreat(defaultTargetPos, 2.5f);
        return true;
    }

    if (DrawActionButton(layout.btnSelectAll, "Tout sel.", mousePos, mousePressed, hasUnits, Color{ 46, 78, 104, 255 }, 12)) {
        unitSystem.SelectAll();
        return true;
    }

    if (DrawActionButton(layout.btnClearSel, "Deselect.", mousePos, mousePressed, onlySelected, Color{ 62, 70, 74, 255 }, 12)) {
        unitSystem.ClearSelection();
        return true;
    }

    (void)renderer;
    return true;
}

void CavalryInterfaceElfe::Draw(
    const ElvenCavalryUnitSystem& unitSystem,
    const CavalryRendererElfe& renderer
) const {
    if (!open_) {
        return;
    }

    CardLayout layout = ComputeLayout(GetScreenWidth(), GetScreenHeight());
    Vector2 mousePos = GetMousePosition();

    // Fond du panneau principal et bordure dorée
    DrawRectangleRec(layout.panel, kBgDark);
    DrawRectangleLinesEx(layout.panel, 2.5f, kGoldBorder);

    // Titre et sous-titre à gauche
    DrawText(
        "ENCLOS DES GRANDS CERFS — CAVALERIE ELFIQUE",
        static_cast<int>(layout.panel.x + 18.0f),
        static_cast<int>(layout.panel.y + 14.0f),
        20,
        kTitleGold
    );

    bool stagBuilt = unitSystem.IsStagEnclosureBuilt();
    char subBuf[192];
    std::snprintf(
        subBuf,
        sizeof(subBuf),
        "Cavaliers actifs : %d  |  Cerfs : %s  |  [Clic gauche] Former  |  [Avancer] Cible carte  |  [X / Echap] Fermer",
        unitSystem.GetActiveUnitCount(),
        stagBuilt ? "Debloques" : "Verrouilles"
    );
    DrawText(
        subBuf,
        static_cast<int>(layout.panel.x + 18.0f),
        static_cast<int>(layout.panel.y + 42.0f),
        13,
        kStatTeal
    );

    // Croix de fermeture [X] + boutons tactiques en haut à droite
    bool hasUnits = unitSystem.GetActiveUnitCount() > 0;
    bool onlySelected = unitSystem.HasSelectedUnit();

    DrawActionButton(layout.closeBtn,           "X",                                        mousePos, false, true,         kAccentRed,                15);
    DrawActionButton(layout.btnAdvance,         awaitMoveTarget_ ? "Clic carte..." : "Avancer", mousePos, false, hasUnits,       Color{ 44, 112, 74, 255 }, 12);
    DrawActionButton(layout.btnRetreatStep,     "Recul bref",                                 mousePos, false, hasUnits,       Color{ 78, 92, 62, 255 }, 12);
    DrawActionButton(layout.btnAttack,          "Attaquer",                                   mousePos, false, hasUnits,       kAccentRed,                12);
    DrawActionButton(layout.btnTacticalRetreat, "Repli",                                      mousePos, false, hasUnits,       Color{ 118, 84, 34, 255 }, 12);
    DrawActionButton(layout.btnSelectAll,       "Tout sel.",                                  mousePos, false, hasUnits,       Color{ 46, 78, 104, 255 }, 12);
    DrawActionButton(layout.btnClearSel,        "Deselect.",                                  mousePos, false, onlySelected,   Color{ 62, 70, 74, 255 }, 12);

    // Bandeau horizontal file d'attente / sélection / statut
    Rectangle statusBar{
        layout.panel.x + 18.0f,
        layout.panel.y + 78.0f,
        layout.panel.width - 36.0f,
        34.0f
    };
    DrawRectangleRec(statusBar, kInnerBoxBg);
    DrawRectangleLinesEx(statusBar, 1.0f, kSubtleBorder);

    int barTextY = static_cast<int>(statusBar.y + 10.0f);
    if (!trainingQueue_.empty()) {
        float progress = (currentTrainingDuration_ > 0.0f)
            ? std::clamp(1.0f - (currentTrainingTimer_ / currentTrainingDuration_), 0.0f, 1.0f)
            : 0.0f;
        char qBuf[128];
        std::snprintf(
            qBuf,
            sizeof(qBuf),
            "Formation (%zu) : %s (%.1fs)",
            trainingQueue_.size(),
            ShortUnitName(trainingQueue_.front()),
            std::max(0.0f, currentTrainingTimer_)
        );
        DrawText(qBuf, static_cast<int>(statusBar.x + 12.0f), barTextY, 13, kTitleGold);

        Rectangle qBar{ statusBar.x + 250.0f, statusBar.y + 10.0f, 160.0f, 14.0f };
        DrawStatBar(qBar, progress, kAccentGreen);
    } else {
        DrawText("File d'attente : vide", static_cast<int>(statusBar.x + 12.0f), barTextY, 13, kMutedText);
    }

    // Affichage de l'unité sélectionnée à droite dans le bandeau
    bool drewSelected = false;
    for (const auto& u : unitSystem.GetUnits()) {
        if (u.active && u.selected) {
            const auto& entry = renderer.GetEntry(u.type);
            char selBuf[128];
            std::snprintf(selBuf, sizeof(selBuf), "Selection : %s  |  PV : %d/%d", entry.info.name.c_str(), u.health, u.maxHealth);
            int w = MeasureText(selBuf, 13);
            DrawText(selBuf, static_cast<int>(statusBar.x + statusBar.width - static_cast<float>(w) - 12.0f), barTextY, 13, kTitleGold);
            drewSelected = true;
            break;
        }
    }
    if (!drewSelected) {
        const char* hint = "Aucune unite selectionnee";
        int w = MeasureText(hint, 13);
        DrawText(hint, static_cast<int>(statusBar.x + statusBar.width - static_cast<float>(w) - 12.0f), barTextY, 13, kMutedText);
    }

    // 3 Cartes d'unités détaillées
    const CavalryTypeElfe types[3] = {
        CavalryTypeElfe::ECLAIREUR_SYLVESTRE,
        CavalryTypeElfe::CAVALIER_GRAND_CERF,
        CavalryTypeElfe::ARCHER_MONTE_AVELORN
    };
    const char* badgeLetters[3] = { "E", "G", "A" };
    const Color badgeColors[3] = { kAccentGreen, kAccentAmber, kAccentBlue };
    const char* roleLabels[3] = { "Eclaireur rapide", "Choc & Enclos Cerfs", "Tir mobile Avelorn" };
    const char* descLines[3] = {
        "Cavalerie legere de reconnaissance et harcelement.",
        "Monture noble de charge pour briser les lignes.",
        "Archer a cheval combinant mobilite et tirs soutenus."
    };

    for (int i = 0; i < 3; ++i) {
        Rectangle cRect = layout.cardRect[i];
        bool unlocked = (i != 1) || stagBuilt;

        DrawRectangleRec(cRect, kCardBg);
        DrawRectangleLinesEx(cRect, 1.5f, unlocked ? kSubtleBorder : Color{ 70, 62, 58, 255 });

        // Badge carré à gauche
        Rectangle badge{ cRect.x + 14.0f, cRect.y + 14.0f, 44.0f, 44.0f };
        DrawRectangleRec(badge, unlocked ? badgeColors[i] : Color{ 56, 60, 62, 255 });
        DrawRectangleLinesEx(badge, 1.5f, kGoldBorder);
        int bFont = 22;
        int bW = MeasureText(badgeLetters[i], bFont);
        DrawText(
            badgeLetters[i],
            static_cast<int>(badge.x + (badge.width - static_cast<float>(bW)) * 0.5f),
            static_cast<int>(badge.y + (badge.height - static_cast<float>(bFont)) * 0.5f),
            bFont,
            RAYWHITE
        );

        // Nom de l'unité depuis le renderer si disponible + badge de rôle
        const auto& entry = renderer.GetEntry(types[i]);
        const char* unitTitle = !entry.info.name.empty() ? entry.info.name.c_str() : ShortUnitName(types[i]);
        float textX = badge.x + badge.width + 12.0f;
        DrawText(unitTitle, static_cast<int>(textX), static_cast<int>(cRect.y + 14.0f), 17, kTitleGold);

        Rectangle rolePill{ textX, cRect.y + 37.0f, cRect.width - (textX - cRect.x) - 14.0f, 21.0f };
        DrawRectangleRec(rolePill, kInnerBoxBg);
        DrawRectangleLinesEx(rolePill, 1.0f, Color{ 44, 72, 62, 255 });
        DrawText(roleLabels[i], static_cast<int>(rolePill.x + 8.0f), static_cast<int>(rolePill.y + 4.0f), 12, kMutedText);

        // Description courte
        DrawText(descLines[i], static_cast<int>(cRect.x + 14.0f), static_cast<int>(cRect.y + 68.0f), 12, kMutedText);

        // Bloc de statistiques + barres visuelles
        float statsTop = cRect.y + 92.0f;
        float statsH = std::max(76.0f, cRect.height - 235.0f);
        Rectangle statsBox{ cRect.x + 14.0f, statsTop, cRect.width - 28.0f, statsH };
        DrawRectangleRec(statsBox, kInnerBoxBg);
        DrawRectangleLinesEx(statsBox, 1.0f, Color{ 42, 68, 58, 255 });

        float atkRatio   = (i == 0) ? 0.35f : ((i == 1) ? 0.85f : 0.62f);
        float speedRatio = (i == 0) ? 0.92f : ((i == 1) ? 0.68f : 0.80f);
        const char* statLine = (i == 0)
            ? "ATQ : Rapide   |   Vitesse : Tres haute   |   Cadence : 0.9s"
            : ((i == 1)
                ? "ATQ : Lourde   |   Vitesse : Elevee       |   Cadence : 1.4s"
                : "ATQ : Soutenue |   Vitesse : Haute        |   Cadence : 1.1s");

        DrawText(statLine, static_cast<int>(statsBox.x + 10.0f), static_cast<int>(statsBox.y + 8.0f), 12, RAYWHITE);

        int barLabelY = static_cast<int>(statsBox.y + 28.0f);
        int barY      = barLabelY + 15;
        float halfW   = (statsBox.width - 30.0f) * 0.5f;

        DrawText("Puissance / Charge", static_cast<int>(statsBox.x + 10.0f), barLabelY, 11, kTitleGold);
        DrawStatBar(Rectangle{ statsBox.x + 10.0f, static_cast<float>(barY), halfW, 8.0f }, atkRatio, kTitleGold);

        DrawText("Mobilite", static_cast<int>(statsBox.x + 20.0f + halfW), barLabelY, 11, kStatTeal);
        DrawStatBar(Rectangle{ statsBox.x + 20.0f + halfW, static_cast<float>(barY), halfW, 8.0f }, speedRatio, kStatTeal);

        if (!unlocked) {
            DrawText(
                "Statut : Requis Enclos des Grands Cerfs",
                static_cast<int>(statsBox.x + 10.0f),
                static_cast<int>(statsBox.y + statsBox.height - 17.0f),
                12,
                kAccentRed
            );
        } else {
            DrawText(
                "Statut : Pret",
                static_cast<int>(statsBox.x + 10.0f),
                static_cast<int>(statsBox.y + statsBox.height - 17.0f),
                12,
                kStatTeal
            );
        }

        // Coûts détaillés au-dessus du bouton Former
        ElvenCavalryCost cost = GetUnitCost(types[i]);
        int costStartY = static_cast<int>(layout.recruitBtn[i].y - 54.0f);
        int cxText = static_cast<int>(cRect.x + 16.0f);

        char goldBuf[64];
        char woodBuf[64];
        char foodBuf[64];
        std::snprintf(goldBuf, sizeof(goldBuf), "Or : %d", cost.gold);
        std::snprintf(woodBuf, sizeof(woodBuf), "Bois : %d", cost.wood);
        std::snprintf(foodBuf, sizeof(foodBuf), "Nourriture : %d  (Temps : %.1fs)", cost.food, cost.trainTime);

        DrawText(goldBuf, cxText, costStartY, 12, kTitleGold);
        DrawText(woodBuf, cxText, costStartY + 16, 12, kTitleGold);
        DrawText(foodBuf, cxText, costStartY + 32, 12, unlocked ? kAccentGreen : kMutedText);
        // Bouton Former en bas de carte
        const char* btnLabel = unlocked ? "Former" : "Verrouille";
        DrawActionButton(
            layout.recruitBtn[i],
            btnLabel,
            mousePos,
            false,
            unlocked && (trainingQueue_.size() < 6),
            unlocked ? kAccentGreen : Color{ 65, 65, 65, 255 },
            14
        );
    }

    (void)TrySpendGoldWoodFood;
}