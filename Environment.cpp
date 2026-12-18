#include "Environment.h"
#include "EnvironmentDrawAnimals.h"
#include "raymath.h"
#include <algorithm>
#include <cmath>
namespace {
    static const Color INK_COLOR = { 44, 52, 42, 255 };
    static const Color GRASS_BASE = { 86, 146, 68, 255 };
    static const Color PATH_OUTLINE = INK_COLOR;
    static const Color PATH_BORDER = { 108, 76, 46, 255 };
    static const Color PATH_DIRT = { 196, 158, 108, 255 };
    static const Color PATH_CENTER = { 218, 185, 138, 225 };
    static const Color RIVER_BANK = { 168, 146, 98, 255 };
    static const Color RIVER_BANK_EDGE = { 132, 110, 70, 255 };
    struct MapLayout {
        float riverRatioX = 0.72f;
        Rectangle startButton = { 540.0f, 24.0f, 180.0f, 34.0f };
        Rectangle castleBounds = { 1080.0f, 450.0f, 140.0f, 130.0f };
        Vector2 rabbitPos = { 510.0f, 360.0f };
        Vector2 windmillPos = { 1035.0f, 395.0f };
        int bridgeCenterY = 300;
        int bridgeHeight = 52;
        int bridgeHalfWidth = 38;
        int ambientParticleCount = 18;
    };
    struct SceneryTree {
        Vector2 pos;
        float scale;
    };
    struct SceneryRock {
        Vector2 pos;
        float scale;
    };
    struct WheatPlot {
        Vector2 pos;
        float scale;
        float phase;
    };
    struct WheatStack {
        Vector2 pos;
        float scale;
    };
    struct ReedClump {
        Vector2 pos;
        float scale;
        float phase;
    };
    constexpr MapLayout LAYOUT{};
    void DrawOutlinedCircle(int cx, int cy, float radius, Color fill, Color outline = INK_COLOR) {
        DrawCircle(cx, cy, radius, fill);
        DrawCircleLines(cx, cy, radius, outline);
    }
    void DrawCastleApproachPath() {
        // Allée courbe continue qui relie le virage (860, 520) au parvis du château
        constexpr Vector2 PTS[] = {
            { 860.0f, 520.0f },
            { 895.0f, 542.0f },
            { 940.0f, 562.0f },
            { 995.0f, 574.0f },
            { 1055.0f, 576.0f },
            { 1110.0f, 568.0f },
            { 1148.0f, 552.0f }
        };
        for (size_t i = 0; i + 1 < std::size(PTS); ++i) {
            DrawLineEx(PTS[i], PTS[i + 1], 22.0f, Fade(INK_COLOR, 0.75f));
            DrawLineEx(PTS[i], PTS[i + 1], 18.0f, Color{ 116, 86, 54, 255 });
            DrawLineEx(PTS[i], PTS[i + 1], 13.0f, Color{ 188, 154, 108, 255 });
            DrawLineEx(PTS[i], PTS[i + 1], 6.0f, Color{ 212, 182, 138, 210 });
        }
        for (size_t i = 1; i + 1 < std::size(PTS); ++i) {
            DrawCircleV(PTS[i], 9.0f, Color{ 116, 86, 54, 255 });
            DrawCircleV(PTS[i], 6.5f, Color{ 188, 154, 108, 255 });
        }
    }
    void DrawCastleComplex(const Rectangle& castle) {
        // Parvis dallé devant l'entrée du château
        Rectangle forecourt = { castle.x + 38.0f, castle.y + castle.height - 6.0f, 64.0f, 24.0f };
        DrawRectangleRounded(forecourt, 0.35f, 6, Color{ 164, 160, 150, 225 });
        DrawRectangleRoundedLinesEx(forecourt, 0.35f, 6, 1.5f, INK_COLOR);
        // Ombre portée générale
        DrawRectangleRounded({ castle.x + 6.0f, castle.y + 8.0f, castle.width, castle.height },
                             0.14f, 8, Fade(BLACK, 0.34f));
        // Murs d'enceinte en pierre chaude/ardoise
        DrawRectangleRounded(castle, 0.14f, 8, Color{ 126, 132, 144, 255 });
        DrawRectangleRoundedLinesEx(castle, 0.14f, 8, 2.5f, INK_COLOR);
        // Cour intérieure
        DrawRectangle(1096, 466, 108, 98, Color{ 102, 108, 120, 255 });
        DrawRectangleLines(1096, 466, 108, 98, Fade(INK_COLOR, 0.65f));
        // Créneaux haut et bas
        for (int cx = 1096; cx <= 1196; cx += 25) {
            DrawRectangle(cx, 452, 11, 7, Color{ 176, 182, 194, 255 });
            DrawRectangleLines(cx, 452, 11, 7, INK_COLOR);
            DrawRectangle(cx, 571, 11, 7, Color{ 176, 182, 194, 255 });
            DrawRectangleLines(cx, 571, 11, 7, INK_COLOR);
        }
        // Donjon central
        DrawRectangle(1114, 476, 72, 64, Fade(BLACK, 0.25f));
        DrawRectangle(1112, 474, 72, 64, Color{ 162, 168, 180, 255 });
        DrawLine(1114, 476, 1182, 476, Color{ 202, 208, 220, 255 });
        DrawRectangleLines(1112, 474, 72, 64, INK_COLOR);
        // Fenêtres à meneaux
        DrawRectangle(1125, 486, 11, 14, Color{ 252, 218, 116, 255 });
        DrawRectangleLines(1125, 486, 11, 14, INK_COLOR);
        DrawLine(1130, 486, 1130, 500, INK_COLOR);
        DrawRectangle(1160, 486, 11, 14, Color{ 252, 218, 116, 255 });
        DrawRectangleLines(1160, 486, 11, 14, INK_COLOR);
        DrawLine(1165, 486, 1165, 500, INK_COLOR);
        // Portail voûté en bois et pierre
        DrawRectangle(1137, 508, 22, 30, Color{ 142, 148, 160, 255 });
        DrawRectangleLines(1137, 508, 22, 30, INK_COLOR);
        DrawRectangle(1140, 512, 16, 26, Color{ 84, 50, 26, 255 });
        DrawRectangleLines(1140, 512, 16, 26, INK_COLOR);
        DrawLine(1148, 512, 1148, 538, INK_COLOR);
        // 4 tours d'angle avec toits coniques
        constexpr Vector2 TOWERS[] = {
            { 1088.0f, 458.0f }, { 1212.0f, 458.0f }, { 1088.0f, 572.0f }, { 1212.0f, 572.0f }
        };
        for (const auto& tw : TOWERS) {
            DrawCircleV({ tw.x + 2.0f, tw.y + 3.0f }, 15.0f, Fade(BLACK, 0.28f));
            DrawOutlinedCircle(static_cast<int>(tw.x), static_cast<int>(tw.y), 15.0f, Color{ 154, 160, 174, 255 });
            DrawCircleV({ tw.x - 2.0f, tw.y - 2.0f }, 10.0f, Color{ 188, 194, 206, 255 });
            // Petit toit conique vu du dessus
            DrawOutlinedCircle(static_cast<int>(tw.x), static_cast<int>(tw.y), 9.5f, Color{ 148, 68, 54, 255 });
            DrawCircleV({ tw.x - 2.0f, tw.y - 2.0f }, 4.5f, Color{ 182, 92, 74, 235 });
        }
    }
    void DrawBushCluster(Vector2 pos, float scale, float time) {
        float sway = sinf(time * 2.4f + pos.x * 0.04f) * 1.4f;
        DrawEllipse(static_cast<int>(pos.x + 2.5f * scale), static_cast<int>(pos.y + 8.5f * scale),
                    17.5f * scale, 8.5f * scale, Fade(BLACK, 0.26f));
        DrawOutlinedCircle(static_cast<int>(pos.x - 7.0f * scale + sway), static_cast<int>(pos.y - 2.0f * scale),
                         9.5f * scale, Color{ 40, 104, 44, 255 });
        DrawOutlinedCircle(static_cast<int>(pos.x + 7.0f * scale + sway), static_cast<int>(pos.y - 2.0f * scale),
                         9.5f * scale, Color{ 46, 118, 50, 255 });
        DrawOutlinedCircle(static_cast<int>(pos.x + sway), static_cast<int>(pos.y - 6.5f * scale),
                         12.0f * scale, Color{ 70, 150, 68, 255 });
        DrawCircle(static_cast<int>(pos.x - 2.5f * scale + sway), static_cast<int>(pos.y - 9.0f * scale),
                   6.5f * scale, Color{ 104, 184, 90, 255 });

        DrawCircle(static_cast<int>(pos.x - 4.0f * scale + sway), static_cast<int>(pos.y - 5.0f * scale),
                   2.2f * scale, Color{ 250, 226, 118, 245 });
        DrawCircle(static_cast<int>(pos.x + 4.0f * scale + sway), static_cast<int>(pos.y - 3.0f * scale),
                   2.0f * scale, Color{ 238, 96, 96, 240 });
    }
    void DrawFlowerPatch(Vector2 pos, float scale) {
        DrawCircleV({ pos.x + 1.0f, pos.y + 1.5f }, 3.2f * scale, Fade(BLACK, 0.16f));
        DrawCircleV(pos, 2.8f * scale, Color{ 248, 224, 112, 245 });
        DrawCircleV({ pos.x + 6.0f * scale, pos.y + 3.0f * scale }, 2.2f * scale, Color{ 242, 134, 152, 235 });
        DrawCircleV({ pos.x - 5.0f * scale, pos.y + 4.0f * scale }, 2.2f * scale, Color{ 146, 198, 246, 235 });
    }
    void DrawVillageHouse(Vector2 pos, float scale) {
        int w = static_cast<int>(28.0f * scale);
        int h = static_cast<int>(18.0f * scale);
        int rw = static_cast<int>(34.0f * scale);
        int rh = static_cast<int>(13.0f * scale);
        int x = static_cast<int>(pos.x) - w / 2;
        int y = static_cast<int>(pos.y) - h / 2;
        DrawRectangle(x + 3, y + 4, w, h, Fade(BLACK, 0.28f));
        DrawRectangle(x, y + rh / 2, w, h, Color{ 228, 214, 186, 255 });
        DrawRectangleLines(x, y + rh / 2, w, h, INK_COLOR);
        int rx = static_cast<int>(pos.x) - rw / 2;
        int ry = y - rh / 2 + 2;
        DrawRectangle(rx, ry, rw, rh, Color{ 178, 82, 52, 255 });
        DrawLine(rx + 2, ry + 2, rx + rw - 2, ry + 2, Color{ 206, 112, 78, 255 });
        DrawRectangleLines(rx, ry, rw, rh, INK_COLOR);
        DrawRectangle(x + w / 2 - 3, y + rh / 2 + h - 8, 6, 8, Color{ 108, 68, 38, 255 });
        DrawRectangleLines(x + w / 2 - 3, y + rh / 2 + h - 8, 6, 8, INK_COLOR);
        DrawRectangle(x + 4, y + rh / 2 + 4, 5, 5, Color{ 248, 214, 114, 255 });
        DrawRectangleLines(x + 4, y + rh / 2 + 4, 5, 5, INK_COLOR);
    }
    void DrawWheatStack(Vector2 pos, float scale) {
        DrawEllipse(static_cast<int>(pos.x + 2.5f * scale), static_cast<int>(pos.y + 6.5f * scale),
                    13.5f * scale, 6.5f * scale, Fade(BLACK, 0.28f));
        DrawOutlinedCircle(static_cast<int>(pos.x), static_cast<int>(pos.y),
                         10.0f * scale, Color{ 212, 168, 58, 255 });
        DrawCircle(static_cast<int>(pos.x - 2.2f * scale), static_cast<int>(pos.y - 2.2f * scale),
                   5.8f * scale, Color{ 246, 214, 110, 255 });
        DrawCircleLines(static_cast<int>(pos.x), static_cast<int>(pos.y),
                        6.8f * scale, Color{ 132, 96, 24, 255 });
    }
    void DrawWindmill(Vector2 pos, float scale, float time) {
        int cx = static_cast<int>(pos.x);
        int cy = static_cast<int>(pos.y);
        DrawEllipse(static_cast<int>(pos.x + 3.5f * scale), static_cast<int>(pos.y + 12.5f * scale),
                    21.5f * scale, 9.5f * scale, Fade(BLACK, 0.30f));
        DrawOutlinedCircle(cx, cy, 16.0f * scale, Color{ 174, 166, 150, 255 });
        DrawCircle(static_cast<int>(pos.x - 2.5f * scale), static_cast<int>(pos.y - 2.5f * scale),
                   11.0f * scale, Color{ 208, 200, 184, 255 });
        DrawOutlinedCircle(cx, static_cast<int>(pos.y - 4.0f * scale),
                         11.5f * scale, Color{ 146, 74, 46, 255 });
        DrawCircle(static_cast<int>(pos.x - 2.0f * scale), static_cast<int>(pos.y - 6.0f * scale),
                   6.5f * scale, Color{ 174, 96, 62, 255 });
        DrawRectangle(static_cast<int>(pos.x - 3.0f * scale), static_cast<int>(pos.y + 5.0f * scale),
                      static_cast<int>(6.0f * scale), static_cast<int>(7.0f * scale), Color{ 94, 58, 30, 255 });
        DrawRectangleLines(static_cast<int>(pos.x - 3.0f * scale), static_cast<int>(pos.y + 5.0f * scale),
                           static_cast<int>(6.0f * scale), static_cast<int>(7.0f * scale), INK_COLOR);
        Vector2 hub = { pos.x, pos.y - 5.0f * scale };
        float angle = time * 1.15f;
        float armLen = 22.0f * scale;
        for (int i = 0; i < 4; ++i) {
            float a = angle + static_cast<float>(i) * (PI * 0.5f);
            Vector2 dir = { cosf(a), sinf(a) };
            Vector2 perp = { -sinf(a), cosf(a) };
            Vector2 tip = Vector2Add(hub, Vector2Scale(dir, armLen));
            DrawLineEx(hub, tip, 3.0f * scale, INK_COLOR);
            DrawLineEx(hub, tip, 1.6f * scale, Color{ 120, 78, 42, 255 });
            Vector2 bladeStart = Vector2Add(hub, Vector2Scale(dir, 7.5f * scale));
            Vector2 bladeEnd = Vector2Add(hub, Vector2Scale(dir, armLen));
            Vector2 b1 = Vector2Add(bladeStart, Vector2Scale(perp, 4.2f * scale));
            Vector2 b2 = Vector2Add(bladeEnd, Vector2Scale(perp, 4.2f * scale));
            Vector2 b3 = Vector2Add(bladeEnd, Vector2Scale(perp, -1.2f * scale));
            Vector2 b4 = Vector2Add(bladeStart, Vector2Scale(perp, -1.2f * scale));
            DrawTriangle(b1, b4, b2, Color{ 242, 232, 206, 250 });
            DrawTriangle(b2, b4, b3, Color{ 242, 232, 206, 250 });
            DrawLineEx(b1, b2, 1.2f, INK_COLOR);
            DrawLineEx(b2, b3, 1.2f, INK_COLOR);
            DrawLineEx(b3, b4, 1.2f, INK_COLOR);
            DrawLineEx(b4, b1, 1.2f, INK_COLOR);
        }
        DrawOutlinedCircle(static_cast<int>(hub.x), static_cast<int>(hub.y),
                         3.6f * scale, Color{ 130, 84, 44, 255 });
    }
    void DrawRiverReeds(Vector2 pos, float scale, float time) {
        float sway = sinf(time * 2.8f + pos.y * 0.05f) * 2.4f * scale;
        constexpr float OFFSETS_X[] = { -5.0f, -1.5f, 2.0f, 5.5f };
        constexpr float HEIGHTS[]   = { 11.0f, 14.0f, 12.5f, 10.0f };

        for (int i = 0; i < 4; ++i) {
            float bx = pos.x + OFFSETS_X[i] * scale;
            float by = pos.y;
            float tx = bx + sway + (OFFSETS_X[i] * 0.25f);
            float ty = by - HEIGHTS[i] * scale;

            DrawLineEx({ bx, by }, { tx, ty }, 1.6f * scale, Color{ 62, 118, 52, 255 });
            DrawEllipse(static_cast<int>(tx), static_cast<int>(ty - 1.5f * scale),
                        1.8f * scale, 3.4f * scale, Color{ 118, 78, 42, 255 });
        }
    }

    bool IsNodeDepleted(const ResourceNode& node) {
        return !node.active || node.remainingAmount <= 0;
    }
}
Environment::Environment(int width, int height)
    : m_width(width),
      m_height(height),
      m_waveStarted(false),
      m_time(0.0f) {
    m_waypoints = {
        { 80.0f, 220.0f },
        { 360.0f, 220.0f },
        { 360.0f, 520.0f },
        { 860.0f, 520.0f },
        { 860.0f, 300.0f },
        { 1120.0f, 300.0f }
    };
    resourceNodes.push_back({ { 210.0f, 340.0f }, ResourceType::WOOD,  500, true, 500, 1.15f });
    resourceNodes.push_back({ { 560.0f, 290.0f }, ResourceType::STONE, 500, true, 500, 1.15f });
    resourceNodes.push_back({ { 640.0f, 410.0f }, ResourceType::WHEAT, 500, true, 500, 1.15f });
    m_pathStones = {
        { { 145.0f, 206.0f }, 4.0f, Color{ 152, 144, 130, 255 } },
        { { 275.0f, 234.0f }, 5.0f, Color{ 140, 132, 118, 255 } },
        { { 346.0f, 350.0f }, 4.5f, Color{ 152, 144, 130, 255 } },
        { { 480.0f, 505.0f }, 5.0f, Color{ 140, 132, 118, 255 } },
        { { 710.0f, 534.0f }, 4.0f, Color{ 152, 144, 130, 255 } },
        { { 980.0f, 286.0f }, 4.5f, Color{ 140, 132, 118, 255 } }
    };
    InitAmbientParticles();
    BakeStaticLayer();
}
Environment::~Environment() {
    if (m_staticLayerReady) {
        UnloadRenderTexture(m_staticLayer);
        m_staticLayerReady = false;
    }
}
void Environment::InitAmbientParticles() {
    m_ambientParticles.clear();
    m_ambientParticles.reserve(static_cast<size_t>(LAYOUT.ambientParticleCount));
    float fw = std::max(1.0f, static_cast<float>(m_width));
    float fh = std::max(1.0f, static_cast<float>(m_height));
    for (int i = 0; i < LAYOUT.ambientParticleCount; ++i) {
        auto fi = static_cast<float>(i);
        m_ambientParticles.push_back({
            { fmodf(fi * 113.0f, fw), fmodf(fi * 67.0f + fh * 0.2f, fh) },
            { 9.0f + fi * 1.4f, sinf(fi * 1.7f) * 4.5f },
            1.8f + fmodf(fi * 0.7f, 1.4f),
            Fade(Color{ 252, 244, 196, 255 }, 0.38f)
        });
    }
}
void Environment::BakeStaticLayer() {
    if (m_width <= 0 || m_height <= 0) {
        return;
    }
    if (m_staticLayerReady) {
        UnloadRenderTexture(m_staticLayer);
        m_staticLayerReady = false;
    }
    if (IsWindowReady()) {
        m_staticLayer = LoadRenderTexture(m_width, m_height);
        m_staticLayerReady = (m_staticLayer.id != 0);
        if (m_staticLayerReady) {
            BeginTextureMode(m_staticLayer);
            DrawStaticSceneToTarget();
            EndTextureMode();
        }
    }
}
void Environment::DrawDetailedPath(const std::vector<Vector2>& waypoints,
const std::vector<PathStone>& stones) const {
    if (waypoints.size() < 2) {
        return;
    }
    for (size_t i = 0; i + 1 < waypoints.size(); ++i) {
        Vector2 a = waypoints[i];
        Vector2 b = waypoints[i + 1];
        DrawLineEx(a, b, 58.0f, PATH_OUTLINE);
        DrawLineEx(a, b, 50.0f, PATH_BORDER);
        DrawLineEx(a, b, 40.0f, PATH_DIRT);
        DrawLineEx(a, b, 24.0f, PATH_CENTER);
        Vector2 dir = Vector2Normalize(Vector2Subtract(b, a));
        Vector2 perp = { -dir.y, dir.x };
        float segLen = Vector2Distance(a, b);
        for (float d = 18.0f; d < segLen - 14.0f; d += 18.0f) {
            Vector2 p1 = Vector2Add(Vector2Add(a, Vector2Scale(dir, d)), Vector2Scale(perp, -5.5f));
            Vector2 p2 = Vector2Add(Vector2Add(a, Vector2Scale(dir, d + 8.0f)), Vector2Scale(perp, -5.5f));
            Vector2 p3 = Vector2Add(Vector2Add(a, Vector2Scale(dir, d)), Vector2Scale(perp, 5.5f));
            Vector2 p4 = Vector2Add(Vector2Add(a, Vector2Scale(dir, d + 8.0f)), Vector2Scale(perp, 5.5f));

            DrawLineEx(p1, p2, 2.2f, Color{ 168, 132, 86, 175 });
            DrawLineEx(p3, p4, 2.2f, Color{ 168, 132, 86, 175 });
        }
    }
    for (const auto& pt : waypoints) {
        DrawCircleV(pt, 29.0f, PATH_OUTLINE);
        DrawCircleV(pt, 25.0f, PATH_BORDER);
        DrawCircleV(pt, 20.0f, PATH_DIRT);
        DrawCircleV(pt, 12.0f, PATH_CENTER);
    }
    for (const auto& s : stones) {
        Vector2 stonePos = { static_cast<float>(s.x), static_cast<float>(s.y) };
        float stoneRadius = static_cast<float>(s.radius) + 0.8f;
        DrawCircleV({ stonePos.x + 1.5f, stonePos.y + 2.0f }, stoneRadius, Fade(BLACK, 0.28f));
        DrawCircleV(stonePos, stoneRadius, s.color);
        DrawCircleV({ stonePos.x - 1.2f, stonePos.y - 1.2f }, stoneRadius * 0.45f, Fade(WHITE, 0.35f));
        DrawCircleLines(static_cast<int>(stonePos.x), static_cast<int>(stonePos.y), stoneRadius, INK_COLOR);
    }
    Vector2 start = waypoints.front();
    DrawCircleV({ start.x + 2.0f, start.y + 3.0f }, 15.0f, Fade(BLACK, 0.30f));
    DrawCircleV(start, 14.0f, Color{ 186, 56, 56, 255 });
    DrawCircleLines(static_cast<int>(start.x), static_cast<int>(start.y), 14.0f, INK_COLOR);
    DrawCircleLines(static_cast<int>(start.x), static_cast<int>(start.y), 16.5f, GOLD);
}
float Environment::GetRiverHalfWidth(float y) const {
    return 26.0f + sinf(y * 0.011f + 0.8f) * 6.0f;
}
void Environment::EnsureBridgePathAlignment() {
    if (m_waypoints.size() < 2) {
        return;
    }
    float bridgeY = static_cast<float>(LAYOUT.bridgeCenterY);
    float cx = GetRiverCenterX(bridgeY);
    float hw = GetRiverHalfWidth(bridgeY);
    float bw = static_cast<float>(
        std::max(LAYOUT.bridgeHalfWidth * 2, static_cast<int>(hw * 2.0f) + 22));
    float bridgeLeft = cx - bw * 0.5f;
    float bridgeRight = cx + bw * 0.5f;
    // 1. Caler le tronçon horizontal qui traverse le pont sur bridgeY
    for (size_t i = 0; i + 1 < m_waypoints.size(); ++i) {
        Vector2& a = m_waypoints[i];
        Vector2& b = m_waypoints[i + 1];
        bool nearBridgeY = (std::fabs(a.y - bridgeY) <= 2.0f) && (std::fabs(b.y - bridgeY) <= 2.0f);
        if (!nearBridgeY) {
            continue;
        }
        a.y = bridgeY;
        b.y = bridgeY;
        float minX = std::min(a.x, b.x);
        float maxX = std::max(a.x, b.x);
        // Vérifie que le segment couvre bien toute la largeur du pont
        bool coversBridge = (minX <= bridgeLeft + 4.0f) && (maxX >= bridgeRight - 4.0f);
        if (!coversBridge) {
            if (a.x < b.x) {
                a.x = std::min(a.x, bridgeLeft - 12.0f);
                b.x = std::max(b.x, bridgeRight + 12.0f);
            } else {
                b.x = std::min(b.x, bridgeLeft - 12.0f);
                a.x = std::max(a.x, bridgeRight + 12.0f);
            }
        }
    }
    // 2. Éviter qu'un waypoint reste coincé juste au milieu de l'eau sur le pont
    for (Vector2& wp : m_waypoints) {
        if (std::fabs(wp.y - bridgeY) <= 2.0f &&
            wp.x > (cx - hw * 0.5f) &&
            wp.x < (cx + hw * 0.5f)) {
            wp.x = (wp.x < cx) ? (bridgeLeft - 12.0f) : (bridgeRight + 12.0f);
            }
    }
}

void Environment::DrawStaticSceneToTarget() const {
    ClearBackground(GRASS_BASE);
    DrawCircle(180, 40, 220.0f, Color{ 126, 178, 108, 255 });
    DrawCircle(560, 20, 260.0f, Color{ 116, 170, 96, 255 });
    DrawCircle(980, 35, 240.0f, Color{ 122, 174, 102, 255 });
    DrawCircle(230, 210, 225.0f, Color{ 106, 168, 82, 255 });
    DrawCircle(230, 210, 135.0f, Color{ 118, 180, 90, 220 });
    DrawCircle(590, 420, 260.0f, Color{ 98, 158, 74, 255 });
    DrawCircle(980, 230, 230.0f, Color{ 78, 134, 60, 255 });
    DrawCircle(420, 620, 200.0f, Color{ 82, 140, 64, 255 });
    DrawCircle(1160, 170, 175.0f, Color{ 92, 152, 70, 255 });
    constexpr Vector2 PATCHES[] = {
        { 140.0f, 120.0f }, { 290.0f, 390.0f }, { 470.0f, 150.0f },
        { 520.0f, 610.0f }, { 730.0f, 170.0f }, { 930.0f, 470.0f },
        { 185.0f, 515.0f }, { 690.0f, 215.0f }, { 1035.0f, 145.0f },
        { 250.0f, 135.0f }, { 785.0f, 585.0f }
    };
    for (const auto& p : PATCHES) {
        DrawFlowerPatch(p, 1.0f);
    }
    for (int y = 0; y < m_height; y += 4) {
        float fy = static_cast<float>(y);
        float cx = GetRiverCenterX(fy);
        float hw = GetRiverHalfWidth(fy);
        // 1. Bord externe : terre humide / mousse pour adoucir la transition avec l'herbe
        float outerW = (hw + 12.0f) * 2.0f;
        DrawRectangle(static_cast<int>(cx - (hw + 12.0f)), y,
                      static_cast<int>(outerW), 5, Color{ 68, 112, 58, 255 });
        // 2. Berge principale : sable / terre claire
        float bankW = (hw + 7.0f) * 2.0f;
        DrawRectangle(static_cast<int>(cx - (hw + 7.0f)), y,
                      static_cast<int>(bankW), 5, RIVER_BANK);

        // 3. Ombre portée juste sous la rive
        float shadowW = (hw + 1.0f) * 2.0f;
        DrawRectangle(static_cast<int>(cx - (hw + 1.0f)), y,
                      static_cast<int>(shadowW), 5, RIVER_BANK_EDGE);
    }

    constexpr float BANK_STONE_Y[] = { 70.0f, 145.0f, 215.0f, 390.0f, 470.0f, 560.0f, 645.0f };
    for (size_t i = 0; i < std::size(BANK_STONE_Y); ++i) {
        float sy = BANK_STONE_Y[i];
        float wx = GetRiverCenterX(sy);
        float hw = GetRiverHalfWidth(sy);
        float side = (i % 2 == 0) ? -(hw + 3.5f) : (hw + 3.5f);
        Vector2 sp = { wx + side, sy };

        DrawEllipse(static_cast<int>(sp.x + 1.0f), static_cast<int>(sp.y + 2.0f), 5.2f, 3.3f, Fade(BLACK, 0.24f));
        DrawEllipse(static_cast<int>(sp.x), static_cast<int>(sp.y), 5.0f, 3.2f, Color{ 156, 152, 144, 255 });
        DrawEllipseLines(static_cast<int>(sp.x), static_cast<int>(sp.y), 5.0f, 3.2f, INK_COLOR);
    }

    DrawDetailedPath(m_waypoints, m_pathStones);
    DrawCastleApproachPath();
    DrawCastleComplex(LAYOUT.castleBounds);

    DrawVillageHouse({ 920.0f, 490.0f }, 1.0f);
    DrawVillageHouse({ 975.0f, 525.0f }, 0.9f);
    DrawVillageHouse({ 305.0f, 165.0f }, 0.95f);

    constexpr SceneryRock BIG_ROCK_CLUSTERS[] = {
        { { 110.0f, 95.0f }, 1.05f }, { { 355.0f, 75.0f }, 1.15f }, { { 610.0f, 80.0f }, 1.10f },
        { { 875.0f, 95.0f }, 1.20f }, { { 1185.0f, 95.0f }, 1.05f },
        { { 445.0f, 415.0f }, 1.05f }, { { 755.0f, 225.0f }, 1.00f }, { { 795.0f, 435.0f }, 1.12f },
        { { 180.0f, 610.0f }, 1.15f }, { { 365.0f, 625.0f }, 1.05f }, { { 585.0f, 620.0f }, 1.20f },
        { { 845.0f, 615.0f }, 1.10f }, { { 1030.0f, 345.0f }, 1.05f }, { { 1235.0f, 605.0f }, 1.15f }
    };
    for (const auto& bigRock : BIG_ROCK_CLUSTERS) {
        DrawBigRockCluster(bigRock.pos, bigRock.scale);
    }
    constexpr SceneryRock SCENERY_ROCKS[] = {
        { { 140.0f, 120.0f }, 1.05f }, { { 175.0f, 138.0f }, 0.78f }, { { 320.0f, 95.0f }, 0.92f },
        { { 535.0f, 115.0f }, 0.85f }, { { 715.0f, 105.0f }, 1.00f }, { { 940.0f, 150.0f }, 1.20f },
        { { 980.0f, 175.0f }, 0.82f }, { { 1120.0f, 115.0f }, 0.95f },
        { { 70.0f, 275.0f }, 0.85f }, { { 265.0f, 285.0f }, 0.75f }, { { 415.0f, 285.0f }, 0.88f },
        { { 525.0f, 455.0f }, 0.82f }, { { 750.0f, 445.0f }, 0.90f },
        { { 215.0f, 560.0f }, 0.92f }, { { 295.0f, 595.0f }, 1.08f }, { { 445.0f, 585.0f }, 0.86f },
        { { 630.0f, 590.0f }, 1.02f }, { { 815.0f, 575.0f }, 0.94f }, { { 910.0f, 365.0f }, 0.80f },
        { { 1035.0f, 435.0f }, 0.90f }, { { 1235.0f, 355.0f }, 0.96f }
    };
    for (const auto& rock : SCENERY_ROCKS) {
        DrawRockCluster(rock.pos, rock.scale);
    }
}
void Environment::Resize(int width, int height) {
    if (width <= 0 || height <= 0) {
        return;
    }
    m_width = width;
    m_height = height;
    InitAmbientParticles();
    BakeStaticLayer();
}
void Environment::RebuildStaticLayer() {
    BakeStaticLayer();
}
void Environment::Update(float dt) {
    m_time += dt;
    float fw = std::max(1.0f, static_cast<float>(m_width));
    float fh = std::max(1.0f, static_cast<float>(m_height));
    for (auto& p : m_ambientParticles) {
        p.pos.x += p.vel.x * dt;
        p.pos.y += p.vel.y * dt;
        if (p.pos.x > fw) p.pos.x -= fw;
        if (p.pos.x < 0.0f) p.pos.x += fw;
        if (p.pos.y > fh) p.pos.y -= fh;
        if (p.pos.y < 0.0f) p.pos.y += fh;
    }
    m_hoveredNodeIndex = GetNodeAtPoint(GetMousePosition());
}
void Environment::Draw() const {
    float t = (m_time > 0.0f) ? m_time : static_cast<float>(GetTime());
    DrawBackgroundAndRiver(t);
    DrawPathAndBridge();
    DrawBasesAndScenery(t);
    DrawAtmosphere();
}
void Environment::DrawStartButton() const {
    if (!m_waveStarted) {
        const Rectangle& btn = LAYOUT.startButton;
        bool hovered = CheckCollisionPointRec(GetMousePosition(), btn);
        Color fill = hovered ? Color{ 62, 162, 94, 255 } : Color{ 46, 136, 78, 255 };
        float yOffset = hovered ? -1.0f : 0.0f;
        DrawRectangleRounded({ btn.x + 2.0f, btn.y + 3.0f, btn.width, btn.height }, 0.25f, 6, Fade(BLACK, 0.35f));
        DrawRectangleRounded({ btn.x, btn.y + yOffset, btn.width, btn.height }, 0.25f, 6, fill);
        DrawRectangleRoundedLinesEx({ btn.x, btn.y + yOffset, btn.width, btn.height }, 0.25f, 6, 2.0f,
                                   hovered ? GOLD : Color{ 235, 225, 190, 255 });
        DrawText("LANCER LES VAGUES", static_cast<int>(btn.x) + 16, static_cast<int>(btn.y + yOffset) + 10, 14, WHITE);
    }
}
float Environment::GetRiverCenterX(float y) const {
    float baseRiverX = static_cast<float>(m_width) * LAYOUT.riverRatioX;
    return baseRiverX + sinf(y * 0.0085f) * 26.0f + cosf(y * 0.004f) * 12.0f;
}
void Environment::DrawBackgroundAndRiver(float time) const {
    if (m_staticLayerReady) {
        Rectangle src = { 0.0f, 0.0f, static_cast<float>(m_staticLayer.texture.width),
                          -static_cast<float>(m_staticLayer.texture.height) };
        Rectangle dst = { 0.0f, 0.0f, static_cast<float>(m_width), static_cast<float>(m_height) };
        DrawTexturePro(m_staticLayer.texture, src, dst, { 0.0f, 0.0f }, 0.0f, WHITE);
    } else {
        DrawStaticSceneToTarget();
    }
    float fh = static_cast<float>(std::max(1, m_height));

    // 1. Couches d'eau calées sur la même courbe que les berges
    for (int y = 0; y < m_height; y += 3) {
        float fy = static_cast<float>(y);
        float cx = GetRiverCenterX(fy);
        float hw = GetRiverHalfWidth(fy);
        float wFull = hw * 2.0f;
        DrawRectangle(static_cast<int>(cx - hw), y, static_cast<int>(wFull), 4,
                      Color{ 42, 112, 174, 255 });
        DrawRectangle(static_cast<int>(cx - hw * 0.62f), y, static_cast<int>(wFull * 0.62f), 4,
                      Color{ 76, 156, 216, 255 });
        float streamShift = sinf(fy * 0.012f + time * 1.1f) * (hw * 0.16f);
        DrawRectangle(static_cast<int>(cx + streamShift - hw * 0.16f), y,
                      static_cast<int>(wFull * 0.16f), 4,
                      Fade(Color{ 138, 208, 248, 255 }, 0.50f));
    }
    // 2. Reflets de longueurs variées qui glissent dans le courant
    for (int i = 0; i < 30; ++i) {
        auto fi = static_cast<float>(i);
        float ry = fmodf(time * 24.0f + fi * (fh / 30.0f), fh);
        float cx = GetRiverCenterX(ry);
        float hw = GetRiverHalfWidth(ry);
        float offsetRatio = sinf(fi * 2.35f) * 0.52f;
        float rippleX = sinf(time * 2.1f + fi * 1.4f) * 2.5f;
        float rx = std::clamp(cx + hw * offsetRatio + rippleX, cx - hw * 0.72f, cx + hw * 0.72f);
        float len = 5.0f + fmodf(fi * 3.7f, 11.0f);
        DrawLineEx({ rx - len * 0.5f, ry }, { rx + len * 0.5f, ry }, 1.6f,
                   Fade(Color{ 222, 246, 255, 255 }, 0.44f));
    }
    // 3. Écume claire qui s'écoule en aval du pont
    float bridgeBottom = static_cast<float>(LAYOUT.bridgeCenterY) + static_cast<float>(LAYOUT.bridgeHeight) * 0.5f;
    float foamSpan = 72.0f;
    for (int i = 0; i < 12; ++i) {
        auto fi = static_cast<float>(i);
        float progress = fmodf(time * 0.55f + fi / 12.0f, 1.0f);
        float fy = bridgeBottom + 3.0f + progress * foamSpan;
        if (fy >= fh) {
            continue;
        }
        float cx = GetRiverCenterX(fy);
        float hw = GetRiverHalfWidth(fy);
        float spread = sinf(fi * 3.1f + time * 2.0f) * (hw * 0.55f);
        float fx = cx + spread;
        float fade = (1.0f - progress) * 0.65f;
        float r = 2.4f - progress * 1.1f;
        DrawCircleV({ fx, fy }, std::max(1.0f, r), Fade(Color{ 238, 249, 255, 255 }, fade));
        DrawLineEx({ fx - 4.0f, fy + 1.5f }, { fx + 4.0f, fy + 1.5f }, 1.3f,
                   Fade(WHITE, fade * 0.8f));
    }
}
void Environment::DrawPathAndBridge() const {
    if (!m_staticLayerReady) {
        DrawDetailedPath(m_waypoints, m_pathStones);
    }
    float bridgeY = static_cast<float>(LAYOUT.bridgeCenterY);
    // Position fixe calculée à partir de la courbe réelle de la rivière (sans m_time)
    float bridgeCenterX = GetRiverCenterX(bridgeY);
    float riverHalfW = GetRiverHalfWidth(bridgeY);
    // Assez large pour couvrir toute la rivière et s'ancrer proprement dans les berges
    int bw = std::max(LAYOUT.bridgeHalfWidth * 2, static_cast<int>(riverHalfW * 2.0f) + 22);
    int bh = LAYOUT.bridgeHeight;
    int bx = static_cast<int>(bridgeCenterX) - bw / 2;
    int by = LAYOUT.bridgeCenterY - bh / 2;
    // 1. Ombre portée sur l'eau et les berges
    DrawRectangle(bx + 3, by + 6, bw, bh, Fade(BLACK, 0.36f));
    // 2. Culées / appuis en pierre aux deux extrémités du pont
    DrawRectangle(bx - 3, by + 2, 8, bh - 4, Color{ 118, 122, 132, 255 });
    DrawRectangleLines(bx - 3, by + 2, 8, bh - 4, INK_COLOR);
    DrawRectangle(bx + bw - 5, by + 2, 8, bh - 4, Color{ 118, 122, 132, 255 });
    DrawRectangleLines(bx + bw - 5, by + 2, 8, bh - 4, INK_COLOR);
    // 3. Tablier en bois avec alternance subtile de teintes entre les planches
    DrawRectangle(bx, by, bw, bh, Color{ 132, 84, 42, 255 });
    int plankStep = 8;
    for (int px = bx + 2, idx = 0; px < bx + bw - 3; px += plankStep, ++idx) {
        Color plankTint = (idx % 2 == 0) ? Color{ 146, 94, 48, 255 } : Color{ 124, 78, 38, 255 };
        DrawRectangle(px, by + 4, plankStep - 2, bh - 8, plankTint);
        DrawLine(px + plankStep - 1, by + 3, px + plankStep - 1, by + bh - 3, Color{ 74, 44, 20, 255 });
    }
    DrawRectangleLines(bx, by, bw, bh, INK_COLOR);
    // 4. Lisses horizontales (haut et bas) + poteaux et clous
    DrawRectangle(bx, by, bw, 5, Color{ 162, 108, 56, 255 });
    DrawRectangleLines(bx, by, bw, 5, INK_COLOR);
    DrawRectangle(bx, by + bh - 5, bw, 5, Color{ 162, 108, 56, 255 });
    DrawRectangleLines(bx, by + bh - 5, bw, 5, INK_COLOR);
    for (int px = bx + 6; px <= bx + bw - 6; px += 18) {
        // Poteaux de rambarde
        DrawOutlinedCircle(px, by + 2, 3.6f, Color{ 184, 128, 72, 255 });
        DrawOutlinedCircle(px, by + bh - 2, 3.6f, Color{ 184, 128, 72, 255 });
        // Petits clous sur la planche centrale
        DrawCircle(px, by + bh / 2, 1.4f, Color{ 68, 42, 20, 220 });
    }
}
void Environment::DrawBasesAndScenery(float time) const {
    constexpr ReedClump REEDS[] = {
        { { 0.0f, 105.0f }, 1.0f, 0.3f },
        { { 0.0f, 175.0f }, 0.9f, 1.1f },
        { { 0.0f, 235.0f }, 1.05f, 1.8f },
        { { 0.0f, 365.0f }, 0.95f, 0.7f },
        { { 0.0f, 430.0f }, 1.10f, 1.5f },
        { { 0.0f, 515.0f }, 0.95f, 2.2f },
        { { 0.0f, 605.0f }, 1.0f, 0.4f }
    };
    for (size_t i = 0; i < std::size(REEDS); ++i) {
        float ry = REEDS[i].pos.y;
        float wx = GetRiverCenterX(ry);
        float hw = GetRiverHalfWidth(ry);
        float side = (i % 2 == 0) ? -(hw * 0.85f) : (hw * 0.85f);
        DrawRiverReeds({ wx + side, ry }, REEDS[i].scale, time + REEDS[i].phase);
    }

    constexpr WheatPlot CASTLE_WHEAT_FIELDS[] = {
        { { 1095.0f, 405.0f }, 0.85f, 0.2f },
        { { 1165.0f, 405.0f }, 0.85f, 0.9f },
        { { 1015.0f, 475.0f }, 0.82f, 1.4f },
        { { 1015.0f, 545.0f }, 0.82f, 2.1f },
        { { 1090.0f, 620.0f }, 0.88f, 0.5f },
        { { 1165.0f, 620.0f }, 0.88f, 1.2f },
        { { 1255.0f, 455.0f }, 0.80f, 1.8f },
        { { 1255.0f, 525.0f }, 0.80f, 2.5f }
    };
    for (const auto& wf : CASTLE_WHEAT_FIELDS) {
        DrawWheatField(wf.pos, wf.scale, time + wf.phase);
    }

    constexpr WheatStack WHEAT_STACKS[] = {
        { { 1055.0f, 428.0f }, 1.0f },
        { { 1205.0f, 428.0f }, 0.95f },
        { { 1045.0f, 595.0f }, 1.05f },
        { { 1215.0f, 595.0f }, 1.0f },
        { { 1250.0f, 570.0f }, 0.90f }
    };
    for (const auto& ws : WHEAT_STACKS) {
        DrawWheatStack(ws.pos, ws.scale);
    }
    DrawWindmill(LAYOUT.windmillPos, 1.0f, time);
    float flagWave = sinf(time * 5.2f) * 3.5f;
    DrawLineEx({ 1148.0f, 474.0f }, { 1148.0f, 448.0f }, 2.5f, GOLD);
    DrawTriangle(
        { 1148.0f, 448.0f },
        { 1148.0f, 462.0f },
        { 1170.0f + flagWave, 455.0f },
        RED
    );
    constexpr Vector2 BUSHES[] = {
        { 165.0f, 275.0f }, { 430.0f, 445.0f }, { 770.0f, 385.0f }, { 965.0f, 415.0f },
        { 85.0f, 360.0f }, { 680.0f, 120.0f }, { 1030.0f, 195.0f }, { 1180.0f, 390.0f }
    };
    for (const auto& b : BUSHES) {
        DrawBushCluster(b, 1.0f, time);
    }
    constexpr SceneryTree FOREST_TREES[] = {
        { { 75.0f, 310.0f }, 0.95f }, { { 110.0f, 335.0f }, 1.05f }, { { 65.0f, 395.0f }, 0.90f },
        { { 120.0f, 440.0f }, 1.00f }, { { 155.0f, 455.0f }, 0.92f }, { { 135.0f, 480.0f }, 1.05f },
        { { 90.0f, 540.0f }, 0.95f }, { { 145.0f, 565.0f }, 0.88f }, { { 230.0f, 585.0f }, 1.00f },
        { { 190.0f, 85.0f }, 0.95f }, { { 235.0f, 100.0f }, 1.05f }, { { 395.0f, 95.0f }, 0.90f },
        { { 440.0f, 115.0f }, 1.00f }, { { 460.0f, 145.0f }, 0.95f }, { { 495.0f, 160.0f }, 0.88f },
        { { 640.0f, 95.0f }, 1.02f }, { { 745.0f, 165.0f }, 1.05f }, { { 780.0f, 185.0f }, 0.92f },
        { { 425.0f, 345.0f }, 0.90f }, { { 465.0f, 375.0f }, 1.00f }, { { 735.0f, 345.0f }, 0.95f },
        { { 1020.0f, 235.0f }, 1.02f }, { { 1050.0f, 260.0f }, 0.92f }, { { 1165.0f, 215.0f }, 1.05f },
        { { 1210.0f, 240.0f }, 0.95f }, { { 1015.0f, 385.0f }, 0.90f }, { { 1190.0f, 415.0f }, 1.00f }
    };
    for (const auto& ft : FOREST_TREES) {
        DrawElaborateTree(ft.pos, ft.scale, time);
    }
    DrawMiniRabbit(LAYOUT.rabbitPos, 1.0f, time);
    for (size_t i = 0; i < resourceNodes.size(); ++i) {
        const auto& node = resourceNodes[i];
        int idx = static_cast<int>(i);
        if (node.type == ResourceType::WOOD) {
            DrawWoodNode(node, time);
        } else if (node.type == ResourceType::STONE) {
            DrawStoneNode(node);
        } else if (node.type == ResourceType::WHEAT) {
            DrawWheatNode(node, time);
        }
        if (!IsNodeDepleted(node) && (idx == m_hoveredNodeIndex || idx == m_selectedNodeIndex)) {
            DrawNodeHoverFeedback(node, idx);
        }
    }
}
void Environment::DrawWoodNode(const ResourceNode& node, float time) const {
    float s = node.scale;
    if (IsNodeDepleted(node)) {
        DrawEllipse(static_cast<int>(node.position.x + 2.0f), static_cast<int>(node.position.y + 6.0f),
                    14.0f * s, 7.0f * s, Fade(BLACK, 0.22f));
        DrawOutlinedCircle(static_cast<int>(node.position.x), static_cast<int>(node.position.y),
                         10.0f * s, Color{ 112, 74, 42, 255 });
        DrawCircle(static_cast<int>(node.position.x - 2.0f * s), static_cast<int>(node.position.y - 2.0f * s),
                   6.0f * s, Color{ 148, 108, 68, 255 });
        return;
    }
    DrawElaborateTree(node.position, s * 1.05f, time);
    DrawElaborateTree({ node.position.x - 18.0f * s, node.position.y + 7.0f * s }, s * 0.85f, time + 0.7f);
    DrawElaborateTree({ node.position.x + 18.0f * s, node.position.y + 6.0f * s }, s * 0.88f, time + 1.4f);
}
void Environment::DrawStoneNode(const ResourceNode& node) const {
    float s = node.scale;
    if (IsNodeDepleted(node)) {
        DrawPoly(node.position, 6, 14.0f * s, 10.0f, Color{ 118, 124, 132, 220 });
        DrawPolyLines(node.position, 6, 14.0f * s, 10.0f, Fade(INK_COLOR, 0.65f));
        return;
    }
    DrawBigRockCluster(node.position, s * 1.05f);
    DrawRockCluster({ node.position.x - 20.0f * s, node.position.y + 9.0f * s }, s * 0.82f);
}
void Environment::DrawWheatNode(const ResourceNode& node, float time) const {
    float s = node.scale;
    if (IsNodeDepleted(node)) {
        int w = static_cast<int>(54.0f * s);
        int h = static_cast<int>(34.0f * s);
        int x = static_cast<int>(node.position.x) - w / 2;
        int y = static_cast<int>(node.position.y) - h / 2;
        DrawRectangle(x, y, w, h, Color{ 158, 132, 74, 220 });
        DrawRectangleLines(x, y, w, h, Fade(INK_COLOR, 0.65f));
        return;
    }
    DrawWheatField(node.position, s * 1.05f, time);
    DrawWheatField({ node.position.x + 12.0f * s, node.position.y + 16.0f * s }, s * 0.75f, time + 0.5f);
}
void Environment::DrawNodeHoverFeedback(const ResourceNode& node, int index) const {
    float radius = GetNodeClickRadius(node);
    bool isSelected = (index == m_selectedNodeIndex);
    Color ringColor = isSelected ? GOLD : Color{ 255, 246, 175, 240 };
    DrawCircleLines(static_cast<int>(node.position.x), static_cast<int>(node.position.y),
                    radius, ringColor);
    DrawCircleLines(static_cast<int>(node.position.x), static_cast<int>(node.position.y),
                    radius - 2.5f, Fade(ringColor, 0.55f));
    if (node.maxAmount > 0) {
        float ratio = std::clamp(static_cast<float>(node.remainingAmount) / static_cast<float>(node.maxAmount),0.0f, 1.0f);
        int barW = 44;
        int barH = 5;
        int bx = static_cast<int>(node.position.x) - barW / 2;
        int by = static_cast<int>(node.position.y - radius - 12.0f);
        DrawRectangle(bx, by, barW, barH, Fade(BLACK, 0.55f));
        DrawRectangle(bx + 1, by + 1, static_cast<int>(static_cast<float>(barW - 2) * ratio),
                      barH - 2, isSelected ? GOLD : Color{ 96, 214, 118, 255 });
    }
}
float Environment::GetNodeClickRadius(const ResourceNode& node) const {
    return 32.0f * node.scale;
}
bool Environment::IsPointOnNode(Vector2 point, size_t index) const {
    if (index >= resourceNodes.size()) {
        return false;
    }
    const auto& node = resourceNodes[index];
    if (IsNodeDepleted(node)) {
        return false;
    }
    float r = GetNodeClickRadius(node);
    return Vector2DistanceSqr(point, node.position) <= (r * r);
}
int Environment::GetNodeAtPoint(Vector2 point) const {
    for (size_t i = 0; i < resourceNodes.size(); ++i) {
        if (IsPointOnNode(point, i)) {
            return static_cast<int>(i);
        }
    }
    return -1;
}
void Environment::DrawElaborateTree(Vector2 pos, float scale, float time) const {
    float sway = sinf(time * 2.0f + pos.x * 0.05f) * 2.0f;
    DrawEllipse(static_cast<int>(pos.x + 2.0f), static_cast<int>(pos.y + 8.0f),
                18.0f * scale, 9.5f * scale, Fade(BLACK, 0.28f));
    DrawRectangle(static_cast<int>(pos.x - 4.0f * scale), static_cast<int>(pos.y - 4.0f * scale),
                  static_cast<int>(8.0f * scale), static_cast<int>(14.0f * scale), Color{ 98, 60, 30, 255 });
    DrawRectangleLines(static_cast<int>(pos.x - 4.0f * scale), static_cast<int>(pos.y - 4.0f * scale),
                       static_cast<int>(8.0f * scale), static_cast<int>(14.0f * scale), INK_COLOR);
    DrawOutlinedCircle(static_cast<int>(pos.x + sway), static_cast<int>(pos.y - 13.0f * scale),
                     18.0f * scale, Color{ 34, 96, 40, 255 });
    DrawCircle(static_cast<int>(pos.x - 3.5f * scale + sway), static_cast<int>(pos.y - 16.0f * scale),
               13.5f * scale, Color{ 56, 134, 56, 255 });
    DrawCircle(static_cast<int>(pos.x + 4.0f * scale + sway), static_cast<int>(pos.y - 15.0f * scale),
               10.5f * scale, Color{ 48, 120, 50, 255 });
    DrawCircle(static_cast<int>(pos.x - 6.0f * scale + sway), static_cast<int>(pos.y - 19.5f * scale),
               7.5f * scale, Color{ 92, 174, 86, 255 });
}
void Environment::DrawRockCluster(Vector2 pos, float scale) const {
    DrawEllipse(static_cast<int>(pos.x + 2.0f), static_cast<int>(pos.y + 7.0f),
                19.0f * scale, 9.5f * scale, Fade(BLACK, 0.26f));
    DrawPoly(pos, 6, 16.5f * scale, 12.0f, Color{ 126, 132, 140, 255 });
    DrawPoly({ pos.x + 4.0f * scale, pos.y + 3.0f * scale }, 5, 10.0f * scale, 22.0f, Color{ 102, 108, 116, 255 });
    DrawPoly({ pos.x - 3.5f * scale, pos.y - 3.5f * scale }, 5, 9.5f * scale, 12.0f, Color{ 162, 168, 176, 255 });
    DrawPolyLines(pos, 6, 16.5f * scale, 12.0f, INK_COLOR);
}
void Environment::DrawBigRockCluster(Vector2 pos, float scale) const {
    DrawEllipse(static_cast<int>(pos.x + 4.0f), static_cast<int>(pos.y + 10.0f),
                29.0f * scale, 13.5f * scale, Fade(BLACK, 0.30f));
    DrawPoly(pos, 7, 25.5f * scale, 15.0f, Color{ 126, 132, 140, 255 });
    DrawPoly({ pos.x + 13.5f * scale, pos.y + 5.0f * scale }, 6, 16.5f * scale, 25.0f, Color{ 102, 108, 116, 255 });
    DrawPoly({ pos.x - 12.0f * scale, pos.y + 4.0f * scale }, 6, 13.0f * scale, 10.0f, Color{ 112, 118, 126, 255 });
    DrawPoly({ pos.x - 4.5f * scale, pos.y - 5.5f * scale }, 5, 13.5f * scale, 15.0f, Color{ 164, 170, 178, 255 });
    DrawPolyLines(pos, 7, 25.5f * scale, 15.0f, INK_COLOR);
    DrawPolyLines({ pos.x + 13.5f * scale, pos.y + 5.0f * scale }, 6, 16.5f * scale, 25.0f, INK_COLOR);
}
void Environment::DrawMiniRabbit(Vector2 p, float scale, float time) const {
    float hop = fabsf(sinf(time * 4.0f + p.x)) * 3.2f * scale;
    DrawEllipse(static_cast<int>(p.x + 1.5f), static_cast<int>(p.y + 4.0f), 7.5f * scale, 3.5f * scale, Fade(BLACK, 0.24f));
    DrawOutlinedCircle(static_cast<int>(p.x), static_cast<int>(p.y - hop), 5.5f * scale, RAYWHITE);
    DrawEllipse(static_cast<int>(p.x - 3.0f * scale), static_cast<int>(p.y - hop - 5.5f * scale),
                2.0f * scale, 4.8f * scale, RAYWHITE);
    DrawEllipse(static_cast<int>(p.x + 1.2f * scale), static_cast<int>(p.y - hop - 5.5f * scale),
                2.0f * scale, 4.8f * scale, RAYWHITE);
}
void Environment::DrawWheatField(Vector2 pos, float scale, float time) const {
    float wind = sinf(time * 2.5f + pos.y * 0.04f) * 2.2f * scale;
    int w = static_cast<int>(60.0f * scale);
    int h = static_cast<int>(38.0f * scale);
    int x = static_cast<int>(pos.x) - w / 2;
    int y = static_cast<int>(pos.y) - h / 2;
    DrawRectangle(x + 2, y + 3, w, h, Fade(BLACK, 0.26f));
    DrawRectangle(x, y, w, h, Color{ 198, 160, 58, 255 });
    DrawRectangleLines(x, y, w, h, INK_COLOR);
    for (int row = y + 6; row < y + h - 3; row += 7) {
        DrawLine(x + 4, row, x + w - 4, row, Color{ 144, 110, 32, 255 });
        for (int col = x + 6; col < x + w - 5; col += 7) {
            DrawCircle(static_cast<int>(static_cast<float>(col) + wind * 0.5f), row - 2, 2.3f * scale, Color{ 248, 218, 112, 255 });
        }
    }
}
void Environment::DrawAtmosphere() const {
    for (const auto& p : m_ambientParticles) {
        DrawCircleV(p.pos, p.size, p.color);
    }
}
bool Environment::AreWavesStarted() const {
    return m_waveStarted;
}