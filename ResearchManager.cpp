//
// Created by pmboulnois on 19/11/2026.
//
#include "ResearchManager.h"
#include "technologyTree.h"
#include "TechnologyShop.h"

#include <algorithm>
#include <cmath>

ResearchManager::ResearchManager(TechnologyTree* tree, TechnologyShop* shop)
    : m_tree(tree),
      m_shop(shop),
      m_activeType(TechnologyType::COUNT),
      m_elapsed(0.0f),
      m_duration(0.0f) {}

const char* ResearchManager::ToTreeId(TechnologyType type) {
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
        case TechnologyType::STANDARDISATION_MONNAIES:   return "standardisation_monNAIES";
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

bool ResearchManager::CanStart(TechnologyType type) const {
    if (type == TechnologyType::COUNT) {
        return false;
    }
    if (m_activeType == type || IsQueued(type)) {
        return false;
    }
    if (m_shop && m_shop->IsUnlocked(type)) {
        return false;
    }
    if (m_tree) {
        const char* id = ToTreeId(type);
        if (id[0] == '\0' || !m_tree->canUnlock(id)) {
            return false;
        }
    }
    return true;
}

bool ResearchManager::StartResearch(TechnologyType type, bool enqueueIfBusy) {
    if (!CanStart(type)) {
        return false;
    }
    if (m_activeType == TechnologyType::COUNT) {
        const TechnologyInfo& info = TechnologyDatabase::GetInfo(type);
        m_activeType = type;
        m_elapsed = 0.0f;
        m_duration = std::max(0.01f, info.researchTime);
        return true;
    }

    if (!enqueueIfBusy) {
        return false;
    }

    m_queue.push_back(type);
    return true;
}

bool ResearchManager::CancelResearch(TechnologyType type) {
    if (type == TechnologyType::COUNT) {
        return false;
    }

    if (m_activeType == type) {
        m_activeType = TechnologyType::COUNT;
        m_elapsed = 0.0f;
        m_duration = 0.0f;
        StartNextFromQueue();
        return true;
    }

    auto it = std::find(m_queue.begin(), m_queue.end(), type);
    if (it != m_queue.end()) {
        m_queue.erase(it);
        return true;
    }

    return false;
}

void ResearchManager::ClearQueue() {
    m_queue.clear();
}

void ResearchManager::StartNextFromQueue() {
    while (!m_queue.empty()) {
        const TechnologyType next = m_queue.front();
        m_queue.pop_front();
        if (CanStart(next)) {
            const TechnologyInfo& info = TechnologyDatabase::GetInfo(next);
            m_activeType = next;
            m_elapsed = 0.0f;
            m_duration = std::max(0.01f, info.researchTime);
            return;
        }
    }

    m_activeType = TechnologyType::COUNT;
    m_elapsed = 0.0f;
    m_duration = 0.0f;
}

void ResearchManager::CompleteActiveResearch(std::vector<TechnologyType>& completedOut) {
    if (m_activeType == TechnologyType::COUNT) {
        return;
    }

    const TechnologyType completedType = m_activeType;
    m_activeType = TechnologyType::COUNT;
    m_elapsed = 0.0f;
    m_duration = 0.0f;

    if (m_tree) {
        const char* id = ToTreeId(completedType);
        if (id[0] != '\0') {
            m_tree->unlockTechnology(id);
        }
    }

    if (m_shop) {
        m_shop->MarkUnlocked(completedType);
        m_shop->SyncFromTree();
    }

    if (m_onCompleted) {
        m_onCompleted(completedType);
    }

    completedOut.push_back(completedType);
    StartNextFromQueue();
}

std::vector<TechnologyType> ResearchManager::Update(float dt) {
    std::vector<TechnologyType> completed;
    if (dt <= 0.0f || m_activeType == TechnologyType::COUNT) {
        return completed;
    }

    m_elapsed += dt;
    while (m_activeType != TechnologyType::COUNT && m_elapsed >= m_duration) {
        const float overflow = m_elapsed - m_duration;
        CompleteActiveResearch(completed);
        if (m_activeType != TechnologyType::COUNT) {
            m_elapsed += overflow;
        }
    }

    return completed;
}

bool ResearchManager::HasActiveResearch() const {
    return m_activeType != TechnologyType::COUNT;
}

TechnologyType ResearchManager::GetActiveResearch() const {
    return m_activeType;
}

ResearchStatus ResearchManager::GetActiveResearchStatus() const {
    ResearchStatus status;
    status.type = m_activeType;
    status.elapsed = m_elapsed;
    status.duration = m_duration;
    if (m_activeType != TechnologyType::COUNT && m_duration > 0.0f) {
        status.progress01 = std::clamp(m_elapsed / m_duration, 0.0f, 1.0f);
    }
    return status;
}

float ResearchManager::GetProgress(TechnologyType type) const {
    if (type == m_activeType && m_duration > 0.0f) {
        return std::clamp(m_elapsed / m_duration, 0.0f, 1.0f);
    }
    if (m_shop && m_shop->IsUnlocked(type)) {
        return 1.0f;
    }
    return 0.0f;
}

bool ResearchManager::IsQueued(TechnologyType type) const {
    return std::find(m_queue.begin(), m_queue.end(), type) != m_queue.end();
}