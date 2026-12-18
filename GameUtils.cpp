//
// Created by pmboulnois on 22/11/2026.
//
#include "GameUtils.h"
#include <algorithm>
const char* TechTypeToTreeId(TechnologyType type) {
    switch (type) {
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
int GetTotalFood(int food, const EconomyManager& econ) {
    return std::max(0, food + econ.GetBread());
}
bool CanAffordTech(const TechnologyCost& cost, int gold, int wood, int stone, int totalFood) {
    return gold >= cost.gold && wood >= cost.wood && stone >= cost.stone && totalFood >= cost.food;
}
void SpendResources(int costGold, int costWood, int costStone, int costFood,
                    int& gold, int& wood, int& stone, int& food) {
    gold = std::max(0, gold - costGold);
    wood = std::max(0, wood - costWood);
    stone = std::max(0, stone - costStone);
    food = std::max(0, food - costFood);
}
void SpendTechCost(const TechnologyCost& cost, int& gold, int& wood, int& stone, int& food) {
    SpendResources(cost.gold, cost.wood, cost.stone, cost.food, gold, wood, stone, food);
}
void SpendUnitCost(const UnitCost& cost, int& gold, int& wood, int& stone, int& food) {
    SpendResources(cost.gold, cost.wood, cost.stone, cost.food, gold, wood, stone, food);
}
void SpendCavalryCost(const CavalryUnitCost& cost, int& gold, int& wood, int& stone, int& food) {
    SpendResources(cost.gold, cost.wood, cost.stone, cost.food, gold, wood, stone, food);
}