#include "MarketManager.h"
#include <algorithm>
#include <utility>

namespace {
Color WithAlpha(Color c, unsigned char a) {
    return Color{ c.r, c.g, c.b, a };
}

Color ShiftColor(Color c, int delta) {
    return Color{
        static_cast<unsigned char>(std::clamp(static_cast<int>(c.r) + delta, 0, 255)),
        static_cast<unsigned char>(std::clamp(static_cast<int>(c.g) + delta, 0, 255)),
        static_cast<unsigned char>(std::clamp(static_cast<int>(c.b) + delta, 0, 255)),
        c.a
    };
}

int ToInt(float value) {
    return static_cast<int>(value);
}

// Regles specifiques au BOIS (modifiable facilement ici)
constexpr int kWoodBaseGoldPrice = 10;
constexpr int kWoodCostFromStonePerUnit = 2; // 2 Pierre -> 1 Bois
constexpr int kWoodCostFromFoodPerUnit  = 3; // 3 Nourriture -> 1 Bois
constexpr int kWoodToFoodPerUnit        = 1; // 1 Bois -> 1 Nourriture
constexpr int kWoodToStonePerUnit       = 2; // 2 Bois -> 1 Pierre
} // namespace

MarketManager::MarketManager(int screenWidth, int screenHeight)
    : screenWidth_(std::max(320, screenWidth)), screenHeight_(std::max(240, screenHeight)) {}

void MarketManager::SetOpen(bool open) {
    open_ = open;
}

void MarketManager::Toggle() {
    open_ = !open_;
}

void MarketManager::SetScreenSize(int screenWidth, int screenHeight) {
    screenWidth_ = std::max(320, screenWidth);
    screenHeight_ = std::max(240, screenHeight);
}

void MarketManager::SetMaterialTextures(const Texture2D& woodTex, const Texture2D& stoneTex, const Texture2D& foodTex) {
    woodTex_ = woodTex;
    stoneTex_ = stoneTex;
    foodTex_ = foodTex;
}

MarketMaterial MarketManager::PickDifferentMaterial(MarketMaterial current, MarketMaterial forbidden) {
    if (current != forbidden) {
        return current;
    }
    if (forbidden != MarketMaterial::BOIS) {
        return MarketMaterial::BOIS;
    }
    if (forbidden != MarketMaterial::PIERRE) {
        return MarketMaterial::PIERRE;
    }
    return MarketMaterial::NOURRITURE;
}

MarketManager::MarketRects MarketManager::ComputeRects() const {
    constexpr float w = 720.0f;
    constexpr float h = 606.0f;
    const float x = (static_cast<float>(screenWidth_) - w) * 0.5f;
    const float y = (static_cast<float>(screenHeight_) - h) * 0.5f;

    MarketRects r{};
    r.panel = { x, y, w, h };
    r.closeBtn = { x + w - 54.0f, y + 20.0f, 34.0f, 34.0f };

    constexpr float pad = 24.0f;
    constexpr float gap = 12.0f;
    const float colW3 = (w - pad * 2.0f - gap * 2.0f) / 3.0f;
    const float colW2 = (w - pad * 2.0f - gap) / 2.0f;

    r.targetWood  = { x + pad,                      y + 196.0f, colW3, 42.0f };
    r.targetStone = { x + pad + colW3 + gap,          y + 196.0f, colW3, 42.0f };
    r.targetFood  = { x + pad + (colW3 + gap) * 2.0f, y + 196.0f, colW3, 42.0f };

    r.qty1  = { x + pad,                      y + 270.0f, colW3, 36.0f };
    r.qty10 = { x + pad + colW3 + gap,          y + 270.0f, colW3, 36.0f };
    r.qty50 = { x + pad + (colW3 + gap) * 2.0f, y + 270.0f, colW3, 36.0f };

    r.modeGold      = { x + pad,               y + 340.0f, colW2, 36.0f };
    r.modeMaterials = { x + pad + colW2 + gap, y + 340.0f, colW2, 36.0f };

    r.swapBtn     = { x + w - pad - 138.0f,         y + 386.0f, 138.0f, 24.0f };
    r.sourceWood  = { x + pad,                      y + 414.0f, colW3, 38.0f };
    r.sourceStone = { x + pad + colW3 + gap,          y + 414.0f, colW3, 38.0f };
    r.sourceFood  = { x + pad + (colW3 + gap) * 2.0f, y + 414.0f, colW3, 38.0f };

    const float actW = (w - pad * 2.0f - 14.0f) * 0.5f;
    r.buyBtn  = { x + pad,                y + 522.0f, actW, 54.0f };
    r.sellBtn = { x + pad + actW + 14.0f, y + 522.0f, actW, 54.0f };

    return r;
}

int MarketManager::GetBaseGoldPrice(MarketMaterial material) {
    switch (material) {
        case MarketMaterial::BOIS:       return kWoodBaseGoldPrice;
        case MarketMaterial::PIERRE:     return 12;
        case MarketMaterial::NOURRITURE: return 8;
        default:                         return kWoodBaseGoldPrice;
    }
}

int MarketManager::GetBuyGoldCost(MarketMaterial material, int quantity) const {
    const int q = std::max(1, quantity);
    return GetBaseGoldPrice(material) * q;
}

int MarketManager::GetSellGoldValue(MarketMaterial material, int quantity) const {
    const int q = std::max(1, quantity);
    const int raw = static_cast<int>(static_cast<float>(GetBaseGoldPrice(material) * q) * kSellGoldRatio);
    return std::max(1, raw);
}

int MarketManager::GetUnitMaterialRate(MarketMaterial source, MarketMaterial target) {
    if (source == target) {
        return 1;
    }

    // Cas impliquant le BOIS
    if (target == MarketMaterial::BOIS) {
        return (source == MarketMaterial::PIERRE) ? kWoodCostFromStonePerUnit : kWoodCostFromFoodPerUnit;
    }
    if (source == MarketMaterial::BOIS) {
        return (target == MarketMaterial::NOURRITURE) ? kWoodToFoodPerUnit : kWoodToStonePerUnit;
    }

    // Cas entre PIERRE et NOURRITURE
    if (target == MarketMaterial::NOURRITURE) {
        return 2; // Pierre -> Nourriture
    }
    return 3; // Nourriture -> Pierre
}

int MarketManager::GetMaterialCost(MarketMaterial source, MarketMaterial target, int quantity) const {
    if (source == target) {
        return 0;
    }
    const int q = std::max(1, quantity);
    return std::max(1, GetUnitMaterialRate(source, target) * q);
}

int MarketManager::GetStockValue(MarketMaterial material, int wood, int stone, int food) {
    switch (material) {
        case MarketMaterial::BOIS:       return wood;
        case MarketMaterial::PIERRE:     return stone;
        case MarketMaterial::NOURRITURE: return food;
        default:                         return wood;
    }
}

int* MarketManager::GetStockPtr(
    MarketMaterial material,
    int& wood,
    int& stone,
    int& food
) {
    switch (material) {
        case MarketMaterial::BOIS:       return &wood;
        case MarketMaterial::PIERRE:     return &stone;
        case MarketMaterial::NOURRITURE: return &food;
        default:                         return &wood;
    }
}

const char* MarketManager::GetMaterialName(MarketMaterial material) {
    switch (material) {
        case MarketMaterial::BOIS:       return "Bois";
        case MarketMaterial::PIERRE:     return "Pierre";
        case MarketMaterial::NOURRITURE: return "Nourriture";
        default:                         return "Bois";
    }
}

Color MarketManager::GetMaterialColor(MarketMaterial material) {
    switch (material) {
        case MarketMaterial::BOIS:       return Color{ 242, 174, 96, 255 };
        case MarketMaterial::PIERRE:     return Color{ 206, 222, 242, 255 };
        case MarketMaterial::NOURRITURE: return Color{ 126, 242, 162, 255 };
        default:                         return LIGHTGRAY;
    }
}

void MarketManager::SetStatus(const std::string& msg, bool isError, float duration) {
    statusMessage_ = msg;
    statusIsError_ = isError;
    statusTimer_ = duration;
}

bool MarketManager::BuyWithGold(
    MarketMaterial material,
    int quantity,
    int& gold,
    int& wood,
    int& stone,
    int& food
) {
    const int q = std::max(1, quantity);
    const int costGold = GetBuyGoldCost(material, q);
    if (gold < costGold) {
        SetStatus(TextFormat("Or insuffisant : %d Or requis (vous avez %d)", costGold, gold), true);
        return false;
    }
    int* targetStock = GetStockPtr(material, wood, stone, food);
    gold -= costGold;
    *targetStock += q;
    SetStatus(TextFormat("Achat effectue : -%d Or -> +%d %s", costGold, q, GetMaterialName(material)), false);
    return true;
}

bool MarketManager::SellForGold(
    MarketMaterial material,
    int quantity,
    int& gold,
    int& wood,
    int& stone,
    int& food
) {
    const int q = std::max(1, quantity);
    int* targetStock = GetStockPtr(material, wood, stone, food);
    if (*targetStock < q) {
        SetStatus(TextFormat("Stock de %s insuffisant (%d/%d)", GetMaterialName(material), *targetStock, q), true);
        return false;
    }
    const int gainGold = GetSellGoldValue(material, q);
    *targetStock -= q;
    gold += gainGold;
    SetStatus(TextFormat("Vente effectuee : -%d %s -> +%d Or", q, GetMaterialName(material), gainGold), false);
    return true;
}

bool MarketManager::TradeMaterials(
    MarketMaterial source,
    MarketMaterial target,
    int quantity,
    int& wood,
    int& stone,
    int& food
) {
    if (source == target) {
        SetStatus("Choisissez deux matieres premieres differentes", true);
        return false;
    }
    const int q = std::max(1, quantity);
    const int costSource = GetMaterialCost(source, target, q);
    int* sourceStock = GetStockPtr(source, wood, stone, food);
    int* targetStock = GetStockPtr(target, wood, stone, food);

    if (*sourceStock < costSource) {
        SetStatus(TextFormat("Manque %d %s pour recevoir %d %s", costSource, GetMaterialName(source), q, GetMaterialName(target)), true);
        return false;
    }

    *sourceStock -= costSource;
    *targetStock += q;
    SetStatus(TextFormat(
        "Echange reussi : -%d %s -> +%d %s",
        costSource, GetMaterialName(source), q, GetMaterialName(target)
    ), false);
    return true;
}

bool MarketManager::HandleInput(
    Vector2 mouse,
    bool leftClickPressed,
    float dt,
    int& gold,
    int& wood,
    int& stone,
    int& food
) {
    if (statusTimer_ > 0.0f) {
        statusTimer_ = std::max(0.0f, statusTimer_ - dt);
        if (statusTimer_ == 0.0f) {
            statusMessage_.clear();
            statusIsError_ = false;
        }
    }

    if (!open_) {
        return false;
    }

    const MarketRects r = ComputeRects();
    if (!CheckCollisionPointRec(mouse, r.panel)) {
        return false;
    }

    if (!leftClickPressed) {
        return true;
    }

    if (CheckCollisionPointRec(mouse, r.closeBtn)) {
        open_ = false;
        return true;
    }

    auto selectTarget = [&](MarketMaterial mat) {
        targetMaterial_ = mat;
        if (sourceMaterial_ == targetMaterial_) {
            sourceMaterial_ = PickDifferentMaterial(sourceMaterial_, targetMaterial_);
        }
    };

    if (CheckCollisionPointRec(mouse, r.targetWood))  { selectTarget(MarketMaterial::BOIS); return true; }
    if (CheckCollisionPointRec(mouse, r.targetStone)) { selectTarget(MarketMaterial::PIERRE); return true; }
    if (CheckCollisionPointRec(mouse, r.targetFood))  { selectTarget(MarketMaterial::NOURRITURE); return true; }

    if (CheckCollisionPointRec(mouse, r.qty1))  { quantity_ = 1; return true; }
    if (CheckCollisionPointRec(mouse, r.qty10)) { quantity_ = 10; return true; }
    if (CheckCollisionPointRec(mouse, r.qty50)) { quantity_ = 50; return true; }

    if (CheckCollisionPointRec(mouse, r.modeGold)) {
        paymentMode_ = MarketPaymentMode::OR;
        return true;
    }
    if (CheckCollisionPointRec(mouse, r.modeMaterials)) {
        paymentMode_ = MarketPaymentMode::MATERIAUX;
        if (sourceMaterial_ == targetMaterial_) {
            sourceMaterial_ = PickDifferentMaterial(sourceMaterial_, targetMaterial_);
        }
        return true;
    }

    if (paymentMode_ == MarketPaymentMode::MATERIAUX) {
        if (CheckCollisionPointRec(mouse, r.swapBtn) && sourceMaterial_ != targetMaterial_) {
            std::swap(sourceMaterial_, targetMaterial_);
            SetStatus(TextFormat("Sens inverse : %s <-> %s", GetMaterialName(sourceMaterial_), GetMaterialName(targetMaterial_)), false, 1.6f);
            return true;
        }

        if (CheckCollisionPointRec(mouse, r.sourceWood)  && targetMaterial_ != MarketMaterial::BOIS)       { sourceMaterial_ = MarketMaterial::BOIS; return true; }
        if (CheckCollisionPointRec(mouse, r.sourceStone) && targetMaterial_ != MarketMaterial::PIERRE)     { sourceMaterial_ = MarketMaterial::PIERRE; return true; }
        if (CheckCollisionPointRec(mouse, r.sourceFood)  && targetMaterial_ != MarketMaterial::NOURRITURE) { sourceMaterial_ = MarketMaterial::NOURRITURE; return true; }
    }

    if (CheckCollisionPointRec(mouse, r.buyBtn)) {
        if (paymentMode_ == MarketPaymentMode::OR) {
            BuyWithGold(targetMaterial_, quantity_, gold, wood, stone, food);
        } else {
            TradeMaterials(sourceMaterial_, targetMaterial_, quantity_, wood, stone, food);
        }
        return true;
    }

    if (CheckCollisionPointRec(mouse, r.sellBtn)) {
        if (paymentMode_ == MarketPaymentMode::OR) {
            SellForGold(targetMaterial_, quantity_, gold, wood, stone, food);
        } else if (sourceMaterial_ != targetMaterial_) {
            TradeMaterials(targetMaterial_, sourceMaterial_, quantity_, wood, stone, food);
        }
        return true;
    }

    return true;
}

void MarketManager::DrawGlassCard(
    Rectangle rect,
    Color fill,
    Color border,
    float roundness,
    float borderThick,
    bool hoverLift
) {
    const Rectangle r = hoverLift ? Rectangle{ rect.x, rect.y - 2.0f, rect.width, rect.height } : rect;

    DrawRectangleRounded({ r.x, r.y + 3.0f, r.width, r.height }, roundness, 12, Color{ 10, 14, 24, 90 });
    DrawRectangleRounded(r, roundness, 12, fill);
    DrawRectangleRoundedLinesEx(r, roundness, 12, borderThick, border);

    const Rectangle topSheen = {
        r.x + 10.0f,
        r.y + 2.0f,
        std::max(0.0f, r.width - 20.0f),
        2.0f
    };
    DrawRectangleRounded(topSheen, 0.5f, 6, WithAlpha(ShiftColor(fill, 55), 165));
}

void MarketManager::DrawMaterialIllustration(Rectangle bounds, MarketMaterial material) const {
    const Texture2D tex = (material == MarketMaterial::BOIS)
        ? woodTex_
        : ((material == MarketMaterial::PIERRE) ? stoneTex_ : foodTex_);

    if (tex.id != 0) {
        const Rectangle src = { 0.0f, 0.0f, static_cast<float>(tex.width), static_cast<float>(tex.height) };
        DrawTexturePro(tex, src, bounds, { 0.0f, 0.0f }, 0.0f, WHITE);
        return;
    }

    const float x = bounds.x;
    const float y = bounds.y;
    const float w = bounds.width;
    const float h = bounds.height;

    if (material == MarketMaterial::BOIS) {
        DrawRectangleRounded({ x + w * 0.05f, y + h * 0.52f, w * 0.78f, h * 0.36f }, 0.35f, 8, Color{ 168, 98, 38, 255 });
        DrawLine(ToInt(x + w * 0.12f), ToInt(y + h * 0.68f), ToInt(x + w * 0.72f), ToInt(y + h * 0.68f), Color{ 118, 62, 20, 255 });
        DrawEllipse(ToInt(x + w * 0.78f), ToInt(y + h * 0.70f), w * 0.14f, h * 0.19f, Color{ 244, 198, 138, 255 });
        DrawEllipseLines(ToInt(x + w * 0.78f), ToInt(y + h * 0.70f), w * 0.14f, h * 0.19f, Color{ 118, 62, 20, 255 });

        DrawRectangleRounded({ x + w * 0.14f, y + h * 0.16f, w * 0.76f, h * 0.38f }, 0.35f, 8, Color{ 214, 132, 56, 255 });
        DrawLine(ToInt(x + w * 0.20f), ToInt(y + h * 0.31f), ToInt(x + w * 0.78f), ToInt(y + h * 0.31f), Color{ 246, 182, 114, 255 });
        DrawEllipse(ToInt(x + w * 0.85f), ToInt(y + h * 0.35f), w * 0.14f, h * 0.20f, Color{ 252, 212, 156, 255 });
        DrawEllipseLines(ToInt(x + w * 0.85f), ToInt(y + h * 0.35f), w * 0.14f, h * 0.20f, Color{ 132, 72, 24, 255 });
        DrawCircleV({ x + w * 0.85f, y + h * 0.35f }, std::max(2.0f, h * 0.06f), Color{ 176, 110, 48, 255 });
    } else if (material == MarketMaterial::PIERRE) {
        const Vector2 topL = { x + w * 0.18f, y + h * 0.24f };
        const Vector2 topR = { x + w * 0.64f, y + h * 0.12f };
        const Vector2 right = { x + w * 0.92f, y + h * 0.50f };
        const Vector2 botR = { x + w * 0.68f, y + h * 0.88f };
        const Vector2 botL = { x + w * 0.16f, y + h * 0.82f };
        const Vector2 left = { x + w * 0.08f, y + h * 0.50f };
        const Vector2 hub = { x + w * 0.52f, y + h * 0.50f };

        DrawTriangle(hub, topL, topR, Color{ 226, 238, 252, 255 });
        DrawTriangle(hub, topR, right, Color{ 194, 210, 232, 255 });
        DrawTriangle(hub, right, botR, Color{ 142, 160, 186, 255 });
        DrawTriangle(hub, botR, botL, Color{ 118, 136, 164, 255 });
        DrawTriangle(hub, botL, left, Color{ 156, 174, 200, 255 });
        DrawTriangle(hub, left, topL, Color{ 188, 204, 226, 255 });

        DrawLineV(topL, topR, WHITE);
        DrawLineV(topR, right, Color{ 238, 246, 255, 255 });
        DrawCircleV({ x + w * 0.42f, y + h * 0.34f }, std::max(1.8f, h * 0.05f), WHITE);
    } else {
        DrawEllipse(ToInt(x + w * 0.42f), ToInt(y + h * 0.58f), w * 0.36f, h * 0.28f, Color{ 238, 174, 76, 255 });
        DrawEllipse(ToInt(x + w * 0.42f), ToInt(y + h * 0.50f), w * 0.33f, h * 0.20f, Color{ 252, 206, 114, 255 });
        DrawEllipseLines(ToInt(x + w * 0.42f), ToInt(y + h * 0.58f), w * 0.36f, h * 0.28f, Color{ 156, 98, 28, 255 });

        DrawLine(ToInt(x + w * 0.28f), ToInt(y + h * 0.42f), ToInt(x + w * 0.46f), ToInt(y + h * 0.62f), Color{ 178, 114, 34, 255 });
        DrawLine(ToInt(x + w * 0.42f), ToInt(y + h * 0.38f), ToInt(x + w * 0.60f), ToInt(y + h * 0.58f), Color{ 178, 114, 34, 255 });

        DrawCircleV({ x + w * 0.76f, y + h * 0.70f }, std::max(3.5f, h * 0.16f), Color{ 218, 72, 104, 255 });
        DrawCircleV({ x + w * 0.88f, y + h * 0.56f }, std::max(3.0f, h * 0.14f), Color{ 242, 104, 132, 255 });
        DrawCircleV({ x + w * 0.72f, y + h * 0.34f }, std::max(3.0f, h * 0.13f), Color{ 118, 236, 152, 255 });
    }
}

void MarketManager::DrawOptionTile(
    Rectangle rect,
    const char* label,
    const char* badge,
    bool active,
    bool hovered,
    Color accent,
    bool disabled,
    const MarketMaterial* iconMat
) const {
    const bool lift = !disabled && hovered;
    const Rectangle r = lift ? Rectangle{ rect.x, rect.y - 2.0f, rect.width, rect.height } : rect;

    const Color fill = disabled
        ? Color{ 44, 54, 74, 185 }
        : (active
            ? Color{ 74, 96, 136, 255 }
            : (hovered ? Color{ 66, 82, 112, 255 } : Color{ 54, 68, 94, 250 }));

    const Color border = disabled
        ? Color{ 88, 102, 128, 140 }
        : (active ? Color{ 255, 222, 112, 255 } : (hovered ? accent : Color{ 116, 136, 172, 225 }));

    DrawGlassCard(r, fill, border, 0.24f, active ? 2.0f : 1.3f, false);

    if (active && !disabled) {
        DrawRectangleRounded(
            { r.x + 10.0f, r.y + r.height - 4.0f, r.width - 20.0f, 2.5f },
            0.5f,
            4,
            accent
        );
    }

    int xCursor = ToInt(r.x) + 12;
    const int centerY = ToInt(r.y + r.height * 0.5f);

    if (iconMat != nullptr) {
        const float artSize = std::min(24.0f, r.height - 12.0f);
        DrawMaterialIllustration(
            { static_cast<float>(xCursor), static_cast<float>(centerY) - artSize * 0.5f, artSize, artSize },
            *iconMat
        );
        xCursor += ToInt(artSize) + 8;
    } else if (badge == nullptr) {
        const int tw = MeasureText(label, 15);
        xCursor = ToInt(r.x + (r.width - static_cast<float>(tw)) * 0.5f);
    }

    const Color txtCol = disabled ? Color{ 152, 166, 190, 255 } : (active ? WHITE : Color{ 242, 246, 255, 255 });
    DrawText(label, xCursor, centerY - 7, 14, txtCol);

    if (badge != nullptr && badge[0] != '\0') {
        const int bw = MeasureText(badge, 12);
        const int bx = ToInt(r.x + r.width) - bw - 10;
        DrawText(badge, bx, centerY - 6, 12, active ? Color{ 255, 226, 126, 255 } : Color{ 204, 216, 238, 255 });
    }
}

void MarketManager::DrawActionCard(
    Rectangle rect,
    const char* title,
    const char* subtitle,
    bool hovered,
    Color topCol,
    Color botCol,
    Color accentBorder,
    bool enabled
) {
    const Rectangle r = (enabled && hovered) ? Rectangle{ rect.x, rect.y - 2.0f, rect.width, rect.height } : rect;

    DrawRectangleRounded({ r.x, r.y + 4.0f, r.width, r.height }, 0.22f, 12, Color{ 14, 20, 32, 125 });

    if (!enabled) {
        DrawGlassCard(r, Color{ 56, 68, 90, 220 }, Color{ 104, 120, 148, 175 }, 0.22f, 1.3f, false);
        DrawText(title, ToInt(r.x) + 18, ToInt(r.y) + 10, 16, Color{ 166, 178, 200, 255 });
        DrawText(subtitle, ToInt(r.x) + 18, ToInt(r.y) + 31, 12, Color{ 142, 156, 178, 255 });
        return;
    }

    const Color t = hovered ? ShiftColor(topCol, 24) : topCol;
    const Color b = hovered ? ShiftColor(botCol, 20) : botCol;
    DrawRectangleGradientV(
        ToInt(r.x),
        ToInt(r.y),
        ToInt(r.width),
        ToInt(r.height),
        t,
        b
    );
    DrawRectangleRoundedLinesEx(r, 0.22f, 12, hovered ? 2.2f : 1.6f, hovered ? WHITE : accentBorder);

    const Rectangle topSheen = {
        r.x + 12.0f,
        r.y + 2.0f,
        std::max(0.0f, r.width - 24.0f),
        2.0f
    };
    DrawRectangleRounded(topSheen, 0.5f, 6, Color{ 255, 255, 255, 95 });

    DrawText(title, ToInt(r.x) + 18, ToInt(r.y) + 10, 16, WHITE);
    DrawText(subtitle, ToInt(r.x) + 18, ToInt(r.y) + 31, 12, Color{ 248, 252, 255, 245 });
}

void MarketManager::Draw(Vector2 mouse, int gold, int wood, int stone, int food) const {
    if (!open_) {
        return;
    }

    const MarketRects r = ComputeRects();
    const int px = ToInt(r.panel.x);
    const int py = ToInt(r.panel.y);
    const int pw = ToInt(r.panel.width);
    const int ph = ToInt(r.panel.height);

    DrawRectangle(0, 0, screenWidth_, screenHeight_, Color{ 18, 26, 42, 120 });
    DrawRectangleRounded(
        { r.panel.x + 6.0f, r.panel.y + 10.0f, r.panel.width, r.panel.height },
        0.045f,
        16,
        Color{ 12, 18, 30, 120 }
    );

    DrawRectangleGradientV(px, py, pw, ph, Color{ 62, 76, 102, 252 }, Color{ 45, 57, 79, 255 });
    DrawRectangleRoundedLinesEx(r.panel, 0.045f, 16, 2.2f, Color{ 255, 224, 124, 255 });

    const Rectangle med = { r.panel.x + 24.0f, r.panel.y + 20.0f, 44.0f, 44.0f };
    DrawRectangleGradientV(
        ToInt(med.x), ToInt(med.y), ToInt(med.width), ToInt(med.height),
        Color{ 255, 224, 118, 255 }, Color{ 222, 166, 48, 255 }
    );
    DrawRectangleRoundedLinesEx(med, 0.28f, 10, 1.6f, WHITE);
    DrawCircleV({ med.x + 22.0f, med.y + 22.0f }, 9.0f, Color{ 56, 42, 16, 220 });
    DrawCircleV({ med.x + 22.0f, med.y + 22.0f }, 4.0f, Color{ 255, 228, 130, 255 });

    DrawText("Marche Royal", px + 80, py + 19, 24, Color{ 255, 224, 118, 255 });
    DrawText("Achat / vente contre Or ou troc entre matieres premieres", px + 80, py + 46, 13, Color{ 212, 224, 244, 255 });

    const bool hoverClose = CheckCollisionPointRec(mouse, r.closeBtn);
    DrawGlassCard(
        r.closeBtn,
        hoverClose ? Color{ 232, 84, 94, 255 } : Color{ 98, 68, 82, 245 },
        hoverClose ? WHITE : Color{ 206, 124, 136, 230 },
        0.28f, 1.5f, hoverClose
    );
    DrawText("X", ToInt(r.closeBtn.x) + 11, ToInt(r.closeBtn.y) + 9, 16, WHITE);

    constexpr float cardGap = 12.0f;
    const float cardW = (r.panel.width - 48.0f - cardGap * 3.0f) / 4.0f;
    const float cardY = r.panel.y + 84.0f;

    const struct {
        const char* label;
        int val;
        Color col;
        bool isGold;
        MarketMaterial mat;
    } cards[4] = {
        { "Or",         gold,  Color{ 255, 224, 118, 255 },  true,  MarketMaterial::BOIS       },
        { "Bois",       wood,  GetMaterialColor(MarketMaterial::BOIS),       false, MarketMaterial::BOIS       },
        { "Pierre",     stone, GetMaterialColor(MarketMaterial::PIERRE),     false, MarketMaterial::PIERRE     },
        { "Nourriture", food,  GetMaterialColor(MarketMaterial::NOURRITURE), false, MarketMaterial::NOURRITURE }
    };

    for (int i = 0; i < 4; ++i) {
        const Rectangle cRect = {
            r.panel.x + 24.0f + static_cast<float>(i) * (cardW + cardGap),
            cardY, cardW, 78.0f
        };
        const bool hoverCard = CheckCollisionPointRec(mouse, cRect);
        const bool isTarget = !cards[i].isGold && cards[i].mat == targetMaterial_;
        const bool isSource = !cards[i].isGold && paymentMode_ == MarketPaymentMode::MATERIAUX && cards[i].mat == sourceMaterial_;

        DrawGlassCard(
            cRect,
            isTarget ? Color{ 76, 98, 140, 255 } : (isSource ? Color{ 82, 74, 98, 255 } : Color{ 54, 68, 94, 250 }),
            isTarget ? Color{ 126, 242, 162, 255 } : (isSource ? Color{ 255, 194, 102, 255 } : Color{ 122, 142, 178, 225 }),
            0.22f, (isTarget || isSource) ? 1.8f : 1.3f, hoverCard
        );

        if (cards[i].isGold) {
            DrawCircleV({ cRect.x + 22.0f, cRect.y + 21.0f }, 8.5f, Color{ 255, 224, 118, 255 });
            DrawCircleLines(ToInt(cRect.x + 22.0f), ToInt(cRect.y + 21.0f), 8.5f, WHITE);
            DrawCircleV({ cRect.x + 22.0f, cRect.y + 21.0f }, 3.5f, Color{ 196, 142, 34, 255 });
        } else {
            DrawMaterialIllustration({ cRect.x + 11.0f, cRect.y + 10.0f, 22.0f, 22.0f }, cards[i].mat);
        }
        DrawText(cards[i].label, ToInt(cRect.x) + 38, ToInt(cRect.y) + 14, 14, WHITE);
        DrawText(TextFormat("%d", cards[i].val), ToInt(cRect.x) + 16, ToInt(cRect.y) + 42, 24, cards[i].col);
    }

    DrawText(
        (paymentMode_ == MarketPaymentMode::OR) ? "MATIERE (ACHAT / VENTE OR)" : "MATIERE A RECEVOIR",
        px + 24, py + 176, 11, Color{ 126, 242, 162, 255 }
    );
    constexpr MarketMaterial mWood = MarketMaterial::BOIS;
    constexpr MarketMaterial mStone = MarketMaterial::PIERRE;
    constexpr MarketMaterial mFood = MarketMaterial::NOURRITURE;

    DrawOptionTile(
        r.targetWood, "Bois", TextFormat("%d or/u", GetBaseGoldPrice(MarketMaterial::BOIS)),
        targetMaterial_ == MarketMaterial::BOIS, CheckCollisionPointRec(mouse, r.targetWood),
        GetMaterialColor(MarketMaterial::BOIS), false, &mWood
    );
    DrawOptionTile(
        r.targetStone, "Pierre", TextFormat("%d or/u", GetBaseGoldPrice(MarketMaterial::PIERRE)),
        targetMaterial_ == MarketMaterial::PIERRE, CheckCollisionPointRec(mouse, r.targetStone),
        GetMaterialColor(MarketMaterial::PIERRE), false, &mStone
    );
    DrawOptionTile(
        r.targetFood, "Nourriture", TextFormat("%d or/u", GetBaseGoldPrice(MarketMaterial::NOURRITURE)),
        targetMaterial_ == MarketMaterial::NOURRITURE, CheckCollisionPointRec(mouse, r.targetFood),
        GetMaterialColor(MarketMaterial::NOURRITURE), false, &mFood
    );

    DrawText("QUANTITE", px + 24, py + 250, 11, Color{ 214, 226, 246, 255 });
    const char* totalLabel = TextFormat("Lot : %d", quantity_);
    DrawText(totalLabel, px + pw - 24 - MeasureText(totalLabel, 13), py + 249, 13, Color{ 148, 228, 255, 255 });

    DrawOptionTile(r.qty1,  "x1",  nullptr, quantity_ == 1,  CheckCollisionPointRec(mouse, r.qty1),  Color{ 148, 228, 255, 255 });
    DrawOptionTile(r.qty10, "x10", nullptr, quantity_ == 10, CheckCollisionPointRec(mouse, r.qty10), Color{ 148, 228, 255, 255 });
    DrawOptionTile(r.qty50, "x50", nullptr, quantity_ == 50, CheckCollisionPointRec(mouse, r.qty50), Color{ 148, 228, 255, 255 });

    DrawText("MODE D'ECHANGE", px + 24, py + 320, 11, Color{ 214, 226, 246, 255 });
    DrawOptionTile(
        r.modeGold, "Avec Or", "Acheter / Vendre",
        paymentMode_ == MarketPaymentMode::OR, CheckCollisionPointRec(mouse, r.modeGold),
        Color{ 255, 224, 118, 255 }
    );
    DrawOptionTile(
        r.modeMaterials, "Matiere <-> Matiere", "Troc",
        paymentMode_ == MarketPaymentMode::MATERIAUX, CheckCollisionPointRec(mouse, r.modeMaterials),
        Color{ 255, 194, 102, 255 }
    );

    const int costGold = GetBuyGoldCost(targetMaterial_, quantity_);
    const int gainGold = GetSellGoldValue(targetMaterial_, quantity_);
    const int costMat = GetMaterialCost(sourceMaterial_, targetMaterial_, quantity_);
    const int unitRate = GetUnitMaterialRate(sourceMaterial_, targetMaterial_);
    const int reverseCostMat = GetMaterialCost(targetMaterial_, sourceMaterial_, quantity_);
    const int targetStock = GetStockValue(targetMaterial_, wood, stone, food);
    const int sourceStock = GetStockValue(sourceMaterial_, wood, stone, food);

    if (paymentMode_ == MarketPaymentMode::MATERIAUX) {
        DrawText("MATIERE A DONNER (COUT PAR UNITE RECUE)", px + 24, py + 390, 11, Color{ 255, 194, 102, 255 });

        const bool hoverSwap = CheckCollisionPointRec(mouse, r.swapBtn) && sourceMaterial_ != targetMaterial_;
        DrawGlassCard(
            r.swapBtn,
            hoverSwap ? Color{ 82, 114, 168, 255 } : Color{ 62, 78, 108, 245 },
            hoverSwap ? WHITE : Color{ 148, 182, 232, 220 },
            0.3f, 1.2f, hoverSwap
        );
        const char* swapTxt = "INVERSER <->";
        DrawText(swapTxt, ToInt(r.swapBtn.x + (r.swapBtn.width - static_cast<float>(MeasureText(swapTxt, 11))) * 0.5f), ToInt(r.swapBtn.y) + 6, 11, WHITE);

        DrawOptionTile(
            r.sourceWood, "Bois",
            (targetMaterial_ == MarketMaterial::BOIS) ? "-" : TextFormat("%d/u", GetUnitMaterialRate(MarketMaterial::BOIS, targetMaterial_)),
            sourceMaterial_ == MarketMaterial::BOIS, CheckCollisionPointRec(mouse, r.sourceWood),
            GetMaterialColor(MarketMaterial::BOIS), targetMaterial_ == MarketMaterial::BOIS, &mWood
        );
        DrawOptionTile(
            r.sourceStone, "Pierre",
            (targetMaterial_ == MarketMaterial::PIERRE) ? "-" : TextFormat("%d/u", GetUnitMaterialRate(MarketMaterial::PIERRE, targetMaterial_)),
            sourceMaterial_ == MarketMaterial::PIERRE, CheckCollisionPointRec(mouse, r.sourceStone),
            GetMaterialColor(MarketMaterial::PIERRE), targetMaterial_ == MarketMaterial::PIERRE, &mStone
        );
        DrawOptionTile(
            r.sourceFood, "Nourriture",
            (targetMaterial_ == MarketMaterial::NOURRITURE) ? "-" : TextFormat("%d/u", GetUnitMaterialRate(MarketMaterial::NOURRITURE, targetMaterial_)),
            sourceMaterial_ == MarketMaterial::NOURRITURE, CheckCollisionPointRec(mouse, r.sourceFood),
            GetMaterialColor(MarketMaterial::NOURRITURE), targetMaterial_ == MarketMaterial::NOURRITURE, &mFood
        );
    } else {
        DrawText(
            TextFormat("TARIFS OR POUR %s (STOCK : %d)", GetMaterialName(targetMaterial_), targetStock),
            px + 24, py + 394, 11, Color{ 255, 224, 118, 255 }
        );
    }

    const float sumW = (r.panel.width - 62.0f) * 0.5f;
    const Rectangle sumLeft  = { r.panel.x + 24.0f,        r.panel.y + 462.0f, sumW, 52.0f };
    const Rectangle sumRight = { r.panel.x + 38.0f + sumW, r.panel.y + 462.0f, sumW, 52.0f };

    DrawGlassCard(sumLeft,  Color{ 54, 68, 94, 250 }, Color{ 122, 142, 178, 225 }, 0.22f, 1.3f, false);
    DrawGlassCard(sumRight, Color{ 54, 68, 94, 250 }, Color{ 122, 142, 178, 225 }, 0.22f, 1.3f, false);

    if (paymentMode_ == MarketPaymentMode::OR) {
        const bool canAffordGold = (gold >= costGold);
        const bool canSellMat = (targetStock >= quantity_);

        DrawText("ACHAT (PAYER EN OR)", ToInt(sumLeft.x) + 14, ToInt(sumLeft.y) + 8, 11, Color{ 214, 226, 246, 255 });
        DrawText(
            TextFormat("-%d Or -> +%d %s", costGold, quantity_, GetMaterialName(targetMaterial_)),
            ToInt(sumLeft.x) + 14, ToInt(sumLeft.y) + 26, 16,
            canAffordGold ? Color{ 255, 224, 118, 255 } : Color{ 255, 128, 128, 255 }
        );

        DrawText("VENTE (GAGNER DE L'OR)", ToInt(sumRight.x) + 14, ToInt(sumRight.y) + 8, 11, Color{ 214, 226, 246, 255 });
        DrawText(
            TextFormat("-%d %s -> +%d Or", quantity_, GetMaterialName(targetMaterial_), gainGold),
            ToInt(sumRight.x) + 14, ToInt(sumRight.y) + 26, 16,
            canSellMat ? Color{ 126, 242, 162, 255 } : Color{ 255, 128, 128, 255 }
        );
    } else {
        const bool okMat = (sourceMaterial_ != targetMaterial_) && (sourceStock >= costMat);
        DrawText(
            TextFormat("A DONNER (taux %d:%d)", unitRate, 1),
            ToInt(sumLeft.x) + 14, ToInt(sumLeft.y) + 8, 11, Color{ 214, 226, 246, 255 }
        );
        DrawText(
            TextFormat("-%d %s", costMat, GetMaterialName(sourceMaterial_)),
            ToInt(sumLeft.x) + 14, ToInt(sumLeft.y) + 25, 18,
            okMat ? Color{ 255, 194, 102, 255 } : Color{ 255, 128, 128, 255 }
        );

        DrawText("A RECEVOIR", ToInt(sumRight.x) + 14, ToInt(sumRight.y) + 8, 11, Color{ 214, 226, 246, 255 });
        DrawText(
            TextFormat("+%d %s", quantity_, GetMaterialName(targetMaterial_)),
            ToInt(sumRight.x) + 14, ToInt(sumRight.y) + 25, 18, Color{ 126, 242, 162, 255 }
        );
    }

    const bool canMainAction = (paymentMode_ == MarketPaymentMode::OR)
        ? (gold >= costGold)
        : (sourceMaterial_ != targetMaterial_ && sourceStock >= costMat);

    const bool canSecondaryAction = (paymentMode_ == MarketPaymentMode::OR)
        ? (targetStock >= quantity_)
        : (sourceMaterial_ != targetMaterial_ && targetStock >= reverseCostMat);

    DrawActionCard(
        r.buyBtn,
        (paymentMode_ == MarketPaymentMode::OR) ? "ACHETER" : "ECHANGER",
        (paymentMode_ == MarketPaymentMode::OR)
            ? TextFormat("-%d Or pour +%d %s", costGold, quantity_, GetMaterialName(targetMaterial_))
            : TextFormat("-%d %s -> +%d %s", costMat, GetMaterialName(sourceMaterial_), quantity_, GetMaterialName(targetMaterial_)),
        CheckCollisionPointRec(mouse, r.buyBtn),
        Color{ 76, 198, 124, 255 }, Color{ 44, 142, 84, 255 }, Color{ 168, 250, 198, 255 },
        canMainAction
    );

    DrawActionCard(
        r.sellBtn,
        (paymentMode_ == MarketPaymentMode::OR) ? "VENDRE" : "ECHANGE INVERSE",
        (paymentMode_ == MarketPaymentMode::OR)
            ? TextFormat("-%d %s pour +%d Or", quantity_, GetMaterialName(targetMaterial_), gainGold)
            : TextFormat("-%d %s -> +%d %s", reverseCostMat, GetMaterialName(targetMaterial_), quantity_, GetMaterialName(sourceMaterial_)),
        CheckCollisionPointRec(mouse, r.sellBtn),
        Color{ 232, 168, 56, 255 }, Color{ 172, 112, 30, 255 }, Color{ 255, 228, 134, 255 },
        canSecondaryAction
    );

    if (!statusMessage_.empty()) {
        DrawText(
            statusMessage_.c_str(),
            px + 24,
            py + ph - 20,
            12,
            statusIsError_ ? Color{ 255, 136, 136, 255 } : Color{ 255, 224, 118, 255 }
        );
    }
}