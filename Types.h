#pragma once
#include <vector>
#include "raylib.h"

// --- TYPES D'ENNEMIS ---
enum class EnemyType {
    GOBELIN,
    SQUELETTE,
    ORC,
    HARPYE,
    BOSS,
    NECROMANCIEN,
    ASSASSIN,
    GOLEM,
    ARAIGNEE,
    SHAMAN,
    DRAGONNET,
    BOSS_GEANT, GOBLIN, WOLF_RIDER, TROLL, DARK_KNIGHT, SIEGE_RAM, WYVERN, NECROMANCER, BOSS_WARLORD
};

// --- TYPES DE TOURS ---
enum class TowerType {
    ARCHER,
    CRYO,
    MINES,
    ARCANE,
    BALISTA,
    MORTAR,
    TESLA,
    PLASMA,
    NONE, Archer, CANNON, MAGE, FROST, LIGHTNING, BOMBARD
};

// --- STRUCTURES DE VAGUES ---
struct WaveSpawn {
    EnemyType type;
    int count;
    float spawnInterval;
};

struct LevelData {
    int levelNumber;
    int startingGold;
    std::vector<WaveSpawn> waves;
};

// --- STRUCTURE ENNEMI COMPLÈTE ---
struct Enemy {
    EnemyType type;
    Vector2 position;
    float health;
    float maxHealth;
    float speed;
    float speedMultiplier;
    float radius;
    Color color;
    int currentWaypointIndex;
    bool active;
    float hp; // Rétrocompatibilité
    int waypointIndex;
};

// --- STRUCTURES POUR L'ENVIRONNEMENT ---
struct Flora {
    Vector2 position;
    float type;
    float scale;
    Color color;
};

// Compatibilité au cas où un autre fichier utilise FloraDetail
using FloraDetail = Flora;

struct Tree {
    Vector2 pos;
    float scale;
};

struct Mountain {
    Vector2 peak;
    float width;
    float height;
    Color color;
};

struct PathStone {
    Vector2 position;
    float radius;
    Color color;
    int pos;
    int x;
    int y;
};

struct Particle {
    Vector2 position;
    Vector2 velocity;
    float life;
    float maxLife;
    float size;
    Color color;
    float alpha;
    float speed;
};