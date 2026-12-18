#ifndef TECHNOLOGY_DATA_H
#define TECHNOLOGY_DATA_H

#include <string>
#include <vector>

enum class TechnologyClass {
    GREEN_ECONOMY,
    RED_OFFENSE,
    BLUE_DEFENSE
};

enum class TechnologyType {
    // 1. Classe Verte — Économie & Ressources
    EXTRACTION_SURFACE,
    SYLVICULTURE_OPTIMISEE,
    CARRIERES_OUTILLEES,
    COMMERCANTS_ITINERANTS,
    RATIONNEMENT_TACTIQUE,
    CARTOGRAPHIE_COMMERCIALE,
    FOURNEAUX_AMELIORES,
    OUTILS_ACIER_TREMPE,
    STANDARDISATION_MONNAIES,
    OPTIMISATION_RECOLTES,
    LOGISTIQUE_MILITAIRE,
    MAITRISE_OR_ALCHIMIQUE,

    // 2. Classe Rouge — Offensif & Combat
    POINTES_FLECHES_DURCIES,
    BRISE_BOUCLIERS,
    FANIONS_RALLIEMENT,
    GRAISSES_INFLAMMABLES,
    CONSTRUCTION_PIEUX,
    GUET_BASE,
    POUDRE_NOIRE_EXPLOSIVE,
    ENTRAINEMENT_VETERANS,
    TACTIQUES_EMBUSCADE,
    FONDERIE_PRECISION,
    BALISTIQUE_AVANCEE,
    AFFUTAGE_LAMES,

    // 3. Classe Bleue — Défense, Fortifications & Arcanes
    HERISSONS_ANTI_CAVALERIE,
    GONDS_RENFORCES,
    EGOUTS_FORTIFIES,
    ECLAIREURS_REMPARTS,
    RENFORCEMENT_STRUCTUREL,
    RESEAU_COMMUNICATION,
    MAITRISE_ARCANIQUE,
    ARCHITECTURE_RENFORCEE,
    ALCHIMIE_FER,
    BOUCLIER_ENERGETIQUE_REACTIF,
    CHAMP_STASE_DEFENSIF,
    CITADELLE_IMPENETRABLE,

    COUNT
};

struct TechnologyCost {
    int gold = 0;
    int wood = 0;
    int stone = 0;
    int food = 0;
};

struct TechnologyInfo {
    TechnologyType type;
    TechnologyClass techClass;
    std::string name;
    std::string description;
    TechnologyCost cost;
    float researchTime; // en secondes
};

class TechnologyDatabase {
public:
    [[nodiscard]] static const TechnologyInfo& GetInfo(TechnologyType type);
    [[nodiscard]] static const std::vector<TechnologyInfo>& GetAllTechnologies();
};

#endif // TECHNOLOGY_DATA_H