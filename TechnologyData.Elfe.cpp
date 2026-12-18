//
// Created by pmboulnois on 09/12/2026.
//
#include "TechnologyData.Elfe.h"
#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
std::string MakeElfTechId(const std::string& name) {
    std::string out;
    out.reserve(name.size());
    for (size_t i = 0; i < name.size(); ++i) {
        const unsigned char c = static_cast<unsigned char>(name[i]);
        if (c >= 'A' && c <= 'Z') {
            out.push_back(static_cast<char>(c - 'A' + 'a'));
        } else if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')) {
            out.push_back(static_cast<char>(c));
        } else if (c == ' ' || c == '-' || c == '\'') {
            if (out.empty() || out.back() != '_') {
                out.push_back('_');
            }
        } else if (c == 0xC3 && i + 1 < name.size()) {
            const unsigned char next = static_cast<unsigned char>(name[++i]);
            if (next >= 0xA0 && next <= 0xA6) {
                out.push_back('a');
            } else if (next >= 0xA8 && next <= 0xAB) {
                out.push_back('e');
            } else if (next >= 0xAC && next <= 0xAF) {
                out.push_back('i');
            } else if (next >= 0xB2 && next <= 0xB6) {
                out.push_back('o');
            } else if (next >= 0xB9 && next <= 0xBC) {
                out.push_back('u');
            } else if (next == 0xA7) {
                out.push_back('c');
            } else if (next == 0x89) {
                out.push_back('e');
            } else if (next == 0x80) {
                out.push_back('a');
            } else if (next == 0x87) {
                out.push_back('c');
            } else if (!out.empty() && out.back() != '_') {
                out.push_back('_');
            }
        }
    }
    while (!out.empty() && out.back() == '_') {
        out.pop_back();
    }
    return out;
}

int ClassToIndex(ElfTechnologyClass techClass) {
    switch (techClass) {
        case ElfTechnologyClass::GREEN_SYLVAN_ECONOMY:
            return 0;
        case ElfTechnologyClass::RED_SYLVAN_OFFENSE:
            return 1;
        case ElfTechnologyClass::BLUE_SYLVAN_DEFENSE:
        default:
            return 2;
    }
}

const std::vector<ElfTechnologyInfo>& BuildElfTechTable() {
    static const std::vector<ElfTechnologyInfo> kTable = []() {
        std::vector<ElfTechnologyInfo> table = {
            // =====================================================================
            // 1. CLASSE VERTE — ÉCONOMIE SYLVESTRE & CROISSANCE VIVANTE (12)
            // =====================================================================
            {
                ElfTechnologyType::RECOLTE_SEVE_PURE,
                ElfTechnologyClass::GREEN_SYLVAN_ECONOMY,
                "Récolte de sève pure",
                "Extrais une sève dorée sans blesser l'arbre, augmentant le rendement de bois et d'or sylvestre.",
                { 40, 20, 0, 0 },
                6.0f,
                0,
                ""
            },
            {
                ElfTechnologyType::CROISSANCE_ACCELERE_ARBRES,
                ElfTechnologyClass::GREEN_SYLVAN_ECONOMY,
                "Croissance accélérée des arbres",
                "Stimule la vitalité des bosquets afin d'accélérer la régénération des ressources ligneuses.",
                { 55, 35, 0, 0 },
                7.5f,
                0,
                ""
            },
            {
                ElfTechnologyType::CULTURE_BAIES_LUNAIRES,
                ElfTechnologyClass::GREEN_SYLVAN_ECONOMY,
                "Culture de baies lunaires",
                "Cultive des baies nourrissantes sous la lune, augmentant la production de nourriture.",
                { 50, 25, 0, 15 },
                7.0f,
                0,
                ""
            },
            {
                ElfTechnologyType::SENTIERS_DE_ROSEE,
                ElfTechnologyClass::GREEN_SYLVAN_ECONOMY,
                "Sentiers de rosée",
                "Trace des chemins humides qui accroissent la vitesse de déplacement des travailleurs en forêt.",
                { 70, 45, 0, 0 },
                8.5f,
                0,
                ""
            },
            {
                ElfTechnologyType::HARMONIE_AVEC_LES_BOSQUETS,
                ElfTechnologyClass::GREEN_SYLVAN_ECONOMY,
                "Harmonie avec les bosquets",
                "Réduit le coût en bois des constructions elfiques grâce à la coopération des esprits sylvestres.",
                { 85, 50, 0, 0 },
                9.5f,
                0,
                ""
            },
            {
                ElfTechnologyType::ESSENCE_DE_FEUILLAGE,
                ElfTechnologyClass::GREEN_SYLVAN_ECONOMY,
                "Essence de feuillage",
                "Condense l'énergie des feuilles anciennes pour générer un supplément de ressources à chaque cycle.",
                { 100, 65, 0, 20 },
                11.0f,
                0,
                ""
            },
            {
                ElfTechnologyType::AMBRE_VIVANT,
                ElfTechnologyClass::GREEN_SYLVAN_ECONOMY,
                "Ambre vivant",
                "Façonne de l'ambre résistant qui sert de matériau noble et accroît les gains d'or.",
                { 120, 80, 0, 0 },
                12.0f,
                0,
                ""
            },
            {
                ElfTechnologyType::GREFFE_RACINAIRE_RAPIDE,
                ElfTechnologyClass::GREEN_SYLVAN_ECONOMY,
                "Greffe racinaire rapide",
                "Accélère l'ancrage et l'achèvement des structures vivantes et refuges sylvestres.",
                { 135, 95, 0, 25 },
                13.5f,
                0,
                ""
            },
            {
                ElfTechnologyType::RESERVES_SAISONNIERES_ELFIQUES,
                ElfTechnologyClass::GREEN_SYLVAN_ECONOMY,
                "Réserves saisonnières elfiques",
                "Préserve les récoltes contre les aléas des vagues, augmentant la capacité de stockage et de vivres.",
                { 155, 110, 0, 35 },
                15.0f,
                0,
                ""
            },
            {
                ElfTechnologyType::FLORAISON_ABONDANTE,
                ElfTechnologyClass::GREEN_SYLVAN_ECONOMY,
                "Floraison abondante",
                "Déclenche une floraison fertile qui multiplie le rendement des sources de nourriture et de sève.",
                { 180, 130, 0, 40 },
                17.0f,
                0,
                ""
            },
            {
                ElfTechnologyType::SYMBIOSE_FORESTIERE,
                ElfTechnologyClass::GREEN_SYLVAN_ECONOMY,
                "Symbiose forestière",
                "Relie étroitement l'économie du clan à la forêt entière pour un gain continu sur toutes les ressources.",
                { 210, 155, 0, 50 },
                19.0f,
                0,
                ""
            },
            {
                ElfTechnologyType::COEUR_DE_LA_FORET_ANCIENNE,
                ElfTechnologyClass::GREEN_SYLVAN_ECONOMY,
                "Cœur de la forêt ancienne",
                "Éveille le cœur ancestral de la forêt, maximisant l'efficacité économique et la prospérité du peuple elfe.",
                { 250, 190, 0, 65 },
                22.0f,
                0,
                ""
            },

            // =====================================================================
            // 2. CLASSE ROUGE — OFFENSIF, ARCHERIE & LAMES SYLVESTRES (12)
            // =====================================================================
            {
                ElfTechnologyType::FLECHES_DE_BOIS_DURCI,
                ElfTechnologyClass::RED_SYLVAN_OFFENSE,
                "Flèches de bois durci",
                "Durcit les fûts au feu doux et à la résine pour accroître les dégâts des archers elfiques.",
                { 45, 35, 0, 0 },
                6.5f,
                1,
                ""
            },
            {
                ElfTechnologyType::CORDES_EN_TENDON_FEERIQUE,
                ElfTechnologyClass::RED_SYLVAN_OFFENSE,
                "Cordes en tendon féerique",
                "Tisse des cordes souples et résistantes qui augmentent la cadence de tir et la portée des arcs.",
                { 60, 45, 0, 0 },
                7.5f,
                1,
                ""
            },
            {
                ElfTechnologyType::LAMES_FEUILLES_AIGUISEES,
                ElfTechnologyClass::RED_SYLVAN_OFFENSE,
                "Lames-feuilles aiguisées",
                "Affûte les tranchants elfiques en forme de feuille pour des frappes rapides et précises au corps-à-corps.",
                { 70, 50, 0, 0 },
                8.0f,
                1,
                ""
            },
            {
                ElfTechnologyType::VISEE_CREPUSCULAIRE,
                ElfTechnologyClass::RED_SYLVAN_OFFENSE,
                "Visée crépusculaire",
                "Entraîne les tireurs à frapper les points faibles au crépuscule, augmentant les chances de coup critique.",
                { 85, 60, 0, 0 },
                9.5f,
                1,
                ""
            },
            {
                ElfTechnologyType::VENIN_DES_RONCES,
                ElfTechnologyClass::RED_SYLVAN_OFFENSE,
                "Venin des ronces",
                "Enduit les pointes et lames d'un extrait de ronces qui inflige des dégâts sur la durée aux ennemis.",
                { 100, 70, 0, 15 },
                11.0f,
                1,
                ""
            },
            {
                ElfTechnologyType::PAS_SILENCIEUX_DES_OMBRES,
                ElfTechnologyClass::RED_SYLVAN_OFFENSE,
                "Pas silencieux des ombres",
                "Permet aux unités offensives de se faufiler sans bruit et d'augmenter leur vitesse d'attaque.",
                { 115, 80, 0, 0 },
                12.0f,
                1,
                ""
            },
            {
                ElfTechnologyType::VOLEE_DE_PRINTEMPS,
                ElfTechnologyClass::RED_SYLVAN_OFFENSE,
                "Volée de printemps",
                "Libère des salves rapides et groupées qui submergent les groupes d'adversaires.",
                { 135, 95, 0, 20 },
                13.5f,
                1,
                ""
            },
            {
                ElfTechnologyType::EMBUSCADE_DES_CANOPEES,
                ElfTechnologyClass::RED_SYLVAN_OFFENSE,
                "Embuscade des canopées",
                "Les attaques lancées depuis les abords boisés infligent de lourds dégâts bonus d'ouverture.",
                { 155, 110, 0, 0 },
                15.0f,
                1,
                ""
            },
            {
                ElfTechnologyType::POINTE_ARGENTEE_LUNAIRE,
                ElfTechnologyClass::RED_SYLVAN_OFFENSE,
                "Pointe argentée lunaire",
                "Bénit les projectiles sous la lumière lunaire pour percer les armures et défenses lourdes.",
                { 180, 125, 0, 25 },
                16.5f,
                1,
                ""
            },
            {
                ElfTechnologyType::FRAPPE_ECLAIR_SYLVESTRE,
                ElfTechnologyClass::RED_SYLVAN_OFFENSE,
                "Frappe éclair sylvestre",
                "Imprègne les frappes d'une vivacité foudroyante, accélérant fortement l'enchaînement des coups.",
                { 205, 145, 0, 30 },
                18.5f,
                1,
                ""
            },
            {
                ElfTechnologyType::ESPRIT_DU_CHASSEUR_ANCIEN,
                ElfTechnologyClass::RED_SYLVAN_OFFENSE,
                "Esprit du chasseur ancien",
                "Invoque l'instinct des anciens chasseurs pour décupler la précision et la puissance offensive.",
                { 235, 170, 0, 40 },
                20.5f,
                1,
                ""
            },
            {
                ElfTechnologyType::TEMPETE_DE_FEUILLES_LAMES,
                ElfTechnologyClass::RED_SYLVAN_OFFENSE,
                "Tempête de feuilles-lames",
                "Déchaîne un tourbillon tranchant de feuilles et de traits qui ravage les lignes ennemies.",
                { 270, 200, 0, 50 },
                23.0f,
                1,
                ""
            },

            // =====================================================================
            // 3. CLASSE BLEUE — DÉFENSE, REFUGES ARBARICOLES & MAGIE NATURELLE (12)
            // =====================================================================
            {
                ElfTechnologyType::ECORCE_BOUCLIER_VIVANTE,
                ElfTechnologyClass::BLUE_SYLVAN_DEFENSE,
                "Écorce bouclier vivante",
                "Recouvre les défenseurs et structures d'une écorce épaisse qui absorbe une partie des dégâts.",
                { 45, 40, 0, 0 },
                6.5f,
                2,
                ""
            },
            {
                ElfTechnologyType::RONCES_PROTECTRICES_ENTRELACEES,
                ElfTechnologyClass::BLUE_SYLVAN_DEFENSE,
                "Ronces protectrices entrelacées",
                "Tisse des fourrés épineux autour des positions clés pour ralentir et blesser les assaillants.",
                { 60, 50, 0, 0 },
                7.5f,
                2,
                ""
            },
            {
                ElfTechnologyType::REFUGES_ARBARICOLES_RENFORCES,
                ElfTechnologyClass::BLUE_SYLVAN_DEFENSE,
                "Refuges arboricoles renforcés",
                "Consolide la charpente vivante des Refuges Arbaricoles, augmentant leur résistance et leur accueil.",
                { 75, 65, 0, 15 },
                8.5f,
                2,
                ""
            },
            {
                ElfTechnologyType::GUETTEURS_DE_CIME,
                ElfTechnologyClass::BLUE_SYLVAN_DEFENSE,
                "Guetteurs de cime",
                "Place des sentinelles dans les hautes branches pour élargir le champ de vision et la portée défensive.",
                { 90, 70, 0, 0 },
                9.5f,
                2,
                ""
            },
            {
                ElfTechnologyType::VOILE_DE_BRUME_FEERIQUE,
                ElfTechnologyClass::BLUE_SYLVAN_DEFENSE,
                "Voile de brume féerique",
                "Déploie une brume argentée qui brouille la visée ennemie et réduit les dégâts subis.",
                { 105, 80, 0, 20 },
                11.0f,
                2,
                ""
            },
            {
                ElfTechnologyType::RACINES_ANCREES_PROFONDES,
                ElfTechnologyClass::BLUE_SYLVAN_DEFENSE,
                "Racines ancrées profondes",
                "Enfonce les racines profondément dans le sol pour accroître la solidité des fortifications naturelles.",
                { 125, 95, 0, 0 },
                12.5f,
                2,
                ""
            },
            {
                ElfTechnologyType::LUMIERE_D_ETOILE_CURATIVE,
                ElfTechnologyClass::BLUE_SYLVAN_DEFENSE,
                "Lumière d'étoile curative",
                "Canalise la lueur stellaire pour régénérer progressivement la santé des alliés proches.",
                { 145, 105, 0, 25 },
                14.0f,
                2,
                ""
            },
            {
                ElfTechnologyType::BARRIERE_DE_LIERRE_ARCANIQUE,
                ElfTechnologyClass::BLUE_SYLVAN_DEFENSE,
                "Barrière de lierre arcanique",
                "Tisse un rempart de lierre enchanté capable d'absorber et de repousser les assauts.",
                { 165, 120, 0, 30 },
                15.5f,
                2,
                ""
            },
            {
                ElfTechnologyType::CHANT_DES_ARBRES_GARDIENS,
                ElfTechnologyClass::BLUE_SYLVAN_DEFENSE,
                "Chant des arbres gardiens",
                "Résonne dans les frondaisons pour renforcer la ténacité des unités et défenses de zone.",
                { 190, 140, 0, 35 },
                17.5f,
                2,
                ""
            },
            {
                ElfTechnologyType::SANCTUAIRE_DE_FEUILLES_D_OR,
                ElfTechnologyClass::BLUE_SYLVAN_DEFENSE,
                "Sanctuaire de feuilles d'or",
                "Consacre la zone défensive par des feuilles dorées qui augmentent la résistance et la régénération.",
                { 215, 160, 0, 45 },
                19.0f,
                2,
                ""
            },
            {
                ElfTechnologyType::AURA_DE_GAIA_PROTECTRICE,
                ElfTechnologyClass::BLUE_SYLVAN_DEFENSE,
                "Aura de Gaïa protectrice",
                "Enveloppe le territoire d'une aura protectrice qui protège durablement l'ensemble des forces elfiques.",
                { 245, 180, 0, 55 },
                21.0f,
                2,
                ""
            },
            {
                ElfTechnologyType::BOIS_SACRE_IMPERISSABLE,
                ElfTechnologyClass::BLUE_SYLVAN_DEFENSE,
                "Bois sacré impérissable",
                "Éveille la protection suprême du bois sacré, conférant une résilience exceptionnelle face aux pires assauts.",
                { 280, 210, 0, 65 },
                23.5f,
                2,
                ""
            }
        };

        for (auto& info : table) {
            info.classIndex = ClassToIndex(info.techClass);
            if (info.id.empty()) {
                info.id = MakeElfTechId(info.name);
            }
        }
        return table;
    }();
    return kTable;
}
} // namespace

const ElfTechnologyInfo& ElfTechnologyDatabase::GetInfo(ElfTechnologyType type) {
    const auto& table = BuildElfTechTable();
    const auto index = static_cast<size_t>(type);
    if (index >= table.size()) {
        throw std::out_of_range("ElfTechnologyDatabase::GetInfo: type hors limites");
    }
    return table[index];
}

const std::vector<ElfTechnologyInfo>& ElfTechnologyDatabase::GetAllTechnologies() {
    return BuildElfTechTable();
}

const ElfTechnologyInfo* ElfTechnologyDatabase::Find(const std::string& id) {
    for (const auto& tech : GetAllTechnologies()) {
        if (tech.id == id) {
            return &tech;
        }
    }
    return nullptr;
}