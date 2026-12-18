#ifndef TECHNOLOGY_TREE_HPP
#define TECHNOLOGY_TREE_HPP
#include <string>
#include <vector>
#include <map>
enum class TechCategory {
    ECONOMY,
    MILITARY,
    DEFENSE
};
struct Technology {
    std::string id;
    std::string name;
    std::string description;
    TechCategory category;
    bool isUnlocked;
    std::vector<std::string> prerequisites; // IDs des technologies prérequises
};
class TechnologyTree {
private:
    std::string rootName; // "Organisation primitive"
    std::map<std::string, Technology> technologies;
public:
    TechnologyTree();
    // Initialisation de toutes les technologies et leurs liens
    void initializeTree();
    // Tentative de déblocage d'une technologie
    bool unlockTechnology(const std::string& techId);
    // Vérification de l'état
    bool isUnlocked(const std::string& techId) const;

    bool canUnlock(const std::string &techId) const;
};

#endif // TECHNOLOGY_TREE_HPP
