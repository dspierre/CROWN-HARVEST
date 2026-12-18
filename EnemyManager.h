#pragma once
#include <iosfwd>
#include <vector>

#include "raylib.h"
#include "Types.h"
#include <vector>

#include "cmake-build-debug/_deps/raylib-src/src/raylib.h"

class EnemyManager {
public:
    EnemyManager();

    void Update(float dt, const std::vector<Vector2>& waypoints, int& lives, int& gold);
    void Draw() const;
    void StartNextWave(const std::vector<Vector2> &waypoints);
    int GetCurrentWave() const { return m_wave; }
    bool IsWaveActive() const { return m_waveActive; }
    std::vector<Enemy>& GetEnemies() { return m_enemies; }
    const std::vector<Enemy>& GetEnemies() const { return m_enemies; }

private:
    std::vector<Enemy> m_enemies;
    int m_wave;
    bool m_waveActive;
    float m_spawnTimer;
    int m_enemiesToSpawn;
    std::vector<Vector2> m_cachedWaypoints;

    void SpawnEnemy(const std::vector<Vector2>& waypoints);

    // --- 11 Dessins Existants ---
    static void DrawHarpye(Vector2 p, float r, float time);
    static void DrawGobelin(Vector2 p, float r, float time);
    static void DrawOrc(Vector2 p, float r, float time);
    static void DrawSquelette(Vector2 p, float r, float time);
    static void DrawBoss(Vector2 p, float r, float time);
    static void DrawNecromancien(Vector2 p, float r, float time);
    static void DrawAssassin(Vector2 p, float r, float time);
    static void DrawGolem(Vector2 p, float r, float time);
    static void DrawAraignee(Vector2 p, float r, float time);
    static void DrawShaman(Vector2 p, float r, float time);
    static void DrawDragonnet(Vector2 p, float r, float time);

    std::vector<Enemy> &GetEnemiesRef();

    void Update();

    // --- 5 Nouveaux Dessins d'Ennemis ---
    static void DrawSlime(Vector2 p, float r, float time);
    static void DrawChevalierNoir(Vector2 p, float r, float time);
    static void DrawVouivre(Vector2 p, float r, float time);
    static void DrawSeigneurRats(Vector2 p, float r, float time);
    static void DrawFantome(Vector2 p, float r, float time);

    // --- Encore 5 Nouveaux Dessins d'Ennemis ---
    static void DrawGolemLave(Vector2 p, float r, float time);
    static void DrawManticore(Vector2 p, float r, float time);
    static void DrawRevenant(Vector2 p, float r, float time);
    static void DrawHarpieNeiges(Vector2 p, float r, float time);
    static void DrawSeigneurDemon(Vector2 p, float r, float time);
};
