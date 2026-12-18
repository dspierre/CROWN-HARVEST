#include "TowerConfig.h"

const TowerConfig& TowerCatalog::GetConfig(TowerType type) {
    static const TowerConfig archerConfig{
        TowerType::ARCHER, "Tour d'archers", 20.0f, 175.0f, 18.0f, 1.4f, 60
    };
    static const TowerConfig cryoConfig{
        TowerType::CRYO, "Tour cryo", 22.0f, 155.0f, 12.0f, 1.0f, 80
    };
    static const TowerConfig minesConfig{
        TowerType::MINES, "Tour de mines", 22.0f, 130.0f, 35.0f, 0.6f, 90
    };
    static const TowerConfig arcaneConfig{
        TowerType::ARCANE, "Tour arcanique", 22.0f, 185.0f, 28.0f, 1.1f, 110
    };
    static const TowerConfig balistaConfig{
        TowerType::BALISTA, "Baliste", 22.0f, 210.0f, 40.0f, 0.8f, 100
    };
    static const TowerConfig mortarConfig{
        TowerType::MORTAR, "Mortier", 25.0f, 190.0f, 55.0f, 0.5f, 130
    };
    static const TowerConfig teslaConfig{
        TowerType::TESLA, "Tour Tesla", 22.0f, 150.0f, 24.0f, 1.5f, 120
    };
    static const TowerConfig plasmaConfig{
        TowerType::PLASMA, "Tour plasma", 24.0f, 170.0f, 48.0f, 0.9f, 150
    };

    switch (type) {
        case TowerType::ARCHER:  return archerConfig;
        case TowerType::CRYO:    return cryoConfig;
        case TowerType::MINES:   return minesConfig;
        case TowerType::ARCANE:  return arcaneConfig;
        case TowerType::BALISTA: return balistaConfig;
        case TowerType::MORTAR:  return mortarConfig;
        case TowerType::TESLA:   return teslaConfig;
        case TowerType::PLASMA:  return plasmaConfig;
        case TowerType::NONE:
        default:                 return archerConfig;
    }
}