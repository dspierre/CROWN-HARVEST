//
// Created by pmboulnois on 19/11/2026.
//

#ifndef UNTITLED2_TECHNOLOGYTREEVIEW_H
#define UNTITLED2_TECHNOLOGYTREEVIEW_H

#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include "raylib.h"
#include "TechnologyData.h"
#include "TechnologyData.Elfe.h"

class TechnologyTree;
class ElfTechnologyTree;
class FactionTechResolver;

enum class TechNodeVisualState {
    LOCKED,
    AVAILABLE,
    IN_PROGRESS,
    UNLOCKED
};

enum class TechViewActionType {
    NONE,
    NODE_SELECTED,
    START_RESEARCH,
    CANCEL_RESEARCH
};

struct TechViewAction {
    TechViewActionType type = TechViewActionType::NONE;
    TechnologyType technology = TechnologyType::COUNT;
    std::string elfTechId; // Utilisé lorsque la faction active est ELF
};

class TechnologyTreeView {
public:
    TechnologyTreeView(int screenWidth, int screenHeight, const TechnologyTree* tree = nullptr);
    ~TechnologyTreeView();

    void SetTechnologyTree(const TechnologyTree* tree) { m_tree = tree; }
    void SetFactionResolver(const FactionTechResolver* resolver);
    const FactionTechResolver* GetFactionResolver() const { return m_resolver; }
    bool IsElfMode() const;

    void SetVisible(bool visible) { m_visible = visible; }
    bool IsVisible() const { return m_visible; }
    void Toggle() { m_visible = !m_visible; }

    void Resize(int screenWidth, int screenHeight);
    void ResetView();

    // Sélection / carte d'action au clic (mode générique)
    void SetSelectedNode(TechnologyType type);
    TechnologyType GetSelectedNode() const { return m_selectedNode; }
    void ClearSelection();

    // Sélection d'un nœud elfique par identifiant
    void SetSelectedElfNode(const std::string& techId);
    const std::string& GetSelectedElfNode() const { return m_selectedElfNode; }

    // Définit la technologie actuellement en recherche (générique ou elfique)
    void SetActiveResearch(TechnologyType type, float progress01);
    void SetActiveElfResearch(const std::string& techId, float progress01);
    void ClearActiveResearch();

    // Retourne l'action déclenchée (sélection, lancement ou annulation de recherche)
    TechViewAction UpdateWithAction(Vector2 mouse, float dt);

    // Compatibilité : retourne la technologie cliquée (ou TechnologyType::COUNT si aucune)
    TechnologyType Update(Vector2 mouse, float dt);

    void Draw(Vector2 mouse) const;

private:
    struct NodeLayout {
        TechnologyType type = TechnologyType::COUNT;
        std::string elfTechId;
        int classIndex = 0; // 0: Économie, 1: Militaire, 2: Défense
        int columnIndex = 0; // 0 à 11
        Vector2 center{0.0f, 0.0f}; // Coordonnées dans l'espace monde de l'arbre
        float radius = 24.0f;
        TechnologyClass techClass;

        NodeLayout() = default;

        NodeLayout(TechnologyType type, TechnologyClass technology_class, int col, Vector2 vector2, float k_node_radius);
    };

    void LoadIcons();
    void UnloadIcons();
    void BuildLayouts();
    TechNodeVisualState GetNodeState(const NodeLayout& node) const;
    TechNodeVisualState GetNodeState(TechnologyType type) const;
    Color GetClassColor(int classIndex) const;
    Color GetClassColor(TechnologyClass techClass) const;
    Vector2 ScreenToWorld(Vector2 screenPos) const;
    Vector2 WorldToScreen(Vector2 worldPos) const;
    void DrawAmbientBackground() const;
    void DrawRootBranches() const;
    void DrawNodeIcon(const NodeLayout& node, Vector2 center, float radius, Color accent, float alpha) const;
    void DrawNodeIcon(TechnologyType type, Vector2 center, float radius, Color accent, float alpha) const;
    void DrawFallbackNodeSymbol(const NodeLayout& node, Vector2 center, Color accent, float alpha) const;
    void DrawFallbackNodeSymbol(TechnologyType type, Vector2 center, Color accent, float alpha) const;
    Rectangle GetActionPanelRect() const;
    Rectangle GetActionButtonRect(Rectangle panelRect) const;
    Rectangle GetCloseButtonRect(Rectangle panelRect) const;
    void DrawSelectedActionPanel() const;

    int m_screenWidth;
    int m_screenHeight;
    bool m_visible;
    const TechnologyTree* m_tree;
    const FactionTechResolver* m_resolver = nullptr;

    // Caméra / vue de l'arbre
    Vector2 m_panOffset;
    float m_zoom;
    bool m_isPanning;
    Vector2 m_lastPanMouse;

    // Sélection & recherche en cours
    TechnologyType m_selectedNode;
    std::string m_selectedElfNode;
    TechnologyType m_activeResearch;
    std::string m_activeElfResearch;
    float m_researchProgress;

    std::vector<NodeLayout> m_nodes;
    std::unordered_map<int, Texture2D> m_icons;
    Vector2 m_rootCenter;
    float m_rootRadius;
};

#endif // UNTITLED2_TECHNOLOGYTREEVIEW_H