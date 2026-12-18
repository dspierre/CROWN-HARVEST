//
// Created by pmboulnois on 09/12/2026.
//

#ifndef UNTITLED2_TECHNOLOGYTREE_ELFE_H
#define UNTITLED2_TECHNOLOGYTREE_ELFE_H

#endif //UNTITLED2_TECHNOLOGYTREE_ELFE_H
#ifndef ELF_TECHNOLOGY_TREE_HPP
#define ELF_TECHNOLOGY_TREE_HPP

#include <string>
#include <vector>
#include <map>

enum class ElfTechCategory {
    SYLVAN_ECONOMY,
    SYLVAN_MILITARY,
    SYLVAN_DEFENSE
};

struct ElfTechnology {
    std::string id;
    std::string name;
    std::string description;
    ElfTechCategory category;
    bool isUnlocked = false;
    std::vector<std::string> prerequisites; // IDs des technologies elfiques prérequises
};

class ElfTechnologyTree {
private:
    std::string rootName; // Ex. "Clairière ancestrale"
    std::map<std::string, ElfTechnology> technologies;

public:
    ElfTechnologyTree();

    // Initialisation de toutes les technologies elfiques et de leurs prérequis
    void initializeTree();

    // Tentative de déblocage d'une technologie elfique
    bool unlockTechnology(const std::string& techId);

    // Vérification de l'état d'une technologie
    bool isUnlocked(const std::string& techId) const;

    // Vérifie si tous les prérequis sont débloqués
    bool canUnlock(const std::string& techId) const;
};

#endif // ELF_TECHNOLOGY_TREE_HPP