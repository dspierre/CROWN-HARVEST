#pragma once

#include "InterfaceDemonsChaos.h"
#include "raylib.h"
#include <functional>

class ChaosInvocationController {
public:
    using SpawnCallback = std::function<void(const DemonCarteData& demon, Vector2 spawnPos)>;

    explicit ChaosInvocationController(int& refFaveurs);

    void SetScreenSize(int largeur, int hauteur);
    void SetSpawnPosition(Vector2 pos);
    void SetOnSpawnCallback(SpawnCallback callback);

    void MettreAJour(bool actifFactionChaos);
    void Dessiner(bool actifFactionChaos) const;

    InterfaceDemonsChaos& Interface() { return interface_; }
    const InterfaceDemonsChaos& Interface() const { return interface_; }

    void GetDemonTargetPos();
    void Reset();
    void GetBarracksSystem();

private:
    InterfaceDemonsChaos interface_;
    SpawnCallback onSpawn_;

    Vector2 positionSpawn_{ 400.0f, 300.0f };
    Rectangle panneauRaylib_{ 16.0f, 108.0f, 640.0f, 560.0f };
    Rectangle zoneGrilleRaylib_{ 30.0f, 170.0f, 280.0f, 410.0f };
    Rectangle zoneDetailsRaylib_{ 324.0f, 170.0f, 318.0f, 360.0f };

    static RectUI VersRectUI(Rectangle r);
    static Rectangle VersRaylibRect(RectUI r);
    static Color VersRaylibColor(CouleurRGBA c);
};
