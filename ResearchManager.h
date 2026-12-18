#pragma once

#include <deque>
#include <functional>
#include <string>
#include <utility>
#include <vector>

#include "TechnologyData.h"

class TechnologyTree;
class TechnologyShop;

struct ResearchStatus {
    TechnologyType type = TechnologyType::COUNT;
    float elapsed = 0.0f;
    float duration = 0.0f;
    float progress01 = 0.0f;
};

class ResearchManager {
public:
    using OnTechnologyCompletedCallback = std::function<void(TechnologyType)>;
    explicit ResearchManager(TechnologyTree* tree = nullptr, TechnologyShop* shop = nullptr);
    void SetTechnologyTree(TechnologyTree* tree) { m_tree = tree; }
    void SetTechnologyShop(TechnologyShop* shop) { m_shop = shop; }
    void SetOnCompletedCallback(OnTechnologyCompletedCallback cb) { m_onCompleted = std::move(cb); }
    bool CanStart(TechnologyType type) const;
    bool StartResearch(TechnologyType type, bool enqueueIfBusy = true);
    bool CancelResearch(TechnologyType type);
    void ClearQueue();

    std::vector<TechnologyType> Update(float dt);

    bool HasActiveResearch() const;
    TechnologyType GetActiveResearch() const;

    ResearchStatus GetActiveResearchStatus() const;

    float GetProgress(TechnologyType type) const;
    bool IsQueued(TechnologyType type) const;
    const std::deque<TechnologyType>& GetQueue() const { return m_queue; }

private:
    static const char* ToTreeId(TechnologyType type);
    void StartNextFromQueue();
    void CompleteActiveResearch(std::vector<TechnologyType>& completedOut);

    TechnologyTree* m_tree = nullptr;
    TechnologyShop* m_shop = nullptr;
    OnTechnologyCompletedCallback m_onCompleted;

    TechnologyType m_activeType = TechnologyType::COUNT;
    float m_elapsed = 0.0f;
    float m_duration = 0.0f;
    std::deque<TechnologyType> m_queue;
};