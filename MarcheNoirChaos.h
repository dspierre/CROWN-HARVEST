// MarcheNoirChaos.h
#pragma once

#include <string>
#include <vector>
enum class TypeEchangeMarcheNoir {
    CRANES_CONTRE_BOIS,
    CRANES_CONTRE_PIERRE
};
enum class StatutEchangeMarcheNoir {
    SUCCES,
    CRANES_INSUFFISANTS,
    OFFRE_INCONNUE
};
struct OffreEchangeCrane {
    TypeEchangeMarcheNoir type = TypeEchangeMarcheNoir::CRANES_CONTRE_BOIS;
    std::string libelle;
    int coutCranes = 1;
    int quantiteBoisRecue = 0;
    int quantitePierreRecue = 0;
};
struct StocksRessourcesChaos {
    int& cranes;
    int& bois;
    int& pierre;
};
class MarcheNoirChaos {
public:
    MarcheNoirChaos();
    const std::vector<OffreEchangeCrane>& GetOffres() const;
    StatutEchangeMarcheNoir ExecuterEchange(std::size_t indexOffre,
                                            StocksRessourcesChaos& stocks,
                                            std::string& messageRetour) const;
private:
    std::vector<OffreEchangeCrane> offres_;
    void InitialiserOffres();
};