//
// Created by pmboulnois on 24/11/2026.
//
#include "PeasantOrderPanel.h"
#include <algorithm>
#include <cmath>

void PeasantOrderPanel::SelectPeasant(int index) {
    selectedIndex_ = index;
    statusMessage_.clear();
}

void PeasantOrderPanel::ClearSelection() {
    selectedIndex_ = -1;
    statusMessage_.clear();
}

bool PeasantOrderPanel::HasValidSelection(const std::vector<Paysan>& peasants) const {
    return selectedIndex_ >= 0 && selectedIndex_ < static_cast<int>(peasants.size());
}

const char* PeasantOrderPanel::GetTaskLabel(const Paysan& peasant) {
    if (peasant.etat == EtatPaysan::LIBRE || peasant.ressourcePortee == TypeRessource::AUCUNE) {
        return "Libre";
    }
    switch (peasant.ressourcePortee) {
        case TypeRessource::BOIS:       return "Bois";
        case TypeRessource::NOURRITURE: return "Nourriture";
        case TypeRessource::PIERRE:     return "Pierre";
        case TypeRessource::AUCUNE:     return "Libre";
    }
    return "Libre";
}

Vector2 PeasantOrderPanel::GetVisualPosition(int index, PeasantManager& peasantManager) {
    const int safeIndex = std::max(0, index);
    const auto& visualPeasants = peasantManager.GetPeasants();
    if (index >= 0 && index < static_cast<int>(visualPeasants.size())) {
        return visualPeasants[index].position;
    }
    return { 160.0f + static_cast<float>(safeIndex) * 45.0f, 460.0f };
}

BatimentProduction* PeasantOrderPanel::FindOrCreateBuildingType(
    std::vector<BatimentProduction>& buildings,
    TypeBatiment type
) {
    for (auto& b : buildings) {
        if (b.type == type) {
            return &b;
        }
    }
    int nextId = 1;
    for (const auto& b : buildings) {
        if (b.id >= nextId) {
            nextId = b.id + 1;
        }
    }
    const int maxP = (type == TypeBatiment::FERME) ? 2 : ((type == TypeBatiment::MAISON) ? 0 : 3);
    const double baseP = (type == TypeBatiment::FERME) ? 4.0 : ((type == TypeBatiment::MAISON) ? 0.0 : 1.5);
    const double bonusP = (type == TypeBatiment::FERME) ? 4.0 : ((type == TypeBatiment::MAISON) ? 0.0 : 1.5);
    buildings.push_back(BatimentProduction{nextId, type, 0, maxP, baseP, bonusP});
    return &buildings.back();
}

void PeasantOrderPanel::ResyncPeasantCounters(
    std::vector<Paysan>& peasants,
    std::vector<BatimentProduction>& buildings,
    GestionRessources& resources
) {
    int assignedTotal = 0;
    for (auto& b : buildings) {
        b.paysansAssignes = 0;
    }
    for (const auto& p : peasants) {
        if (p.etat != EtatPaysan::LIBRE && p.batimentCibleId != -1) {
            assignedTotal += 1;
            if (BatimentProduction* b = TrouverBatimentParId(buildings, p.batimentCibleId)) {
                b->paysansAssignes += 1;
            }
        }
    }
    resources.paysansTotaux = std::max(static_cast<int>(peasants.size()), assignedTotal);
    resources.paysansDisponibles = std::max(0, resources.paysansTotaux - assignedTotal);
}

void PeasantOrderPanel::AssignResource(
    Paysan& peasant,
    TypeBatiment buildingType,
    const char* resourceName,
    std::vector<Paysan>& peasants,
    std::vector<BatimentProduction>& buildings,
    GestionRessources& resources
) {
    ResyncPeasantCounters(peasants, buildings, resources);
    BatimentProduction* b = FindOrCreateBuildingType(buildings, buildingType);
    if (b == nullptr) {
        statusMessage_ = "Batiment introuvable";
        return;
    }
    const bool ok = AssignerPaysanCible(peasant, *b, buildings, resources);
    if (ok) {
        statusMessage_ = std::string("Assigne -> ") + resourceName;
    } else if (b->paysansAssignes >= b->paysansMax) {
        statusMessage_ = std::string(resourceName) + " complet";
    } else {
        statusMessage_ = "Aucun paysan dispo";
    }
}

bool PeasantOrderPanel::HandlePanelClick(
    Vector2 mouse,
    bool leftClickPressed,
    std::vector<Paysan>& peasants,
    std::vector<BatimentProduction>& buildings,
    GestionRessources& resources,
    BuildingShop& buildingShop,
    bool& clickConsumed
) {
    if (!leftClickPressed || !HasValidSelection(peasants)) {
        return false;
    }
    if (!CheckCollisionPointRec(mouse, panelRect_)) {
        return false;
    }

    clickConsumed = true;
    Paysan& p = peasants[selectedIndex_];

    if (CheckCollisionPointRec(mouse, btnConstruire_)) {
        buildingShop.SetOpen(true);
        ClearSelection();
    } else if (CheckCollisionPointRec(mouse, btnBois_)) {
        AssignResource(p, TypeBatiment::SCIERIE, "Bois", peasants, buildings, resources);
    } else if (CheckCollisionPointRec(mouse, btnNourriture_)) {
        AssignResource(p, TypeBatiment::FERME, "Nourriture", peasants, buildings, resources);
    } else if (CheckCollisionPointRec(mouse, btnPierre_)) {
        AssignResource(p, TypeBatiment::CARRIERE, "Pierre", peasants, buildings, resources);
    } else if (CheckCollisionPointRec(mouse, btnLiberer_)) {
        LibererPaysan(p, buildings, resources);
        ResyncPeasantCounters(peasants, buildings, resources);
        statusMessage_ = "Paysan libere";
    } else if (CheckCollisionPointRec(mouse, btnFermer_)) {
        ClearSelection();
    }
    return true;
}

bool PeasantOrderPanel::TrySelectPeasantOnClick(
    Vector2 mouse,
    bool leftClickPressed,
    bool canInteract,
    const std::vector<Paysan>& peasants,
    PeasantManager& peasantManager,
    bool& clickConsumed
) {
    if (!leftClickPressed || !canInteract) {
        return false;
    }
    for (int i = 0; i < static_cast<int>(peasants.size()); ++i) {
        const Vector2 posTest = GetVisualPosition(i, peasantManager);
        if (CheckCollisionPointCircle(mouse, posTest, 26.0f)) {
            SelectPeasant(i);
            clickConsumed = true;
            return true;
        }
    }
    return false;
}

void PeasantOrderPanel::DrawWorldIndicator(
    float time,
    const std::vector<Paysan>& peasants,
    PeasantManager& peasantManager
) const {
    if (!HasValidSelection(peasants)) {
        return;
    }
    const Paysan& pSel = peasants[selectedIndex_];
    const Vector2 posSel = GetVisualPosition(selectedIndex_, peasantManager);
    const float pulse = 22.0f + 2.5f * std::sin(time * 6.0f);

    DrawCircle(static_cast<int>(posSel.x), static_cast<int>(posSel.y), pulse, Color{ 255, 215, 0, 45 });
    DrawCircleLines(static_cast<int>(posSel.x), static_cast<int>(posSel.y), pulse, GOLD);

    const char* tache = GetTaskLabel(pSel);
    const char* badgeText = TextFormat("#%d : %s", pSel.id, tache);
    const int badgeW = MeasureText(badgeText, 13) + 12;
    const int badgeX = static_cast<int>(posSel.x) - badgeW / 2;
    const int badgeY = static_cast<int>(posSel.y) - 38;

    DrawRectangleRounded(
        Rectangle{ static_cast<float>(badgeX), static_cast<float>(badgeY), static_cast<float>(badgeW), 20.0f },
        0.3f, 6, Color{ 20, 24, 32, 220 }
    );
    DrawText(badgeText, badgeX + 6, badgeY + 3, 13, GOLD);
}

void PeasantOrderPanel::DrawPanel(
    Vector2 mouse,
    const std::vector<Paysan> &peasants,
    std::vector<BatimentProduction> &buildings
) const {
    if (!HasValidSelection(peasants)) {
        return;
    }

    const Paysan& pSel = peasants[selectedIndex_];
    const char* tache = GetTaskLabel(pSel);

    auto getTaskColor = [](TypeRessource res) -> Color {
        switch (res) {
            case TypeRessource::BOIS:       return Color{ 166, 104, 46, 255 };
            case TypeRessource::NOURRITURE: return Color{ 106, 184, 74, 255 };
            case TypeRessource::PIERRE:     return Color{ 152, 162, 178, 255 };
            case TypeRessource::AUCUNE:     return Color{ 120, 130, 148, 255 };
        }
        return Color{ 120, 130, 148, 255 };
    };

    auto getStateName = [](EtatPaysan etat) -> const char* {
        switch (etat) {
            case EtatPaysan::LIBRE:          return "LIBRE";
            case EtatPaysan::VERS_BATIMENT:  return "EN ROUTE";
            case EtatPaysan::RECOLTE:        return "RECOLTE";
            case EtatPaysan::RETOUR_STOCK:   return "RETOUR";
        }
        return "LIBRE";
    };

    DrawRectangle(
        static_cast<int>(panelRect_.x) + 4,
        static_cast<int>(panelRect_.y) + 4,
        static_cast<int>(panelRect_.width),
        static_cast<int>(panelRect_.height),
        Color{ 0, 0, 0, 110 }
    );
    DrawRectangleRounded(panelRect_, 0.08f, 10, Color{ 18, 22, 30, 242 });
    DrawRectangleRoundedLinesEx(panelRect_, 0.08f, 10, 1.5f, Color{ 212, 175, 55, 220 });

    DrawRectangleRounded(headerRect_, 0.16f, 8, Color{ 34, 41, 56, 255 });
    DrawText(TextFormat("PAYSAN #%d", pSel.id), 1030, 117, 15, GOLD);
    DrawText(TextFormat("Etat : %s", getStateName(pSel.etat)), 1030, 135, 12, LIGHTGRAY);

    const Color accentTache = getTaskColor(pSel.ressourcePortee);
    DrawText(TextFormat("Tache : %s", tache), 1030, 162, 14, accentTache);

    constexpr Rectangle sacBg = { 1030.0f, 182.0f, 216.0f, 12.0f };
    const float ratioSac = (pSel.capaciteMax > 0.0)
        ? std::clamp(static_cast<float>(pSel.quantitePortee / pSel.capaciteMax), 0.0f, 1.0f)
        : 0.0f;
    DrawRectangleRounded(sacBg, 0.4f, 6, Color{ 10, 12, 16, 255 });
    DrawRectangleRounded(
        Rectangle{ sacBg.x, sacBg.y, sacBg.width * ratioSac, sacBg.height },
        0.4f, 6, accentTache
    );
    DrawText(
        TextFormat("Sac %.0f/%.0f", pSel.quantitePortee, pSel.capaciteMax),
        1186, 181, 10, WHITE
    );

    auto drawStyledBtn = [&](Rectangle r, const char* label, Color badgeCol, Color fillCol) {
        const bool hover = CheckCollisionPointRec(mouse, r);
        const Color bg = hover ? Color{ 52, 62, 82, 255 } : fillCol;
        DrawRectangleRounded(r, 0.22f, 8, bg);
        DrawRectangleRoundedLinesEx(
            r, 0.22f, 8, 1.0f,
            hover ? GOLD : Color{ 90, 102, 124, 180 }
        );
        DrawRectangle(
            static_cast<int>(r.x) + 6,
            static_cast<int>(r.y) + 6,
            6,
            static_cast<int>(r.height) - 12,
            badgeCol
        );
        DrawText(label, static_cast<int>(r.x) + 20, static_cast<int>(r.y) + 8, 13, WHITE);
    };
    const BatimentProduction* bScierie  = TrouverBatimentParId(buildings, 1);
    const BatimentProduction* bFerme    = TrouverBatimentParId(buildings, 2);
    const BatimentProduction* bCarriere = TrouverBatimentParId(buildings, 3);
    const char* lblBois = TextFormat(
        "Bois (%d/%d)",
        bScierie ? bScierie->paysansAssignes : 0,
        bScierie ? bScierie->paysansMax : 3
    );
    const char* lblNourriture = TextFormat(
        "Nourriture (%d/%d)",
        bFerme ? bFerme->paysansAssignes : 0,
        bFerme ? bFerme->paysansMax : 2
    );
    const char* lblPierre = TextFormat(
        "Pierre (%d/%d)",
        bCarriere ? bCarriere->paysansAssignes : 0,
        bCarriere ? bCarriere->paysansMax : 3
    );
    drawStyledBtn(btnConstruire_, "Construire batiment", SKYBLUE, Color{ 28, 36, 50, 255 });
    drawStyledBtn(btnBois_, lblBois, Color{ 166, 104, 46, 255 }, Color{ 28, 36, 50, 255 });
    drawStyledBtn(btnNourriture_, lblNourriture, Color{ 106, 184, 74, 255 }, Color{ 28, 36, 50, 255 });
    drawStyledBtn(btnPierre_, lblPierre, Color{ 152, 162, 178, 255 }, Color{ 28, 36, 50, 255 });
    drawStyledBtn(btnLiberer_, "Liberer", GOLD, Color{ 44, 38, 24, 255 });
    drawStyledBtn(btnFermer_, "Fermer", Color{ 215, 85, 85, 255 }, Color{ 48, 26, 28, 255 });
    if (!statusMessage_.empty()) {
        DrawText(statusMessage_.c_str(), 1028, 380, 11, GOLD);
    }
}