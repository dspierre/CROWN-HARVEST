#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#include "raylib.h"
#include <cstddef>
#include <vector>
#include "Peasant.h"
#include "Types.h"

struct ResourceNode {
    Vector2 position;
    ResourceType type;
    int remainingAmount;
    bool active;
    int maxAmount = 500;
    float scale = 1.15f;
};

class Environment {
private:
    int m_width;
    int m_height;
    bool m_waveStarted;
    float m_time;
    std::vector<Vector2> m_waypoints;
    std::vector<PathStone> m_pathStones;
    std::vector<ResourceNode> resourceNodes;

    struct AmbientParticle {
        Vector2 pos;
        Vector2 vel;
        float size;
        Color color;
    };

    std::vector<AmbientParticle> m_ambientParticles;
    RenderTexture2D m_staticLayer{};
    bool m_staticLayerReady = false;
    int m_hoveredNodeIndex = -1;
    int m_selectedNodeIndex = -1;

    float GetRiverCenterX(float y) const;
    float GetRiverHalfWidth(float y) const;

    void InitAmbientParticles();
    void BakeStaticLayer();
    void DrawStaticSceneToTarget() const;
    void DrawDetailedPath(const std::vector<Vector2>& waypoints,
                          const std::vector<PathStone>& stones) const;
    void DrawElaborateTree(Vector2 pos, float scale, float time) const;
    void DrawRockCluster(Vector2 pos, float scale) const;
    void DrawBigRockCluster(Vector2 pos, float scale) const;
    void DrawMiniRabbit(Vector2 p, float scale, float time) const;
    void DrawWheatField(Vector2 pos, float scale, float time) const;
    void DrawWoodNode(const ResourceNode& node, float time) const;
    void DrawStoneNode(const ResourceNode& node) const;
    void DrawWheatNode(const ResourceNode& node, float time) const;
    void DrawNodeHoverFeedback(const ResourceNode& node, int index) const;
    void EnsureBridgePathAlignment();
public:
    Environment(int width, int height);
    ~Environment();

    void Init(int screen_width, int screen_height);

    void Draw(float time);

    Environment(const Environment&) = delete;
    Environment& operator=(const Environment&) = delete;
    Environment(Environment&&) = delete;
    Environment& operator=(Environment&&) = delete;

    void Resize(int width, int height);
    void RebuildStaticLayer();
    void Update(float dt);
    void Draw() const;
    void DrawStartButton() const;
    void DrawBackgroundAndRiver(float time) const;
    void DrawPathAndBridge() const;
    void DrawBasesAndScenery(float time) const;
    void DrawAtmosphere() const;

    bool AreWavesStarted() const;
    void SetWavesStarted(bool started) { m_waveStarted = started; }

    float GetNodeClickRadius(const ResourceNode& node) const;
    bool IsPointOnNode(Vector2 point, size_t index) const;
    int GetNodeAtPoint(Vector2 point) const;
    int GetHoveredNodeIndex() const { return m_hoveredNodeIndex; }
    void SetSelectedNodeIndex(int index) { m_selectedNodeIndex = index; }
    int GetSelectedNodeIndex() const { return m_selectedNodeIndex; }

    const std::vector<Vector2>& GetWaypoints() const { return m_waypoints; }
    const std::vector<ResourceNode>& GetResourceNodes() const { return resourceNodes; }
    std::vector<ResourceNode>& GetResourceNodes() { return resourceNodes; }
    const std::vector<ResourceNode>& GetNodes() const { return resourceNodes; }
    std::vector<ResourceNode>& GetNodes() { return resourceNodes; }
};

#endif // ENVIRONMENT_H