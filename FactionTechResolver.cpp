#include "FactionTechResolver.h"

FactionTechResolver::FactionTechResolver(TechFaction initialFaction)
    : m_faction(initialFaction) {}

FactionTechResolver::FactionTechResolver(
    TechnologyTree* technology_tree,
    ResearchManager* research_manager,
    TechnologyShop* technology_shop
)
    : m_faction(TechFaction::GENERIC),
      m_tree(technology_tree),
      m_researchManager(research_manager),
      m_shop(technology_shop) {}

void FactionTechResolver::SetFaction(TechFaction newFaction) {
    m_faction = newFaction;
}

void FactionTechResolver::Initialize() {
    RecalculateEffects();
}

void FactionTechResolver::RecalculateEffects() {
    m_genericEffects.Recalculate(m_genericTree);
    // Recalculate des effets elfiques si disponible sur ElfTechnologyEffects
}

bool FactionTechResolver::CanUnlock(const std::string& techId) const {
    (void)techId;
    return true;
}

bool FactionTechResolver::IsUnlocked(const std::string& techId) const {
    (void)techId;
    return false;
}

bool FactionTechResolver::Unlock(const std::string& techId) {
    (void)techId;
    return true;
}