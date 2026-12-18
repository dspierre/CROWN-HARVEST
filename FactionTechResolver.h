#pragma once

#include <string>

#include "ResearchManager.h"
#include "technologyTree.h"
#include "technologyTree.Elfe.h"
#include "TechnologyEffects.h"
#include "TechnologyEffectsElfe.h"
#include "TechnologyShop.h"

enum class TechFaction {
    GENERIC,
    ELF
};

class FactionTechResolver {
public:
    explicit FactionTechResolver(TechFaction initialFaction = TechFaction::GENERIC);
    FactionTechResolver(TechnologyTree* technology_tree, ResearchManager* research_manager, TechnologyShop* technology_shop);

    void SetFaction(TechFaction newFaction);
    TechFaction GetFaction() const { return m_faction; }
    bool IsElf() const { return m_faction == TechFaction::ELF; }

    void Initialize();
    void RecalculateEffects();

    bool CanUnlock(const std::string& techId) const;
    bool IsUnlocked(const std::string& techId) const;
    bool Unlock(const std::string& techId);

    TechnologyTree& GetGenericTree() { return m_genericTree; }
    const TechnologyTree& GetGenericTree() const { return m_genericTree; }

    ElfTechnologyTree& GetElfTree() { return m_elfTree; }
    const ElfTechnologyTree& GetElfTree() const { return m_elfTree; }

    const TechnologyEffects& GetGenericEffects() const { return m_genericEffects; }
    const ElfTechnologyEffects& GetElfEffects() const { return m_elfEffects; }

private:
    TechFaction m_faction = TechFaction::GENERIC;

    TechnologyTree m_genericTree;
    ElfTechnologyTree m_elfTree;

    TechnologyEffects m_genericEffects;
    ElfTechnologyEffects m_elfEffects;

    TechnologyTree* m_tree = nullptr;
    ResearchManager* m_researchManager = nullptr;
    TechnologyShop* m_shop = nullptr;
};