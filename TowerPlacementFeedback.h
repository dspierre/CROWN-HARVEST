//
// Created by pmboulnois on 22/11/2026.
//

#pragma once

#include "raylib.h"
#include "Types.h"

class TowerPlacementFeedback {
public:
    TowerPlacementFeedback() = default;
    ~TowerPlacementFeedback() = default;

    // Signature principale appelée par TowerSystemRenderer::PhaseDRAW
    void DrawGhostPreview(Vector2 pos,
                          TowerType type,
                          float radius,
                          float range,
                          bool canPlace) const;

    // Surcharge enrichie avec affichage du coût en or et d'un motif d'état optionnel
    void DrawGhostPreview(Vector2 pos,
                          TowerType type,
                          float radius,
                          float range,
                          bool canPlace,
                          int cost,
                          const char* statusOverride = nullptr) const;

    // Dessine uniquement le cercle de portée d'attaque
    void DrawRangeIndicator(Vector2 pos,
                            float range,
                            bool canPlace) const;

    // Dessine uniquement l'emprise au sol + le centre de placement
    void DrawFootprintIndicator(Vector2 pos,
                                float radius,
                                bool canPlace) const;

    // Dessine le cartouche texte au-dessus du fantôme
    void DrawGhostLabel(Vector2 pos,
                        TowerType type,
                        float radius,
                        bool canPlace,
                        int cost = -1,
                        const char* statusOverride = nullptr) const;

    void Clear();
};