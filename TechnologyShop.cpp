#include "TechnologyShop.h"
#include "technologyTree.h"
#include <algorithm>
#include <array>
#include <cstdio>
#include <string>
#include <vector>

namespace {
constexpr int kPanelWidth = 1040;
constexpr int kPanelHeight = 620;
constexpr int kHeaderHeight = 64;
constexpr int kPadding = 20;
constexpr int kTabHeight = 38;
constexpr int kCardHeight = 74;
constexpr int kCardGap = 10;
constexpr float kListInnerPad = 8.0f;

const char* ToTechId(TechnologyType type) {
    switch (type) {
        // Classe Verte
        case TechnologyType::EXTRACTION_SURFACE:         return "extraction_surface";
        case TechnologyType::SYLVICULTURE_OPTIMISEE:     return "sylviculture_optimisee";
        case TechnologyType::CARRIERES_OUTILLEES:        return "carrieres_outillees";
        case TechnologyType::COMMERCANTS_ITINERANTS:     return "commercants_itinerants";
        case TechnologyType::RATIONNEMENT_TACTIQUE:      return "rationnement_tactique";
        case TechnologyType::CARTOGRAPHIE_COMMERCIALE:   return "cartographie_commerciale";
        case TechnologyType::FOURNEAUX_AMELIORES:        return "fourneaux_ameliores";
        case TechnologyType::OUTILS_ACIER_TREMPE:        return "outils_acier_trempe";
        case TechnologyType::STANDARDISATION_MONNAIES:   return "standardisation_monnaies";
        case TechnologyType::OPTIMISATION_RECOLTES:      return "optimisation_recoltes";
        case TechnologyType::LOGISTIQUE_MILITAIRE:       return "logistique_militaire";
        case TechnologyType::MAITRISE_OR_ALCHIMIQUE:     return "maitrise_or_alchimique";

        // Classe Rouge
        case TechnologyType::POINTES_FLECHES_DURCIES:    return "pointes_fleches_durcies";
        case TechnologyType::BRISE_BOUCLIERS:            return "brise_boucliers";
        case TechnologyType::FANIONS_RALLIEMENT:         return "fanions_ralliement";
        case TechnologyType::GRAISSES_INFLAMMABLES:      return "graisses_inflammables";
        case TechnologyType::CONSTRUCTION_PIEUX:         return "construction_pieux";
        case TechnologyType::GUET_BASE:                  return "guet_base";
        case TechnologyType::POUDRE_NOIRE_EXPLOSIVE:     return "poudre_noire_explosive";
        case TechnologyType::ENTRAINEMENT_VETERANS:      return "entrainement_veterans";
        case TechnologyType::TACTIQUES_EMBUSCADE:        return "tactiques_embuscade";
        case TechnologyType::FONDERIE_PRECISION:         return "fonderie_precision";
        case TechnologyType::BALISTIQUE_AVANCEE:         return "balistique_avancee";
        case TechnologyType::AFFUTAGE_LAMES:             return "affutage_lames";

        // Classe Bleue
        case TechnologyType::HERISSONS_ANTI_CAVALERIE:   return "herissons_anti_cavalerie";
        case TechnologyType::GONDS_RENFORCES:            return "gonds_renforces";
        case TechnologyType::EGOUTS_FORTIFIES:           return "egouts_fortifies";
        case TechnologyType::ECLAIREURS_REMPARTS:        return "eclaireurs_remparts";
        case TechnologyType::RENFORCEMENT_STRUCTUREL:    return "renforcement_structurel";
        case TechnologyType::RESEAU_COMMUNICATION:       return "reseau_communication";
        case TechnologyType::MAITRISE_ARCANIQUE:         return "maitrise_arcanique";
        case TechnologyType::ARCHITECTURE_RENFORCEE:     return "architecture_renforcee";
        case TechnologyType::ALCHIMIE_FER:               return "alchimie_fer";
        case TechnologyType::BOUCLIER_ENERGETIQUE_REACTIF: return "bouclier_energetique_reactif";
        case TechnologyType::CHAMP_STASE_DEFENSIF:       return "champ_stase_defensif";
        case TechnologyType::CITADELLE_IMPENETRABLE:     return "citadelle_impenetrable";

        case TechnologyType::COUNT:
        default:                                         return "";
    }
}

bool CanAfford(const TechnologyCost& cost, int gold, int wood, int stone, int food) {
    return gold >= cost.gold &&
           wood >= cost.wood &&
           stone >= cost.stone &&
           food >= cost.food;
}

void SpendResources(const TechnologyCost& cost, int& gold, int& wood, int& stone, int& food) {
    gold -= cost.gold;
    wood -= cost.wood;
    stone -= cost.stone;
    food -= cost.food;
}

std::string FormatCost(const TechnologyCost& cost) {
    std::string parts;
    auto appendPart = [&parts](const char* label, int value) {
        if (value <= 0) return;
        if (!parts.empty()) parts += "  |  ";
        parts += std::string(label) + ": " + std::to_string(value);
    };
    appendPart("Or", cost.gold);
    appendPart("Bois", cost.wood);
    appendPart("Pierre", cost.stone);
    appendPart("Nourriture", cost.food);
    return parts.empty() ? "Gratuit" : parts;
}

Rectangle GetPanelRect(int screenWidth, int screenHeight) {
    const float w = static_cast<float>(std::min(kPanelWidth, screenWidth - 40));
    const float h = static_cast<float>(std::min(kPanelHeight, screenHeight - 40));
    const float x = (static_cast<float>(screenWidth) - w) * 0.5f;
    const float y = (static_cast<float>(screenHeight) - h) * 0.5f;
    return Rectangle{x, y, w, h};
}

Rectangle GetCloseButtonRect(const Rectangle& panel) {
    return Rectangle{
        panel.x + panel.width - kPadding - 32.0f,
        panel.y + 16.0f,
        32.0f,
        32.0f
    };
}

Rectangle GetTabRect(const Rectangle& panel, size_t index) {
    const float tabsY = panel.y + kHeaderHeight + 10.0f;
    const float tabWidth = (panel.width - kPadding * 2.0f - 20.0f) / 3.0f;
    return Rectangle{
        panel.x + kPadding + static_cast<float>(index) * (tabWidth + 10.0f),
        tabsY,
        tabWidth,
        static_cast<float>(kTabHeight)
    };
}

Rectangle GetListAreaRect(const Rectangle& panel) {
    const float tabsY = panel.y + kHeaderHeight + 10.0f;
    return Rectangle{
        panel.x + kPadding,
        tabsY + kTabHeight + 14.0f,
        panel.width - kPadding * 2.0f,
        panel.height - (tabsY - panel.y) - kTabHeight - 28.0f
    };
}

std::vector<const TechnologyInfo*> GetTechnologiesByClass(TechnologyClass techClass) {
    std::vector<const TechnologyInfo*> result;
    for (const auto& tech : TechnologyDatabase::GetAllTechnologies()) {
        if (tech.techClass == techClass) {
            result.push_back(&tech);
        }
    }
    return result;
}
} // namespace

TechnologyShop::TechnologyShop(int screenWidth, int screenHeight, const TechnologyTree* tree)
    : m_isOpen(false),
      m_screenWidth(screenWidth),
      m_screenHeight(screenHeight),
      m_tree(tree),
      m_activeClass(TechnologyClass::GREEN_ECONOMY),
      m_scrollY(0.0f) {
    SyncFromTree();
}

void TechnologyShop::Toggle() {
    m_isOpen = !m_isOpen;
    if (m_isOpen) {
        SyncFromTree();
    }
}

void TechnologyShop::Resize(int screenWidth, int screenHeight) {
    m_screenWidth = screenWidth;
    m_screenHeight = screenHeight;
}

void TechnologyShop::MarkUnlocked(TechnologyType type) {
    if (type != TechnologyType::COUNT) {
        m_unlockedTechs.insert(type);
    }
}

void TechnologyShop::SyncFromTree() {
    if (!m_tree) {
        return;
    }
    for (const auto& info : TechnologyDatabase::GetAllTechnologies()) {
        const char* id = ToTechId(info.type);
        if (id[0] != '\0' && m_tree->isUnlocked(id)) {
            m_unlockedTechs.insert(info.type);
        }
    }
}

bool TechnologyShop::IsUnlocked(TechnologyType type) const {
    if (m_unlockedTechs.find(type) != m_unlockedTechs.end()) {
        return true;
    }
    if (m_tree) {
        const char* id = ToTechId(type);
        return id[0] != '\0' && m_tree->isUnlocked(id);
    }
    return false;
}

bool TechnologyShop::CanResearch(
    TechnologyType type,
    int gold, int wood, int stone, int food,
    std::string* outReason
) const {
    if (IsUnlocked(type)) {
        if (outReason) *outReason = "Debloquee";
        return false;
    }
    if (m_tree) {
        const char* id = ToTechId(type);
        if (id[0] != '\0' && !m_tree->canUnlock(id)) {
            if (outReason) *outReason = "Prerequis requis";
            return false;
        }
    }
    const TechnologyInfo& info = TechnologyDatabase::GetInfo(type);
    if (!CanAfford(info.cost, gold, wood, stone, food)) {
        if (outReason) *outReason = "Ressources insuffisantes";
        return false;
    }
    if (outReason) *outReason = "Rechercher";
    return true;
}

TechnologyType TechnologyShop::HandleInput(Vector2 mouse, int& gold, int& wood, int& stone, int& food) {
    if (!m_isOpen) {
        return TechnologyType::COUNT;
    }
    SyncFromTree();
    const Rectangle panel = GetPanelRect(m_screenWidth, m_screenHeight);
    if (!CheckCollisionPointRec(mouse, panel)) {
        return TechnologyType::COUNT;
    }
    const bool leftClicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    const Rectangle closeBtn = GetCloseButtonRect(panel);
    if (leftClicked && CheckCollisionPointRec(mouse, closeBtn)) {
        m_isOpen = false;
        return TechnologyType::COUNT;
    }
    const std::array<TechnologyClass, 3> classes = {
        TechnologyClass::GREEN_ECONOMY,
        TechnologyClass::RED_OFFENSE,
        TechnologyClass::BLUE_DEFENSE
    };
    for (size_t i = 0; i < classes.size(); ++i) {
        const Rectangle tabRect = GetTabRect(panel, i);
        if (leftClicked && CheckCollisionPointRec(mouse, tabRect)) {
            m_activeClass = classes[i];
            m_scrollY = 0.0f;
            return TechnologyType::COUNT;
        }
    }
    const Rectangle listArea = GetListAreaRect(panel);
    const std::vector<const TechnologyInfo*> filtered = GetTechnologiesByClass(m_activeClass);
    const float totalContentHeight =
        kListInnerPad * 2.0f +
        static_cast<float>(filtered.size()) * (kCardHeight + kCardGap) - kCardGap;
    const float maxScroll = std::max(0.0f, totalContentHeight - listArea.height);
    if (CheckCollisionPointRec(mouse, listArea)) {
        const float wheel = GetMouseWheelMove();
        if (wheel != 0.0f) {
            m_scrollY = std::clamp(m_scrollY - wheel * 42.0f, 0.0f, maxScroll);
        }
    }
    if (!leftClicked || !CheckCollisionPointRec(mouse, listArea)) {
        return TechnologyType::COUNT;
    }
    for (size_t i = 0; i < filtered.size(); ++i) {
        const TechnologyInfo* tech = filtered[i];
        const float cardY = listArea.y + kListInnerPad + static_cast<float>(i) * (kCardHeight + kCardGap) - m_scrollY;
        const Rectangle cardRect = {
            listArea.x + kListInnerPad,
            cardY,
            listArea.width - kListInnerPad * 2.0f,
            static_cast<float>(kCardHeight)
        };
        if (cardRect.y + cardRect.height < listArea.y || cardRect.y > listArea.y + listArea.height) {
            continue;
        }
        const Rectangle buyBtn = {
            cardRect.x + cardRect.width - 176.0f,
            cardRect.y + (cardRect.height - 34.0f) * 0.5f,
            162.0f,
            34.0f
        };
        if (CanResearch(tech->type, gold, wood, stone, food) && CheckCollisionPointRec(mouse, buyBtn)) {
            SpendResources(tech->cost, gold, wood, stone, food);
            m_unlockedTechs.insert(tech->type);
            return tech->type;
        }
    }
    return TechnologyType::COUNT;
}

void TechnologyShop::Draw(Vector2 mouse) const {
    if (!m_isOpen) {
        return;
    }
    DrawRectangle(0, 0, m_screenWidth, m_screenHeight, Color{0, 0, 0, 150});
    const Rectangle panel = GetPanelRect(m_screenWidth, m_screenHeight);
    DrawRectangleRec(panel, Color{24, 27, 34, 255});
    DrawRectangleLinesEx(panel, 2.0f, Color{90, 102, 122, 255});
    DrawText("Atelier de Technologies", static_cast<int>(panel.x + kPadding), static_cast<int>(panel.y + 18), 24, RAYWHITE);
    const Rectangle closeBtn = GetCloseButtonRect(panel);
    const bool closeHover = CheckCollisionPointRec(mouse, closeBtn);
    DrawRectangleRec(closeBtn, closeHover ? Color{180, 60, 60, 255} : Color{55, 62, 75, 255});
    DrawRectangleLinesEx(closeBtn, 1.5f, LIGHTGRAY);
    DrawText("X", static_cast<int>(closeBtn.x + 10.0f), static_cast<int>(closeBtn.y + 6.0f), 20, RAYWHITE);

    struct TabDef {
        TechnologyClass cls;
        const char* label;
        Color accent;
    };
    const std::array<TabDef, 3> tabs = {{
        {TechnologyClass::GREEN_ECONOMY, "Classe Verte — Economie & Ressources", Color{56, 168, 98, 255}},
        {TechnologyClass::RED_OFFENSE, "Classe Rouge — Offensif & Combat", Color{196, 68, 68, 255}},
        {TechnologyClass::BLUE_DEFENSE, "Classe Bleue — Defense & Arcanes", Color{64, 128, 214, 255}}
    }};

    for (size_t i = 0; i < tabs.size(); ++i) {
        const Rectangle tabRect = GetTabRect(panel, i);
        const bool isSelected = (m_activeClass == tabs[i].cls);
        const bool isHover = CheckCollisionPointRec(mouse, tabRect);
        const Color bg = isSelected ? tabs[i].accent : (isHover ? Color{48, 55, 68, 255} : Color{36, 41, 51, 255});
        DrawRectangleRec(tabRect, bg);
        DrawRectangleLinesEx(tabRect, isSelected ? 2.0f : 1.0f, isSelected ? RAYWHITE : Color{80, 90, 108, 255});
        DrawText(tabs[i].label, static_cast<int>(tabRect.x + 12.0f), static_cast<int>(tabRect.y + 10.0f), 16, RAYWHITE);
    }

    const Rectangle listArea = GetListAreaRect(panel);
    DrawRectangleRec(listArea, Color{18, 21, 27, 255});
    DrawRectangleLinesEx(listArea, 1.0f, Color{52, 60, 74, 255});

    const std::vector<const TechnologyInfo*> filtered = GetTechnologiesByClass(m_activeClass);

    BeginScissorMode(
        static_cast<int>(listArea.x),
        static_cast<int>(listArea.y),
        static_cast<int>(listArea.width),
        static_cast<int>(listArea.height)
    );

    for (size_t i = 0; i < filtered.size(); ++i) {
        const TechnologyInfo* tech = filtered[i];
        const float cardY = listArea.y + kListInnerPad + static_cast<float>(i) * (kCardHeight + kCardGap) - m_scrollY;
        const Rectangle cardRect = {
            listArea.x + kListInnerPad,
            cardY,
            listArea.width - kListInnerPad * 2.0f,
            static_cast<float>(kCardHeight)
        };
        if (cardRect.y + cardRect.height < listArea.y || cardRect.y > listArea.y + listArea.height) {
            continue;
        }
        const bool unlocked = IsUnlocked(tech->type);
        DrawRectangleRec(cardRect, unlocked ? Color{28, 46, 36, 255} : Color{32, 37, 46, 255});
        DrawRectangleLinesEx(cardRect, 1.0f, unlocked ? Color{70, 175, 110, 255} : Color{62, 71, 88, 255});

        char titleBuf[160];
        std::snprintf(titleBuf, sizeof(titleBuf), "%s  (%.0fs)", tech->name.c_str(), tech->researchTime);
        DrawText(titleBuf, static_cast<int>(cardRect.x + 12.0f), static_cast<int>(cardRect.y + 8.0f), 18, RAYWHITE);

        DrawText(
            tech->description.c_str(),
            static_cast<int>(cardRect.x + 12.0f),
            static_cast<int>(cardRect.y + 30.0f),
            13,
            Color{185, 194, 210, 255}
        );

        const std::string costStr = FormatCost(tech->cost);
        DrawText(
            costStr.c_str(),
            static_cast<int>(cardRect.x + 12.0f),
            static_cast<int>(cardRect.y + 50.0f),
            13,
            Color{235, 200, 110, 255}
        );

        const Rectangle buyBtn = {
            cardRect.x + cardRect.width - 176.0f,
            cardRect.y + (cardRect.height - 34.0f) * 0.5f,
            162.0f,
            34.0f
        };

        bool prereqOk = true;
        if (m_tree) {
            const char* id = ToTechId(tech->type);
            if (id[0] != '\0' && !unlocked && !m_tree->canUnlock(id)) {
                prereqOk = false;
            }
        }

        const bool hoverBuy = CheckCollisionPointRec(mouse, buyBtn);
        const char* btnLabel = "Rechercher";
        Color btnColor = hoverBuy ? Color{75, 130, 205, 255} : Color{52, 92, 152, 255};
        if (unlocked) {
            btnLabel = "Debloquee";
            btnColor = Color{55, 120, 80, 255};
        } else if (!prereqOk) {
            btnLabel = "Prerequis requis";
            btnColor = Color{68, 54, 58, 255};
        }

        DrawRectangleRec(buyBtn, btnColor);
        DrawRectangleLinesEx(buyBtn, 1.0f, LIGHTGRAY);
        DrawText(btnLabel, static_cast<int>(buyBtn.x + 12.0f), static_cast<int>(buyBtn.y + 9.0f), 14, RAYWHITE);
    }

    EndScissorMode();
}