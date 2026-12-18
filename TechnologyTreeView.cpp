//
// Created by pmboulnois on 19/11/2026.
//
#include "TechnologyTreeView.h"
#include "FactionTechResolver.h"
#include "technologyTree.h"
#include "technologyTree.Elfe.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <string>
#include <utility>
#include <vector>

namespace {
constexpr float kMinZoom = 0.45f;
constexpr float kMaxZoom = 2.4f;
constexpr float kDefaultZoom = 0.72f;
constexpr float kNodeRadius = 30.5f;
constexpr float kRootRadius = 40.5f;
constexpr float kColumnSpacing = 136.0f;
constexpr float kRowSpacing = 174.0f;
constexpr float kStartX = 72.0f;
constexpr float kFirstRowY = 240.0f;
constexpr int kNodesPerRow = 12;

const char* ToTreeId(TechnologyType type) {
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

std::string ResolveIconPathById(const std::string& techId) {
    if (techId.empty()) {
        return "";
    }
    const std::string relName = "assets/tech_icons/" + techId + ".png";
    const std::array<std::string, 4> candidates = {{
        relName,
        "../" + relName,
        "../../" + relName,
        "../../../" + relName
    }};
    for (const auto& candidate : candidates) {
        if (FileExists(candidate.c_str())) {
            return candidate;
        }
    }
    return "";
}

std::string ResolveIconPath(const char* techId) {
    if (!techId || techId[0] == '\0') {
        return "";
    }
    return ResolveIconPathById(techId);
}

std::pair<std::string, std::string> SplitTitleTwoLines(const std::string& title) {
    if (title.size() <= 13) {
        return {title, ""};
    }
    const size_t mid = title.size() / 2;
    size_t bestSplit = std::string::npos;
    size_t bestDist = title.size();
    for (size_t i = 0; i < title.size(); ++i) {
        if (title[i] == ' ') {
            const size_t dist = (i > mid) ? (i - mid) : (mid - i);
            if (dist < bestDist) {
                bestDist = dist;
                bestSplit = i;
            }
        }
    }
    if (bestSplit == std::string::npos || bestSplit == 0 || bestSplit + 1 >= title.size()) {
        return {title, ""};
    }
    std::string line1 = title.substr(0, bestSplit);
    std::string line2 = title.substr(bestSplit + 1);
    return {line1, line2};
}

std::vector<std::string> WrapTextToLines(const std::string& text, int fontSize, float maxWidth) {
    std::vector<std::string> lines;
    if (text.empty() || maxWidth <= 10.0f) {
        return lines;
    }
    std::string current;
    size_t i = 0;
    while (i < text.size()) {
        if (text[i] == '\n') {
            lines.push_back(current);
            current.clear();
            ++i;
            continue;
        }
        size_t nextSpace = text.find(' ', i);
        std::string word = (nextSpace == std::string::npos)
            ? text.substr(i)
            : text.substr(i, nextSpace - i);
        std::string candidate = current.empty() ? word : (current + " " + word);
        if (MeasureText(candidate.c_str(), fontSize) <= static_cast<int>(maxWidth)) {
            current = std::move(candidate);
        } else {
            if (!current.empty()) {
                lines.push_back(current);
            }
            current = std::move(word);
        }
        if (nextSpace == std::string::npos) {
            break;
        }
        i = nextSpace + 1;
    }
    if (!current.empty()) {
        lines.push_back(current);
    }
    return lines;
}

void DrawSoftMistBand(float centerX, float y, float width, Color baseColor) {
    DrawRectangleGradientEx(
        Rectangle{centerX - width * 0.5f, y - 52.0f, width, 104.0f},
        ColorAlpha(baseColor, 0.02f),
        ColorAlpha(baseColor, 0.12f),
        ColorAlpha(baseColor, 0.12f),
        ColorAlpha(baseColor, 0.02f)
    );
    DrawRectangleGradientV(
        static_cast<int>(centerX - width * 0.5f),
        static_cast<int>(y - 62.0f),
        static_cast<int>(width),
        26,
        ColorAlpha(baseColor, 0.0f),
        ColorAlpha(baseColor, 0.08f)
    );
    DrawRectangleGradientV(
        static_cast<int>(centerX - width * 0.5f),
        static_cast<int>(y + 36.0f),
        static_cast<int>(width),
        26,
        ColorAlpha(baseColor, 0.08f),
        ColorAlpha(baseColor, 0.0f)
    );
}

void DrawHorizontalArrowLink(Vector2 start, Vector2 end, Color color, float thickness) {
    if (end.x <= start.x) {
        return;
    }
    DrawLineEx(start, end, thickness, color);
    const float midX = (start.x + end.x) * 0.5f;
    const float midY = start.y;
    const float arrowHalfW = 5.5f;
    const float arrowHalfH = 4.2f;
    const Vector2 tip{midX + arrowHalfW, midY};
    const Vector2 topWing{midX - arrowHalfW * 0.6f, midY - arrowHalfH};
    const Vector2 bottomWing{midX - arrowHalfW * 0.6f, midY + arrowHalfH};
    DrawTriangle(bottomWing, topWing, tip, color);
}

void DrawDownArrowHead(Vector2 tip, Color color) {
    const Vector2 left{tip.x - 4.8f, tip.y - 7.5f};
    const Vector2 right{tip.x + 4.8f, tip.y - 7.5f};
    DrawTriangle(left, right, tip, color);
}

void DrawRightAngleElbow(Vector2 corner, Color color, float thickness) {
    DrawCircleV(corner, thickness * 0.62f, color);
}

void DrawPrimitiveRootNode(Vector2 center, float radius) {
    DrawCircleV(center, radius + 18.0f, Color{156, 64, 232, 38});
    DrawCircleV(center, radius + 9.0f, Color{176, 86, 245, 78});
    DrawCircleV(center, radius, Color{42, 27, 62, 255});
    DrawCircleLines(static_cast<int>(center.x), static_cast<int>(center.y), radius, Color{204, 146, 255, 255});
    DrawCircleLines(static_cast<int>(center.x), static_cast<int>(center.y), radius - 3.0f, Color{142, 76, 214, 190});
    DrawLineEx({center.x - 13.0f, center.y + 13.0f}, {center.x + 13.0f, center.y + 7.0f}, 3.5f, Color{122, 74, 42, 255});
    DrawLineEx({center.x + 13.0f, center.y + 13.0f}, {center.x - 13.0f, center.y + 7.0f}, 3.5f, Color{102, 60, 34, 255});
    DrawCircleV({center.x, center.y + 2.0f}, 11.5f, Color{255, 128, 32, 150});
    DrawTriangle(
        {center.x - 11.0f, center.y + 7.0f},
        {center.x + 11.0f, center.y + 7.0f},
        {center.x, center.y - 16.0f},
        Color{255, 145, 36, 255}
    );
    DrawTriangle(
        {center.x - 6.5f, center.y + 7.0f},
        {center.x + 6.5f, center.y + 7.0f},
        {center.x, center.y - 9.0f},
        Color{255, 224, 96, 255}
    );
    const float scrollW = 34.0f;
    const float scrollH = 42.0f;
    const float scrollX = center.x - radius - scrollW - 8.0f;
    const float scrollY = center.y - scrollH * 0.5f;
    DrawRectangleRounded({scrollX, scrollY, scrollW, scrollH}, 0.18f, 6, Color{216, 192, 146, 255});
    DrawRectangleRoundedLines({scrollX, scrollY, scrollW, scrollH}, 0.18f, 6, Color{112, 82, 46, 255});
    DrawCircleV({scrollX + scrollW * 0.5f, scrollY}, 4.0f, Color{196, 168, 118, 255});
    DrawCircleV({scrollX + scrollW * 0.5f, scrollY + scrollH}, 4.0f, Color{196, 168, 118, 255});
    DrawLineEx({scrollX + 7.0f, scrollY + 11.0f}, {scrollX + scrollW - 7.0f, scrollY + 11.0f}, 2.0f, Color{125, 92, 54, 220});
    DrawLineEx({scrollX + 7.0f, scrollY + 18.0f}, {scrollX + scrollW - 9.0f, scrollY + 18.0f}, 2.0f, Color{125, 92, 54, 220});
    DrawLineEx({scrollX + 7.0f, scrollY + 25.0f}, {scrollX + scrollW - 11.0f, scrollY + 25.0f}, 2.0f, Color{125, 92, 54, 220});
    DrawLineEx({scrollX + 7.0f, scrollY + 32.0f}, {scrollX + scrollW - 8.0f, scrollY + 32.0f}, 2.0f, Color{125, 92, 54, 220});
    const char* rootLabel = "Organisation primitive";
    const float labelX = center.x + radius + 16.0f;
    const float labelY = center.y - 10.0f;
    DrawText(rootLabel, static_cast<int>(labelX + 1.5f), static_cast<int>(labelY + 1.5f), 20, BLACK);
    DrawText(rootLabel, static_cast<int>(labelX), static_cast<int>(labelY), 20, RAYWHITE);
}

void DrawCraftedNodeFrame(
    Vector2 center,
    float radius,
    Color classColor,
    Color fillColor,
    Color borderColor,
    float alpha,
    bool isHovered,
    bool isSelected,
    TechNodeVisualState state
) {
    const float outerHaloBoost = (state == TechNodeVisualState::UNLOCKED) ? 1.35f :
                               (state == TechNodeVisualState::AVAILABLE || state == TechNodeVisualState::IN_PROGRESS) ? 1.15f : 0.75f;
    const float hoverBoost = isHovered ? 1.65f : 1.0f;
    DrawCircleV(
        center,
        radius + (isHovered ? 13.0f : 9.0f),
        ColorAlpha(classColor, std::clamp(0.11f * outerHaloBoost * hoverBoost * alpha, 0.0f, 0.42f))
    );
    DrawCircleV(
        center,
        radius + (isHovered ? 7.5f : 5.0f),
        ColorAlpha(classColor, std::clamp(0.20f * outerHaloBoost * hoverBoost * alpha, 0.0f, 0.55f))
    );

    if (isSelected) {
        DrawRing(center, radius + 5.5f, radius + 8.5f, 0.0f, 360.0f, 48, Color{250, 214, 112, 245});
    }
    DrawCircleV(center, radius, ColorAlpha(fillColor, alpha));
    const Color outerBorder = ColorAlpha(borderColor, alpha);
    const Color innerTrim = ColorAlpha(
        (state == TechNodeVisualState::UNLOCKED) ? WHITE : classColor,
        alpha * 0.45f
    );
    DrawRing(center, radius - 2.6f, radius + 0.6f, 0.0f, 360.0f, 40, outerBorder);
    DrawRing(center, radius - 5.2f, radius - 3.8f, 0.0f, 360.0f, 40, innerTrim);
    const float notchR = radius - 1.0f;
    const std::array<Vector2, 4> notches = {{
        Vector2{center.x, center.y - notchR},
        Vector2{center.x + notchR, center.y},
        Vector2{center.x, center.y + notchR},
        Vector2{center.x - notchR, center.y}
    }};
    for (const auto& pt : notches) {
        DrawCircleV(pt, 2.0f, ColorAlpha(outerBorder, std::min(1.0f, alpha * 1.1f)));
    }
}

void DrawNodeTitleTwoLines(Vector2 nodeCenter, float nodeRadius, const std::string& name, float alpha) {
    const auto [line1, line2] = SplitTitleTwoLines(name);
    constexpr int kFontSize = 12;
    const Color fg = ColorAlpha(RAYWHITE, alpha);
    const Color shadow = ColorAlpha(BLACK, alpha * 0.85f);
    if (line2.empty()) {
        const int w1 = MeasureText(line1.c_str(), kFontSize);
        const int x1 = static_cast<int>(nodeCenter.x - w1 * 0.5f);
        const int y1 = static_cast<int>(nodeCenter.y - nodeRadius - 20.0f);
        DrawText(line1.c_str(), x1 + 1, y1 + 1, kFontSize, shadow);
        DrawText(line1.c_str(), x1, y1, kFontSize, fg);
    } else {
        const int w1 = MeasureText(line1.c_str(), kFontSize);
        const int w2 = MeasureText(line2.c_str(), kFontSize);
        const int x1 = static_cast<int>(nodeCenter.x - w1 * 0.5f);
        const int x2 = static_cast<int>(nodeCenter.x - w2 * 0.5f);
        const int y1 = static_cast<int>(nodeCenter.y - nodeRadius - 33.0f);
        const int y2 = static_cast<int>(nodeCenter.y - nodeRadius - 19.0f);
        DrawText(line1.c_str(), x1 + 1, y1 + 1, kFontSize, shadow);
        DrawText(line1.c_str(), x1, y1, kFontSize, fg);
        DrawText(line2.c_str(), x2 + 1, y2 + 1, kFontSize, shadow);
        DrawText(line2.c_str(), x2, y2, kFontSize, fg);
    }
}

float GetLinkAlphaForStates(TechNodeVisualState fromState, TechNodeVisualState toState) {
    if (fromState == TechNodeVisualState::UNLOCKED && toState == TechNodeVisualState::UNLOCKED) {
        return 0.95f;
    }
    if (fromState == TechNodeVisualState::UNLOCKED &&
        (toState == TechNodeVisualState::AVAILABLE || toState == TechNodeVisualState::IN_PROGRESS)) {
        return 0.88f;
    }
    if (toState == TechNodeVisualState::AVAILABLE || toState == TechNodeVisualState::IN_PROGRESS) {
        return 0.72f;
    }
    return 0.45f;
}

bool IsPointInsideRect(Vector2 pt, Rectangle rect) {
    return pt.x >= rect.x && pt.x <= rect.x + rect.width &&
           pt.y >= rect.y && pt.y <= rect.y + rect.height;
}

uint32_t HashElfTechId(const std::string& id) {
    uint32_t hash = 2166136261u;
    for (unsigned char c : id) {
        hash ^= static_cast<uint32_t>(c);
        hash *= 16777619u;
    }
    return 0x80000000u | (hash & 0x7FFFFFFFu);
}
} // namespace
TechnologyTreeView::NodeLayout::NodeLayout(
    TechnologyType techType,
    TechnologyClass technology_class,
    int col,
    Vector2 pos,
    float k_node_radius
)
    : type(techType),
      elfTechId(),
      classIndex(static_cast<int>(technology_class)),
      columnIndex(col),
      center(pos),
      radius(k_node_radius),
      techClass(technology_class) {}

TechnologyTreeView::TechnologyTreeView(int screenWidth, int screenHeight, const TechnologyTree* tree)
    : m_screenWidth(screenWidth),
      m_screenHeight(screenHeight),
      m_visible(true),
      m_tree(tree),
      m_resolver(nullptr),
      m_panOffset{0.0f, 0.0f},
      m_zoom(kDefaultZoom),
      m_isPanning(false),
      m_lastPanMouse{0.0f, 0.0f},
      m_selectedNode(TechnologyType::COUNT),
      m_selectedElfNode(),
      m_activeResearch(TechnologyType::COUNT),
      m_activeElfResearch(),
      m_researchProgress(0.0f),
      m_rootCenter{kStartX + 5.5f * kColumnSpacing, 78.0f},
      m_rootRadius(kRootRadius) {
    LoadIcons();
    BuildLayouts();
}

TechnologyTreeView::~TechnologyTreeView() {
    UnloadIcons();
}
void TechnologyTreeView::SetFactionResolver(const FactionTechResolver* resolver) {
    m_resolver = resolver;
    ClearSelection();
    ClearActiveResearch();
    BuildLayouts();
}

bool TechnologyTreeView::IsElfMode() const {
    return m_resolver != nullptr && m_resolver->IsElf();
}

void TechnologyTreeView::ClearSelection() {
    m_selectedNode = TechnologyType::COUNT;
    m_selectedElfNode.clear();
}

void TechnologyTreeView::SetSelectedElfNode(const std::string& techId) {
    m_selectedElfNode = techId;
    m_selectedNode = TechnologyType::COUNT;
}

void TechnologyTreeView::SetActiveElfResearch(const std::string& techId, float progress01) {
    m_activeElfResearch = techId;
    m_activeResearch = TechnologyType::COUNT;
    m_researchProgress = std::clamp(progress01, 0.0f, 1.0f);
}

void TechnologyTreeView::LoadIcons() {
    UnloadIcons();
    for (const auto& info : TechnologyDatabase::GetAllTechnologies()) {
        const char* id = ToTreeId(info.type);
        const std::string resolvedPath = ResolveIconPath(id);
        if (resolvedPath.empty()) {
            continue;
        }
        Texture2D tex = LoadTexture(resolvedPath.c_str());
        if (tex.id != 0 && tex.width > 0 && tex.height > 0) {
            SetTextureFilter(tex, TEXTURE_FILTER_BILINEAR);
            m_icons[static_cast<int>(info.type)] = tex;
        }
    }
    for (const auto& elfInfo : ElfTechnologyDatabase::GetAllTechnologies()) {
        const std::string resolvedPath = ResolveIconPathById(elfInfo.id);
        if (resolvedPath.empty()) {
            continue;
        }
        Texture2D tex = LoadTexture(resolvedPath.c_str());
        if (tex.id != 0 && tex.width > 0 && tex.height > 0) {
            SetTextureFilter(tex, TEXTURE_FILTER_BILINEAR);
            m_icons[static_cast<int>(HashElfTechId(elfInfo.id))] = tex;
        }
    }
}

void TechnologyTreeView::UnloadIcons() {
    for (auto& [key, tex] : m_icons) {
        if (tex.id != 0) {
            UnloadTexture(tex);
        }
    }
    m_icons.clear();
}

void TechnologyTreeView::DrawNodeIcon(
    TechnologyType type,
    Vector2 center,
    float radius,
    Color accent,
    float alpha
) const {
    const auto it = m_icons.find(static_cast<int>(type));
    if (it != m_icons.end() && it->second.id != 0 && it->second.width > 0 && it->second.height > 0) {
        const Texture2D& tex = it->second;
        const float targetSize = radius * 1.18f;
        const float scale = std::min(
            targetSize / static_cast<float>(tex.width),
            targetSize / static_cast<float>(tex.height)
        );
        const float drawW = static_cast<float>(tex.width) * scale;
        const float drawH = static_cast<float>(tex.height) * scale;
        const Rectangle src{0.0f, 0.0f, static_cast<float>(tex.width), static_cast<float>(tex.height)};
        const Rectangle dst{
            center.x - drawW * 0.5f,
            center.y - drawH * 0.5f,
            drawW,
            drawH
        };
        DrawTexturePro(tex, src, dst, Vector2{0.0f, 0.0f}, 0.0f, ColorAlpha(RAYWHITE, alpha));
        return;
    }
    DrawFallbackNodeSymbol(type, center, accent, alpha);
}

void TechnologyTreeView::DrawNodeIcon(
    const NodeLayout& node,
    Vector2 center,
    float radius,
    Color accent,
    float alpha
) const {
    if (IsElfMode() && !node.elfTechId.empty()) {
        const auto it = m_icons.find(static_cast<int>(HashElfTechId(node.elfTechId)));
        if (it != m_icons.end() && it->second.id != 0 && it->second.width > 0 && it->second.height > 0) {
            const Texture2D& tex = it->second;
            const float targetSize = radius * 1.18f;
            const float scale = std::min(
                targetSize / static_cast<float>(tex.width),
                targetSize / static_cast<float>(tex.height)
            );
            const float drawW = static_cast<float>(tex.width) * scale;
            const float drawH = static_cast<float>(tex.height) * scale;
            const Rectangle src{0.0f, 0.0f, static_cast<float>(tex.width), static_cast<float>(tex.height)};
            const Rectangle dst{
                center.x - drawW * 0.5f,
                center.y - drawH * 0.5f,
                drawW,
                drawH
            };
            DrawTexturePro(tex, src, dst, Vector2{0.0f, 0.0f}, 0.0f, ColorAlpha(RAYWHITE, alpha));
            return;
        }
        DrawFallbackNodeSymbol(node, center, accent, alpha);
        return;
    }
    DrawNodeIcon(node.type, center, radius, accent, alpha);
}

void TechnologyTreeView::DrawFallbackNodeSymbol(
    TechnologyType type,
    Vector2 center,
    Color accent,
    float alpha
) const {
    const Color fg = ColorAlpha(RAYWHITE, alpha);
    const Color ac = ColorAlpha(accent, alpha);
    const Color wood = ColorAlpha(Color{156, 102, 56, 255}, alpha);
    const Color parchment = ColorAlpha(Color{224, 198, 148, 255}, alpha);
    switch (type) {
        case TechnologyType::EXTRACTION_SURFACE:
        case TechnologyType::OUTILS_ACIER_TREMPE: {
            DrawLineEx({center.x - 11.0f, center.y + 11.0f}, {center.x + 8.0f, center.y - 8.0f}, 3.0f, wood);
            DrawLineEx({center.x - 3.0f, center.y - 12.0f}, {center.x + 12.0f, center.y + 3.0f}, 3.2f, fg);
            DrawTriangle(
                {center.x - 4.0f, center.y - 13.0f},
                {center.x + 4.0f, center.y - 11.0f},
                {center.x - 1.0f, center.y - 5.0f},
                ac
            );
            break;
        }
        case TechnologyType::SYLVICULTURE_OPTIMISEE: {
            DrawLineEx({center.x - 10.0f, center.y + 12.0f}, {center.x + 8.0f, center.y - 8.0f}, 3.0f, wood);
            DrawTriangle(
                {center.x + 2.0f, center.y - 12.0f},
                {center.x + 13.0f, center.y - 9.0f},
                {center.x + 8.0f, center.y + 1.0f},
                ac
            );
            DrawLineEx({center.x + 2.0f, center.y - 12.0f}, {center.x + 8.0f, center.y + 1.0f}, 2.0f, fg);
            break;
        }
        case TechnologyType::CARRIERES_OUTILLEES:
        case TechnologyType::ARCHITECTURE_RENFORCEE:
        case TechnologyType::RENFORCEMENT_STRUCTUREL: {
            DrawRectangleLines(static_cast<int>(center.x - 12.0f), static_cast<int>(center.y - 1.0f), 11, 11, fg);
            DrawRectangleLines(static_cast<int>(center.x + 1.0f), static_cast<int>(center.y - 1.0f), 11, 11, fg);
            DrawRectangleLines(static_cast<int>(center.x - 6.0f), static_cast<int>(center.y - 13.0f), 12, 11, ac);
            break;
        }
        case TechnologyType::COMMERCANTS_ITINERANTS:
        case TechnologyType::CARTOGRAPHIE_COMMERCIALE:
        case TechnologyType::LOGISTIQUE_MILITAIRE: {
            DrawRectangleRounded({center.x - 11.0f, center.y - 8.0f, 22.0f, 14.0f}, 0.25f, 4, ColorAlpha(ac, 0.45f));
            DrawRectangleRoundedLines({center.x - 11.0f, center.y - 8.0f, 22.0f, 14.0f}, 0.25f, 4, fg);
            DrawCircle(static_cast<int>(center.x - 6.5f), static_cast<int>(center.y + 10.0f), 3.6f, fg);
            DrawCircle(static_cast<int>(center.x + 6.5f), static_cast<int>(center.y + 10.0f), 3.6f, fg);
            break;
        }
        case TechnologyType::RATIONNEMENT_TACTIQUE:
        case TechnologyType::OPTIMISATION_RECOLTES: {
            DrawCircleV({center.x, center.y + 2.0f}, 9.5f, ColorAlpha(parchment, 0.75f * alpha));
            DrawCircleLines(static_cast<int>(center.x), static_cast<int>(center.y + 2.0f), 9.5f, fg);
            DrawRectangle(static_cast<int>(center.x - 5.0f), static_cast<int>(center.y - 10.0f), 10, 4, ac);
            break;
        }
        case TechnologyType::FOURNEAUX_AMELIORES:
        case TechnologyType::POUDRE_NOIRE_EXPLOSIVE:
        case TechnologyType::GRAISSES_INFLAMMABLES: {
            DrawCircleV({center.x, center.y + 3.0f}, 9.5f, ColorAlpha(ac, 0.45f));
            DrawTriangle(
                {center.x - 8.0f, center.y + 5.0f},
                {center.x + 8.0f, center.y + 5.0f},
                {center.x, center.y - 13.0f},
                ColorAlpha(GOLD, alpha)
            );
            DrawTriangle(
                {center.x - 4.0f, center.y + 5.0f},
                {center.x + 4.0f, center.y + 5.0f},
                {center.x, center.y - 5.0f},
                ac
            );
            break;
        }
        case TechnologyType::STANDARDISATION_MONNAIES:
        case TechnologyType::MAITRISE_OR_ALCHIMIQUE: {
            DrawCircle(static_cast<int>(center.x - 4.5f), static_cast<int>(center.y + 2.5f), 7.2f, ColorAlpha(GOLD, 0.7f * alpha));
            DrawCircle(static_cast<int>(center.x + 4.5f), static_cast<int>(center.y - 2.5f), 7.2f, ColorAlpha(GOLD, 0.9f * alpha));
            DrawCircleLines(static_cast<int>(center.x + 4.5f), static_cast<int>(center.y - 2.5f), 7.2f, fg);
            break;
        }
        case TechnologyType::POINTES_FLECHES_DURCIES:
        case TechnologyType::BALISTIQUE_AVANCEE: {
            DrawLineEx({center.x - 11.0f, center.y + 9.0f}, {center.x + 10.0f, center.y - 9.0f}, 2.8f, fg);
            DrawTriangle(
                {center.x + 12.0f, center.y - 11.0f},
                {center.x + 2.5f, center.y - 10.5f},
                {center.x + 8.5f, center.y - 1.5f},
                ac
            );
            break;
        }
        case TechnologyType::BRISE_BOUCLIERS:
        case TechnologyType::AFFUTAGE_LAMES:
        case TechnologyType::FONDERIE_PRECISION: {
            DrawLineEx({center.x - 10.5f, center.y - 10.5f}, {center.x + 10.5f, center.y + 10.5f}, 3.0f, fg);
            DrawLineEx({center.x + 10.5f, center.y - 10.5f}, {center.x - 10.5f, center.y + 10.5f}, 3.0f, ac);
            break;
        }
        case TechnologyType::FANIONS_RALLIEMENT:
        case TechnologyType::GUET_BASE:
        case TechnologyType::ENTRAINEMENT_VETERANS:
        case TechnologyType::TACTIQUES_EMBUSCADE: {
            DrawLineEx({center.x - 7.5f, center.y - 12.0f}, {center.x - 7.5f, center.y + 12.0f}, 3.0f, fg);
            DrawRectangle(static_cast<int>(center.x - 5.5f), static_cast<int>(center.y - 11.0f), 15, 10, ColorAlpha(ac, 0.85f));
            break;
        }
        case TechnologyType::HERISSONS_ANTI_CAVALERIE:
        case TechnologyType::GONDS_RENFORCES:
        case TechnologyType::EGOUTS_FORTIFIES:
        case TechnologyType::ECLAIREURS_REMPARTS:
        case TechnologyType::RESEAU_COMMUNICATION:
        case TechnologyType::ALCHIMIE_FER:
        case TechnologyType::CITADELLE_IMPENETRABLE:
        default: {
            DrawCircleV(center, 10.5f, ColorAlpha(ac, 0.35f));
            DrawCircleLines(static_cast<int>(center.x), static_cast<int>(center.y), 10.5f, fg);
            DrawLineEx({center.x, center.y - 7.5f}, {center.x, center.y + 7.5f}, 2.2f, ac);
            DrawLineEx({center.x - 7.5f, center.y}, {center.x + 7.5f, center.y}, 2.2f, ac);
            break;
        }
        case TechnologyType::MAITRISE_ARCANIQUE:
        case TechnologyType::BOUCLIER_ENERGETIQUE_REACTIF:
        case TechnologyType::CHAMP_STASE_DEFENSIF: {
            const Vector2 top{center.x, center.y - 13.0f};
            const Vector2 right{center.x + 10.5f, center.y};
            const Vector2 bottom{center.x, center.y + 13.0f};
            const Vector2 left{center.x - 10.5f, center.y};
            DrawTriangle(top, left, center, ColorAlpha(VIOLET, 0.85f * alpha));
            DrawTriangle(top, center, right, ColorAlpha(SKYBLUE, 0.85f * alpha));
            DrawTriangle(bottom, right, center, ColorAlpha(ac, 0.85f * alpha));
            DrawTriangle(bottom, center, left, ColorAlpha(fg, 0.55f * alpha));
            break;
        }
    }
}

void TechnologyTreeView::DrawFallbackNodeSymbol(
    const NodeLayout& node,
    Vector2 center,
    Color accent,
    float alpha
) const {
    if (IsElfMode()) {
        const Color fg = ColorAlpha(RAYWHITE, alpha);
        const Color ac = ColorAlpha(accent, alpha);
        if (node.classIndex == 0) {
            DrawTriangle(
                {center.x, center.y - 12.0f},
                {center.x - 10.0f, center.y + 7.0f},
                {center.x + 10.0f, center.y + 7.0f},
                ac
            );
            DrawLineEx({center.x, center.y - 6.0f}, {center.x, center.y + 12.0f}, 2.4f, fg);
        } else if (node.classIndex == 1) {
            DrawLineEx({center.x - 11.0f, center.y + 9.0f}, {center.x + 10.0f, center.y - 9.0f}, 2.8f, fg);
            DrawTriangle(
                {center.x + 12.0f, center.y - 11.0f},
                {center.x + 2.5f, center.y - 10.5f},
                {center.x + 8.5f, center.y - 1.5f},
                ac
            );
        } else {
            const Vector2 top{center.x, center.y - 12.0f};
            const Vector2 right{center.x + 10.0f, center.y};
            const Vector2 bottom{center.x, center.y + 12.0f};
            const Vector2 left{center.x - 10.0f, center.y};
            DrawTriangle(top, left, center, ColorAlpha(ac, 0.85f));
            DrawTriangle(top, center, right, ColorAlpha(fg, 0.75f));
            DrawTriangle(bottom, right, center, ColorAlpha(ac, 0.65f));
            DrawTriangle(bottom, center, left, ColorAlpha(fg, 0.55f));
        }
        return;
    }
    DrawFallbackNodeSymbol(node.type, center, accent, alpha);
}

TechNodeVisualState TechnologyTreeView::GetNodeState(TechnologyType type) const {
    if (m_activeResearch == type) {
        return TechNodeVisualState::IN_PROGRESS;
    }
    const char* id = ToTreeId(type);
    if (id[0] != '\0') {
        if (m_resolver && !m_resolver->IsElf()) {
            if (m_resolver->IsUnlocked(id)) {
                return TechNodeVisualState::UNLOCKED;
            }
            if (m_resolver->CanUnlock(id)) {
                return TechNodeVisualState::AVAILABLE;
            }
        } else if (m_tree) {
            if (m_tree->isUnlocked(id)) {
                return TechNodeVisualState::UNLOCKED;
            }
            if (m_tree->canUnlock(id)) {
                return TechNodeVisualState::AVAILABLE;
            }
        }
    }
    return TechNodeVisualState::LOCKED;
}

TechNodeVisualState TechnologyTreeView::GetNodeState(const NodeLayout& node) const {
    if (IsElfMode()) {
        if (node.elfTechId.empty()) {
            return TechNodeVisualState::LOCKED;
        }
        if (m_activeElfResearch == node.elfTechId) {
            return TechNodeVisualState::IN_PROGRESS;
        }
        if (m_resolver) {
            if (m_resolver->IsUnlocked(node.elfTechId)) {
                return TechNodeVisualState::UNLOCKED;
            }
            if (m_resolver->CanUnlock(node.elfTechId)) {
                return TechNodeVisualState::AVAILABLE;
            }
        }
        return TechNodeVisualState::LOCKED;
    }
    return GetNodeState(node.type);
}

Color TechnologyTreeView::GetClassColor(int classIndex) const {
    switch (classIndex) {
        case 0:
            return Color{62, 184, 108, 255};
        case 1:
            return Color{208, 72, 72, 255};
        case 2:
        default:
            return Color{72, 138, 224, 255};
    }
}

Color TechnologyTreeView::GetClassColor(TechnologyClass techClass) const {
    return GetClassColor(static_cast<int>(techClass));
}

Vector2 TechnologyTreeView::ScreenToWorld(Vector2 screenPos) const {
    return Vector2{
        (screenPos.x - m_panOffset.x) / m_zoom,
        (screenPos.y - m_panOffset.y) / m_zoom
    };
}

Vector2 TechnologyTreeView::WorldToScreen(Vector2 worldPos) const {
    return Vector2{
        worldPos.x * m_zoom + m_panOffset.x,
        worldPos.y * m_zoom + m_panOffset.y
    };
}

void TechnologyTreeView::Resize(int screenWidth, int screenHeight) {
    m_screenWidth = screenWidth;
    m_screenHeight = screenHeight;
}

void TechnologyTreeView::ResetView() {
    m_panOffset = Vector2{0.0f, 0.0f};
    m_zoom = kDefaultZoom;
}

void TechnologyTreeView::SetSelectedNode(TechnologyType type) {
    m_selectedNode = type;
    m_selectedElfNode.clear();
}

void TechnologyTreeView::SetActiveResearch(TechnologyType type, float progress01) {
    m_activeResearch = type;
    m_activeElfResearch.clear();
    m_researchProgress = std::clamp(progress01, 0.0f, 1.0f);
}

void TechnologyTreeView::ClearActiveResearch() {
    m_activeResearch = TechnologyType::COUNT;
    m_activeElfResearch.clear();
    m_researchProgress = 0.0f;
}
void TechnologyTreeView::BuildLayouts() {
    m_nodes.clear();
    m_nodes.reserve(36);
    const std::array<std::pair<int, TechnologyClass>, 3> rows = {{
        {0, TechnologyClass::GREEN_ECONOMY},
        {1, TechnologyClass::RED_OFFENSE},
        {2, TechnologyClass::BLUE_DEFENSE}
    }};
    if (IsElfMode()) {
        for (const auto& [rowIdx, fallbackClass] : rows) {
            int col = 0;
            const float y = kFirstRowY + static_cast<float>(rowIdx) * kRowSpacing;
            for (const auto& elfInfo : ElfTechnologyDatabase::GetAllTechnologies()) {
                if (elfInfo.classIndex != rowIdx || col >= kNodesPerRow) {
                    continue;
                }
                const float x = kStartX + static_cast<float>(col) * kColumnSpacing;
                NodeLayout layout{
                    TechnologyType::COUNT,
                    fallbackClass,
                    col,
                    Vector2{x, y},
                    kNodeRadius
                };
                layout.elfTechId = elfInfo.id;
                layout.classIndex = elfInfo.classIndex;
                m_nodes.push_back(std::move(layout));
                ++col;
            }
        }
        return;
    }
    for (const auto& [rowIdx, techClass] : rows) {
        int col = 0;
        const float y = kFirstRowY + static_cast<float>(rowIdx) * kRowSpacing;
        for (const auto& info : TechnologyDatabase::GetAllTechnologies()) {
            if (info.techClass != techClass || col >= kNodesPerRow) {
                continue;
            }
            const float x = kStartX + static_cast<float>(col) * kColumnSpacing;
            m_nodes.push_back(NodeLayout{
                info.type,
                techClass,
                col,
                Vector2{x, y},
                kNodeRadius
            });
            ++col;
        }
    }
}
Rectangle TechnologyTreeView::GetActionPanelRect() const {
    constexpr float kPanelW = 440.0f;
    constexpr float kPanelH = 172.0f;
    const float x = std::max(18.0f, static_cast<float>(m_screenWidth) - kPanelW - 20.0f);
    const float y = std::max(18.0f, static_cast<float>(m_screenHeight) - kPanelH - 44.0f);
    return Rectangle{x, y, kPanelW, kPanelH};
}
Rectangle TechnologyTreeView::GetActionButtonRect(Rectangle panelRect) const {
    constexpr float kBtnW = 195.0f;
    constexpr float kBtnH = 34.0f;
    return Rectangle{
        panelRect.x + panelRect.width - kBtnW - 14.0f,
        panelRect.y + panelRect.height - kBtnH - 12.0f,
        kBtnW,
        kBtnH
    };
}
Rectangle TechnologyTreeView::GetCloseButtonRect(Rectangle panelRect) const {
    constexpr float kCloseSize = 24.0f;
    return Rectangle{
        panelRect.x + panelRect.width - kCloseSize - 10.0f,
        panelRect.y + 10.0f,
        kCloseSize,
        kCloseSize
    };
}

TechViewAction TechnologyTreeView::UpdateWithAction(Vector2 mouse, float /*dt*/) {
    if (!m_visible) {
        return TechViewAction{};
    }

    const float wheel = GetMouseWheelMove();
    if (wheel != 0.0f) {
        const Vector2 beforeWorld = ScreenToWorld(mouse);
        m_zoom = std::clamp(m_zoom + wheel * 0.1f, kMinZoom, kMaxZoom);
        const Vector2 afterWorld = ScreenToWorld(mouse);
        m_panOffset.x += (afterWorld.x - beforeWorld.x) * m_zoom;
        m_panOffset.y += (afterWorld.y - beforeWorld.y) * m_zoom;
    }

    const bool panButtonDown = IsMouseButtonDown(MOUSE_BUTTON_RIGHT) || IsMouseButtonDown(MOUSE_BUTTON_MIDDLE);
    if (panButtonDown) {
        if (!m_isPanning) {
            m_isPanning = true;
            m_lastPanMouse = mouse;
        } else {
            m_panOffset.x += mouse.x - m_lastPanMouse.x;
            m_panOffset.y += mouse.y - m_lastPanMouse.y;
            m_lastPanMouse = mouse;
        }
    } else {
        m_isPanning = false;
    }
    const bool elfMode = IsElfMode();
    const bool hasSelection = elfMode
        ? !m_selectedElfNode.empty()
        : (m_selectedNode != TechnologyType::COUNT);
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !m_isPanning) {
        if (hasSelection) {
            const Rectangle panelRect = GetActionPanelRect();
            const Rectangle closeRect = GetCloseButtonRect(panelRect);
            if (IsPointInsideRect(mouse, closeRect)) {
                ClearSelection();
                return TechViewAction{};
            }
            const Rectangle actionRect = GetActionButtonRect(panelRect);
            if (IsPointInsideRect(mouse, actionRect)) {
                TechNodeVisualState state = TechNodeVisualState::LOCKED;
                if (elfMode) {
                    if (m_activeElfResearch == m_selectedElfNode) {
                        state = TechNodeVisualState::IN_PROGRESS;
                    } else if (m_resolver && m_resolver->IsUnlocked(m_selectedElfNode)) {
                        state = TechNodeVisualState::UNLOCKED;
                    } else if (m_resolver && m_resolver->CanUnlock(m_selectedElfNode)) {
                        state = TechNodeVisualState::AVAILABLE;
                    }
                } else {
                    state = GetNodeState(m_selectedNode);
                }
                if (state == TechNodeVisualState::AVAILABLE) {
                    if (elfMode) {
                        return TechViewAction{TechViewActionType::START_RESEARCH, TechnologyType::COUNT, m_selectedElfNode};
                    }
                    return TechViewAction{TechViewActionType::START_RESEARCH, m_selectedNode, ""};
                }
                if (state == TechNodeVisualState::IN_PROGRESS) {
                    if (elfMode) {
                        return TechViewAction{TechViewActionType::CANCEL_RESEARCH, TechnologyType::COUNT, m_selectedElfNode};
                    }
                    return TechViewAction{TechViewActionType::CANCEL_RESEARCH, m_selectedNode, ""};
                }
                return TechViewAction{};
            }

            if (IsPointInsideRect(mouse, panelRect)) {
                return TechViewAction{};
            }
        }

        const Vector2 worldMouse = ScreenToWorld(mouse);
        for (const auto& node : m_nodes) {
            const float dx = worldMouse.x - node.center.x;
            const float dy = worldMouse.y - node.center.y;
            const float distSq = dx * dx + dy * dy;
            if (distSq <= node.radius * node.radius) {
                if (elfMode) {
                    m_selectedElfNode = node.elfTechId;
                    m_selectedNode = TechnologyType::COUNT;
                    return TechViewAction{TechViewActionType::NODE_SELECTED, TechnologyType::COUNT, node.elfTechId};
                }
                m_selectedNode = node.type;
                m_selectedElfNode.clear();
                return TechViewAction{TechViewActionType::NODE_SELECTED, node.type, ""};
            }
        }

        if (hasSelection) {
            ClearSelection();
        }
    }

    return TechViewAction{};
}

TechnologyType TechnologyTreeView::Update(Vector2 mouse, float dt) {
    const TechViewAction action = UpdateWithAction(mouse, dt);
    if (!IsElfMode() &&
        (action.type == TechViewActionType::NODE_SELECTED ||
         action.type == TechViewActionType::START_RESEARCH)) {
        return action.technology;
    }
    return TechnologyType::COUNT;
}

void TechnologyTreeView::DrawAmbientBackground() const {
    DrawRectangleGradientV(
        0, 0, m_screenWidth, m_screenHeight,
        Color{22, 19, 16, 255},
        Color{11, 10, 12, 255}
    );

    Camera2D cam{};
    cam.target = Vector2{0.0f, 0.0f};
    cam.offset = m_panOffset;
    cam.rotation = 0.0f;
    cam.zoom = m_zoom;
    BeginMode2D(cam);

    constexpr int kBlockCols = 22;
    constexpr int kBlockRows = 14;
    constexpr float kBlockW = 104.0f;
    constexpr float kBlockH = 78.0f;
    constexpr float kOriginX = 20.0f;
    constexpr float kOriginY = 12.0f;

    for (int r = 0; r < kBlockRows; ++r) {
        const float rowShift = (r % 2 == 0) ? 0.0f : (kBlockW * 0.5f);
        for (int c = 0; c < kBlockCols; ++c) {
            const uint32_t h = static_cast<uint32_t>(r * 73856093u) ^ static_cast<uint32_t>(c * 19349663u);
            const float x = kOriginX + static_cast<float>(c) * kBlockW + rowShift;
            const float y = kOriginY + static_cast<float>(r) * kBlockH;
            const int toneDelta = static_cast<int>(h % 7u) - 3;
            const Color stoneFill{
                static_cast<unsigned char>(std::clamp(27 + toneDelta, 15, 42)),
                static_cast<unsigned char>(std::clamp(24 + toneDelta, 14, 39)),
                static_cast<unsigned char>(std::clamp(22 + toneDelta, 14, 37)),
                85
            };
            const Color mortarColor{12, 11, 14, 120};
            DrawRectangleRec(Rectangle{x, y, kBlockW - 3.0f, kBlockH - 3.0f}, stoneFill);
            DrawRectangleLinesEx(Rectangle{x, y, kBlockW - 3.0f, kBlockH - 3.0f}, 1.0f, mortarColor);
        }
    }

    const float greenY = kFirstRowY;
    const float redY = kFirstRowY + kRowSpacing;
    const float blueY = kFirstRowY + 2.0f * kRowSpacing;
    const float spanCenterX = kStartX + 5.5f * kColumnSpacing;
    const float spanWidth = 11.0f * kColumnSpacing + 165.0f;

    DrawCircleV(m_rootCenter, 106.0f, Color{130, 62, 210, 15});
    DrawCircleV(m_rootCenter, 62.0f, Color{165, 95, 240, 24});
    DrawSoftMistBand(spanCenterX, greenY, spanWidth, Color{56, 178, 102, 255});
    DrawSoftMistBand(spanCenterX, redY, spanWidth, Color{204, 62, 62, 255});
    DrawSoftMistBand(spanCenterX, blueY, spanWidth, Color{64, 132, 224, 255});

    EndMode2D();

    const int vigSize = 95;
    DrawRectangleGradientV(0, 0, m_screenWidth, vigSize, Color{5, 5, 8, 160}, Color{5, 5, 8, 0});
    DrawRectangleGradientV(0, m_screenHeight - vigSize, m_screenWidth, vigSize, Color{5, 5, 8, 0}, Color{5, 5, 8, 170});
    DrawRectangleGradientH(0, 0, vigSize, m_screenHeight, Color{5, 5, 8, 160}, Color{5, 5, 8, 0});
    DrawRectangleGradientH(m_screenWidth - vigSize, 0, vigSize, m_screenHeight, Color{5, 5, 8, 0}, Color{5, 5, 8, 160});
}

void TechnologyTreeView::DrawRootBranches() const {
    const NodeLayout* greenCol6 = nullptr;
    const NodeLayout* redCol6 = nullptr;
    const NodeLayout* blueCol6 = nullptr;
    for (const auto& node : m_nodes) {
        if (node.columnIndex != 6) {
            continue;
        }
        if (node.classIndex == 0) {
            greenCol6 = &node;
        } else if (node.classIndex == 1) {
            redCol6 = &node;
        } else if (node.classIndex == 2) {
            blueCol6 = &node;
        }
    }

    constexpr float kBranchThickness = 3.0f;
    const float rootBottomY = m_rootCenter.y + m_rootRadius;
    if (greenCol6 != nullptr) {
        const Color greenLine = Color{62, 184, 108, 235};
        const float greenElbowY = rootBottomY + 24.0f;
        const Vector2 start{m_rootCenter.x - 8.0f, rootBottomY};
        const Vector2 elbowLeft{m_rootCenter.x - 8.0f, greenElbowY};
        const Vector2 elbowAboveNode{greenCol6->center.x, greenElbowY};
        const Vector2 targetTip{greenCol6->center.x, greenCol6->center.y - greenCol6->radius - 4.0f};
        DrawLineEx(start, elbowLeft, kBranchThickness, greenLine);
        DrawRightAngleElbow(elbowLeft, greenLine, kBranchThickness);
        DrawLineEx(elbowLeft, elbowAboveNode, kBranchThickness, greenLine);
        DrawRightAngleElbow(elbowAboveNode, greenLine, kBranchThickness);
        DrawLineEx(elbowAboveNode, targetTip, kBranchThickness, greenLine);
        DrawDownArrowHead(targetTip, greenLine);
    }

    const Color violetAxis = Color{156, 94, 236, 230};
    const float axisX = m_rootCenter.x + 2.0f;
    const float axisBottomY = (blueCol6 != nullptr)
        ? (blueCol6->center.y - blueCol6->radius - 4.0f)
        : (rootBottomY + 380.0f);
    const Vector2 axisTop{axisX, rootBottomY};
    const Vector2 axisBottom{axisX, axisBottomY};
    DrawLineEx(axisTop, axisBottom, 3.2f, violetAxis);

    if (redCol6 != nullptr) {
        const Color redLine = Color{208, 72, 72, 235};
        const float redElbowY = redCol6->center.y - redCol6->radius - 28.0f;
        const Vector2 rElbow1{axisX, redElbowY};
        const Vector2 rElbow2{redCol6->center.x, redElbowY};
        const Vector2 rTargetTip{redCol6->center.x, redCol6->center.y - redCol6->radius - 4.0f};
        DrawRightAngleElbow(rElbow1, violetAxis, 3.2f);
        DrawLineEx(rElbow1, rElbow2, kBranchThickness, redLine);
        DrawRightAngleElbow(rElbow2, redLine, kBranchThickness);
        DrawLineEx(rElbow2, rTargetTip, kBranchThickness, redLine);
        DrawDownArrowHead(rTargetTip, redLine);
    }

    if (blueCol6 != nullptr) {
        const Color blueLine = Color{72, 138, 224, 235};
        const Vector2 bElbow{axisX, axisBottomY - 22.0f};
        const Vector2 bTargetTip{blueCol6->center.x, blueCol6->center.y - blueCol6->radius - 4.0f};
        DrawLineEx(bElbow, axisBottom, 3.2f, violetAxis);
        DrawRightAngleElbow(axisBottom, blueLine, 3.2f);
        if (std::fabs(bTargetTip.x - axisBottom.x) > 0.5f) {
            const Vector2 bCorner{bTargetTip.x, axisBottom.y};
            DrawLineEx(axisBottom, bCorner, kBranchThickness, blueLine);
            DrawRightAngleElbow(bCorner, blueLine, kBranchThickness);
            DrawLineEx(bCorner, bTargetTip, kBranchThickness, blueLine);
        } else {
            DrawLineEx(axisBottom, bTargetTip, kBranchThickness, blueLine);
        }
        DrawDownArrowHead(bTargetTip, blueLine);
    }
}

void TechnologyTreeView::DrawSelectedActionPanel() const {
    const bool elfMode = IsElfMode();
    if (elfMode && m_selectedElfNode.empty()) {
        return;
    }
    if (!elfMode && m_selectedNode == TechnologyType::COUNT) {
        return;
    }

    std::string title;
    std::string description;
    int goldCost = 0;
    int woodCost = 0;
    int stoneCost = 0;
    int foodCost = 0;
    float researchTime = 0.0f;
    Color classColor = GetClassColor(0);
    TechNodeVisualState state = TechNodeVisualState::LOCKED;

    if (elfMode) {
        if (m_activeElfResearch == m_selectedElfNode) {
            state = TechNodeVisualState::IN_PROGRESS;
        } else if (m_resolver && m_resolver->IsUnlocked(m_selectedElfNode)) {
            state = TechNodeVisualState::UNLOCKED;
        } else if (m_resolver && m_resolver->CanUnlock(m_selectedElfNode)) {
            state = TechNodeVisualState::AVAILABLE;
        }
        const ElfTechnologyInfo* elfInfo = ElfTechnologyDatabase::Find(m_selectedElfNode);
        if (elfInfo) {
            title = elfInfo->name;
            description = elfInfo->description;
            goldCost = elfInfo->cost.gold;
            woodCost = elfInfo->cost.wood;
            stoneCost = elfInfo->cost.stone;
            foodCost = elfInfo->cost.food;
            researchTime = elfInfo->researchTime;
            classColor = GetClassColor(elfInfo->classIndex);
        } else {
            title = m_selectedElfNode;
            description = "Technologie sylvestre elfique.";
        }
    } else {
        const TechnologyInfo& info = TechnologyDatabase::GetInfo(m_selectedNode);
        state = GetNodeState(m_selectedNode);
        title = info.name;
        description = info.description;
        goldCost = info.cost.gold;
        woodCost = info.cost.wood;
        stoneCost = info.cost.stone;
        foodCost = info.cost.food;
        researchTime = info.researchTime;
        classColor = GetClassColor(info.techClass);
    }
    const char* stateLabel = "Verrouillee";
    Color stateColor = Color{168, 176, 192, 255};
    if (state == TechNodeVisualState::AVAILABLE) {
        stateLabel = "Disponible";
        stateColor = Color{112, 226, 150, 255};
    } else if (state == TechNodeVisualState::IN_PROGRESS) {
        stateLabel = "En cours";
        stateColor = GOLD;
    } else if (state == TechNodeVisualState::UNLOCKED) {
        stateLabel = "Debloquee";
        stateColor = Color{122, 200, 255, 255};
    }
    const Rectangle panelRect = GetActionPanelRect();
    const Rectangle closeRect = GetCloseButtonRect(panelRect);
    const Rectangle actionRect = GetActionButtonRect(panelRect);
    const Vector2 mouse = GetMousePosition();
    DrawRectangleRounded(panelRect, 0.08f, 10, Color{17, 20, 27, 250});
    DrawRectangleRoundedLines(panelRect, 0.08f, 10, classColor);
    constexpr int kTitleSize = 18;
    constexpr int kStatusSize = 14;
    const int titleX = static_cast<int>(panelRect.x + 16.0f);
    const int titleY = static_cast<int>(panelRect.y + 12.0f);
    const int statusWidth = MeasureText(stateLabel, kStatusSize);
    const int statusX = static_cast<int>(closeRect.x - static_cast<float>(statusWidth) - 12.0f);
    const int statusY = static_cast<int>(panelRect.y + 14.0f);
    DrawText(title.c_str(), titleX + 1, titleY + 1, kTitleSize, BLACK);
    DrawText(title.c_str(), titleX, titleY, kTitleSize, RAYWHITE);
    DrawText(stateLabel, statusX, statusY, kStatusSize, stateColor);
    DrawLineEx(
        {panelRect.x + 14.0f, panelRect.y + 38.0f},
        {panelRect.x + panelRect.width - 14.0f, panelRect.y + 38.0f},
        1.2f,
        ColorAlpha(classColor, 0.45f)
    );
    const bool closeHovered = IsPointInsideRect(mouse, closeRect);
    DrawRectangleRounded(closeRect, 0.25f, 6, closeHovered ? Color{176, 58, 58, 255} : Color{40, 46, 58, 255});
    DrawRectangleRoundedLines(closeRect, 0.25f, 6, closeHovered ? Color{235, 120, 120, 255} : Color{90, 100, 118, 255});
    const int xW = MeasureText("X", 14);
    DrawText(
        "X",
        static_cast<int>(closeRect.x + (closeRect.width - static_cast<float>(xW)) * 0.5f),
        static_cast<int>(closeRect.y + 5.0f),
        14,
        RAYWHITE
    );
    constexpr int kDescSize = 13;
    const float descMaxW = panelRect.width - 32.0f;
    const std::vector<std::string> descLines = WrapTextToLines(description, kDescSize, descMaxW);
    float descY = panelRect.y + 45.0f;
    for (size_t idx = 0; idx < descLines.size() && idx < 2; ++idx) {
        DrawText(
            descLines[idx].c_str(),
            static_cast<int>(panelRect.x + 16.0f),
            static_cast<int>(descY),
            kDescSize,
            Color{204, 212, 226, 255}
        );
        descY += 16.0f;
    }
    char costBuf[192];
    std::snprintf(
        costBuf,
        sizeof(costBuf),
        "Cout :  Or %d  |  Bois %d  |  Pierre %d  |  Nourriture %d",
        goldCost,
        woodCost,
        stoneCost,
        foodCost
    );
    DrawText(
        costBuf,
        static_cast<int>(panelRect.x + 16.0f),
        static_cast<int>(panelRect.y + 84.0f),
        13,
        Color{238, 204, 116, 255}
    );
    char timeBuf[112];
    if (state == TechNodeVisualState::IN_PROGRESS) {
        std::snprintf(
            timeBuf,
            sizeof(timeBuf),
            "Temps : %.0fs  |  Progression : %d%%",
            researchTime,
            static_cast<int>(std::round(m_researchProgress * 100.0f))
        );
    } else {
        std::snprintf(timeBuf, sizeof(timeBuf), "Temps de recherche : %.0fs", researchTime);
    }
    DrawText(
        timeBuf,
        static_cast<int>(panelRect.x + 16.0f),
        static_cast<int>(panelRect.y + 106.0f),
        13,
        Color{174, 190, 214, 255}
    );
    const bool canAct = (state == TechNodeVisualState::AVAILABLE) || (state == TechNodeVisualState::IN_PROGRESS);
    const bool actionHovered = canAct && IsPointInsideRect(mouse, actionRect);
    Color btnFill = Color{38, 43, 54, 255};
    Color btnBorder = Color{96, 106, 124, 255};
    const char* btnLabel = "Verrouillee";
    if (state == TechNodeVisualState::AVAILABLE) {
        btnFill = actionHovered ? Color{56, 178, 102, 255} : Color{40, 138, 78, 255};
        btnBorder = Color{125, 232, 162, 255};
        btnLabel = "Lancer la recherche";
    } else if (state == TechNodeVisualState::IN_PROGRESS) {
        btnFill = actionHovered ? Color{192, 68, 68, 255} : Color{148, 52, 52, 255};
        btnBorder = Color{240, 130, 130, 255};
        btnLabel = "Annuler";
    } else if (state == TechNodeVisualState::UNLOCKED) {
        btnFill = Color{36, 68, 98, 255};
        btnBorder = Color{110, 185, 240, 255};
        btnLabel = "Debloquee";
    }
    DrawRectangleRounded(actionRect, 0.22f, 8, btnFill);
    DrawRectangleRoundedLines(actionRect, 0.22f, 8, btnBorder);
    const int labelW = MeasureText(btnLabel, 14);
    DrawText(
        btnLabel,
        static_cast<int>(actionRect.x + (actionRect.width - static_cast<float>(labelW)) * 0.5f),
        static_cast<int>(actionRect.y + 10.0f),
        14,
        RAYWHITE
    );
}
void TechnologyTreeView::Draw(Vector2 mouse) const {
    if (!m_visible) {
        return;
    }
    DrawAmbientBackground();
    Camera2D cam{};
    cam.target = Vector2{0.0f, 0.0f};
    cam.offset = m_panOffset;
    cam.rotation = 0.0f;
    cam.zoom = m_zoom;
    BeginMode2D(cam);
    DrawRootBranches();
    for (size_t i = 0; i < m_nodes.size(); ++i) {
        const NodeLayout& current = m_nodes[i];
        const Color lineColor = GetClassColor(current.classIndex);
        if (i + 1 < m_nodes.size()) {
            const NodeLayout& next = m_nodes[i + 1];
            if (next.classIndex == current.classIndex && next.columnIndex == current.columnIndex + 1) {
                const TechNodeVisualState fromState = GetNodeState(current);
                const TechNodeVisualState toState = GetNodeState(next);
                const float linkAlpha = GetLinkAlphaForStates(fromState, toState);
                const Vector2 pStart{current.center.x + current.radius + 3.0f, current.center.y};
                const Vector2 pEnd{next.center.x - next.radius - 3.0f, next.center.y};
                DrawHorizontalArrowLink(pStart, pEnd, ColorAlpha(lineColor, linkAlpha), 3.0f);
            }
        }
    }
    DrawPrimitiveRootNode(m_rootCenter, m_rootRadius);
    const bool elfMode = IsElfMode();
    const Vector2 worldMouse = ScreenToWorld(mouse);
    for (const auto& node : m_nodes) {
        const TechNodeVisualState state = GetNodeState(node);
        const Color classColor = GetClassColor(node.classIndex);
        const float dx = worldMouse.x - node.center.x;
        const float dy = worldMouse.y - node.center.y;
        const bool isHovered = (dx * dx + dy * dy) <= (node.radius * node.radius);
        const bool isSelected = elfMode
            ? (m_selectedElfNode == node.elfTechId)
            : (m_selectedNode == node.type);
        Color fillColor = Color{28, 32, 40, 255};
        Color borderColor = Color{85, 92, 108, 255};
        float alpha = 1.0f;
        switch (state) {
            case TechNodeVisualState::LOCKED:
                fillColor = Color{24, 27, 34, 255};
                borderColor = classColor;
                alpha = 0.52f;
                break;
            case TechNodeVisualState::AVAILABLE:
                fillColor = Color{36, 42, 54, 255};
                borderColor = classColor;
                alpha = 0.96f;
                break;
            case TechNodeVisualState::IN_PROGRESS:
                fillColor = Color{52, 46, 26, 255};
                borderColor = GOLD;
                alpha = 1.0f;
                break;
            case TechNodeVisualState::UNLOCKED:
                fillColor = ColorAlpha(classColor, 0.35f);
                borderColor = classColor;
                alpha = 1.0f;
                break;
        }
        DrawCraftedNodeFrame(
            node.center,
            node.radius,
            classColor,
            fillColor,
            borderColor,
            alpha,
            isHovered,
            isSelected,
            state
        );
        DrawNodeIcon(node, node.center, node.radius, classColor, alpha);
        if (state == TechNodeVisualState::IN_PROGRESS) {
            const float endAngle = -90.0f + 360.0f * m_researchProgress;
            DrawRing(node.center, node.radius - 4.5f, node.radius + 1.5f, -90.0f, endAngle, 36, GOLD);
        }
        std::string nodeName;
        if (elfMode) {
            const ElfTechnologyInfo* elfInfo = ElfTechnologyDatabase::Find(node.elfTechId);
            nodeName = elfInfo ? elfInfo->name : node.elfTechId;
        } else {
            nodeName = TechnologyDatabase::GetInfo(node.type).name;
        }
        DrawNodeTitleTwoLines(node.center, node.radius, nodeName, alpha);
    }
    EndMode2D();
    DrawText(
        "Molette : Zoom  |  Clic droit / Molette : Deplacer  |  Clic gauche : Selectionner  |  [U] / Echap : Fermer",
        18,
        m_screenHeight - 28,
        14,
        Color{175, 184, 200, 255}
    );
    DrawSelectedActionPanel();
}