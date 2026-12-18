#pragma once

#include "raylib.h"
#include <string>
#include <vector>

enum class ChaosSiegeType {
    BELIER_DU_CHAOS = 0,
    CATAPULTE_INFERNALE,
    CANON_SANGLANT,
    MORTIER_APOCALYPSE
};

struct ChaosSiegeSpec {
    ChaosSiegeType type = ChaosSiegeType::BELIER_DU_CHAOS;
    const char* name = "";
    const char* tag = "B";
    const char* category = "";
    const char* description = "";
    int goldCost = 0;
    int woodCost = 0;
    int stoneCost = 0;
    int favorCost = 0;
    float maxHp = 100.0f;
    float moveSpeed = 40.0f;
    float attackDamage = 100.0f;
    float attackRange = 120.0f;
    float splashRadius = 40.0f;
    float armorPenetration = 0.35f; // [0.0f .. 1.0f]
    float attackCooldown = 2.5f;
    float visualRadius = 24.0f;
    Color accentColor = RED;
};
struct ChaosSiegeResources {
    int gold = 0;
    int wood = 0;
    int stone = 0;
    int favor = 0;
};
struct ChaosSiegeWorkshopCallbacks {
    void* userData = nullptr;
    bool (*canAfford)(void* userData, ChaosSiegeType type, const ChaosSiegeResources& res) = nullptr;
    bool (*recruit)(void* userData, ChaosSiegeType type, ChaosSiegeResources& res) = nullptr;
    void (*onClose)(void* userData) = nullptr;
};
class ChaosSiegeWorkshop {
public:
    void Open();
    void Close();
    bool IsOpen() const { return m_isOpen; }
    static ChaosSiegeSpec GetSpec(ChaosSiegeType type);
    static bool DefaultCanAfford(const ChaosSiegeSpec& spec, const ChaosSiegeResources& res);
    // Retourne true si l'UI a consommé l'entrée (clic ou Echap)
    bool Update(
        Rectangle screenBounds,
        ChaosSiegeResources& resources,
        const ChaosSiegeWorkshopCallbacks& callbacks = {}
    );
    void Draw(
        Rectangle screenBounds,
        const ChaosSiegeResources& resources,
        const ChaosSiegeWorkshopCallbacks& callbacks = {}
    ) const;
    const std::string& GetStatusMessage() const { return m_statusMessage; }

private:
    bool m_isOpen = false;
    int m_selectedIndex = -1;
    float m_statusTimer = 0.0f;
    std::string m_statusMessage;

    static Rectangle GetModalRect(Rectangle screenBounds);
    static Rectangle GetCloseButtonRect(Rectangle modal);
    static void GetCardRects(Rectangle modal, Rectangle outCards[4]);
    static void DrawMeterBar(Rectangle rect, float ratio, Color fillColor, const char* label, const char* valueText);
};