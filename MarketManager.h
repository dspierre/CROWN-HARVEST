#pragma once

#include <string>
#include "raylib.h"

enum class MarketMaterial {
    BOIS,
    PIERRE,
    NOURRITURE
};

enum class MarketPaymentMode {
    OR,
    MATERIAUX
};

class MarketManager {
public:
    explicit MarketManager(int screenWidth = 1280, int screenHeight = 720);

    void SetOpen(bool open);
    void Toggle();
    bool IsOpen() const { return open_; }

    void SetScreenSize(int screenWidth, int screenHeight);
    void SetMaterialTextures(const Texture2D& woodTex, const Texture2D& stoneTex, const Texture2D& foodTex);

    static int GetBaseGoldPrice(MarketMaterial material);
    int GetBuyGoldCost(MarketMaterial material, int quantity) const;
    int GetSellGoldValue(MarketMaterial material, int quantity) const;

    static int GetUnitMaterialRate(MarketMaterial source, MarketMaterial target);
    int GetMaterialCost(MarketMaterial source, MarketMaterial target, int quantity) const;

    bool BuyWithGold(MarketMaterial material, int quantity, int& gold, int& wood, int& stone, int& food);
    bool SellForGold(MarketMaterial material, int quantity, int& gold, int& wood, int& stone, int& food);
    bool TradeMaterials(
        MarketMaterial source,
        MarketMaterial target,
        int quantity,
        int& wood,
        int& stone,
        int& food
    );

    bool HandleInput(Vector2 mouse, bool leftClickPressed, float dt, int& gold, int& wood, int& stone, int& food);
    void Draw(Vector2 mouse, int gold, int wood, int stone, int food) const;

private:
    struct MarketRects {
        Rectangle panel;
        Rectangle closeBtn;
        Rectangle targetWood;
        Rectangle targetStone;
        Rectangle targetFood;
        Rectangle qty1;
        Rectangle qty10;
        Rectangle qty50;
        Rectangle modeGold;
        Rectangle modeMaterials;
        Rectangle swapBtn;
        Rectangle sourceWood;
        Rectangle sourceStone;
        Rectangle sourceFood;
        Rectangle buyBtn;
        Rectangle sellBtn;
    };

    static constexpr float kSellGoldRatio = 0.6f;

    int screenWidth_;
    int screenHeight_;
    bool open_ = false;

    Texture2D woodTex_{ 0 };
    Texture2D stoneTex_{ 0 };
    Texture2D foodTex_{ 0 };

    MarketMaterial targetMaterial_ = MarketMaterial::BOIS;
    MarketMaterial sourceMaterial_ = MarketMaterial::PIERRE;
    MarketPaymentMode paymentMode_ = MarketPaymentMode::OR;
    int quantity_ = 10;

    std::string statusMessage_;
    bool statusIsError_ = false;
    float statusTimer_ = 0.0f;

    MarketRects ComputeRects() const;
    static MarketMaterial PickDifferentMaterial(MarketMaterial current, MarketMaterial forbidden);
    static int GetStockValue(MarketMaterial material, int wood, int stone, int food);
    static int* GetStockPtr(MarketMaterial material, int& wood, int& stone, int& food);
    static const char* GetMaterialName(MarketMaterial material);
    static Color GetMaterialColor(MarketMaterial material);
    void SetStatus(const std::string& msg, bool isError = false, float duration = 2.8f);

    static void DrawGlassCard(
        Rectangle rect,
        Color fill,
        Color border,
        float roundness = 0.22f,
        float borderThick = 1.5f,
        bool hoverLift = false
    );
    void DrawMaterialIllustration(Rectangle bounds, MarketMaterial material) const;
    void DrawOptionTile(
        Rectangle rect,
        const char* label,
        const char* badge,
        bool active,
        bool hovered,
        Color accent,
        bool disabled = false,
        const MarketMaterial* iconMat = nullptr
    ) const;
    static void DrawActionCard(
        Rectangle rect,
        const char* title,
        const char* subtitle,
        bool hovered,
        Color topCol,
        Color botCol,
        Color accentBorder,
        bool enabled
    );
};