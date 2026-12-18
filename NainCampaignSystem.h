//
// Created by pmboulnois on 02/12/2026.
//

#pragma once

#include <vector>
#include "raylib.h"
#include "EnemyManager.h"
#include "GameState.h"

enum class SaisonNainCampaign {
    PRINTEMPS,
    ETE,
    AUTOMNE,
    HIVER
};

enum class EtatAnimUniteNain {
    REPOS,
    DEPLACEMENT,
    VISEE_TIR,
    RECHARGEMENT,
    TOUCHE_MORT
};

struct ModificateursSaisonniers {
    float multRecharge = 1.0f;         // < 1.0 = recharge plus rapide, > 1.0 = plus lente
    float multDeploiement = 1.0f;      // < 1.0 = déploiement/repositionnement plus rapide
    float multDegats = 1.0f;           // > 1.0 = plus de dégâts
    float multVitesseInfanterie = 1.0f;
    const char* libelle = "ETE";
    Color couleurBadge = GOLD;
};

enum class NainArbaletrierType {
    ARBALETRIER_LEGER,
    ARBALETRIER_LOURD,
    ARBALETRIER_REPETITEUR
};

enum class NainArquebusierType {
    ARQUEBUSIER_FUSILIER,
    ARQUEBUSIER_TROMBLON
};

enum class NainEnginSiegeType {
    CATAPULTE_ROCHERS,
    TREBUCHET_NAIN,
    CANON_BRONZE,
    BOMBARDES_SIEGE
};

enum class PrioriteCibleSiege {
    EQUILIBRE,
    PLUS_AVANCE,
    PLUS_RESISTANT,
    PLUS_PROCHE
};

enum class NainProjectileType {
    CARREAU_ARBALETE,
    PIERRE_TIRAILLEUR,
    BALLE_ARQUEBUSE,
    MITRAILLE_TROMBLON,
    ROCHER_CATAPULTE,
    PIERRE_TREBUCHET,
    BOULET_CANON,
    OBUS_BOMBARDE,
    CARREAU
};

struct TraineeFeuArquebuse {
    Vector2 depart{ 0.0f, 0.0f };
    Vector2 arrivee{ 0.0f, 0.0f };
    float age = 0.0f;
    float dureeMax = 0.16f;
    float epaisseurDebut = 10.0f;
    float epaisseurFin = 2.0f;
    bool estTromblon = false;
};

struct ProjectileNain {
    Vector2 depart{ 0.0f, 0.0f };
    Vector2 cible{ 0.0f, 0.0f };
    Vector2 position{ 0.0f, 0.0f };
    Vector2 direction{ 1.0f, 0.0f };
    std::vector<Vector2> historiquePositions;
    NainProjectileType type = NainProjectileType::CARREAU_ARBALETE;
    float vitesse = 680.0f;
    float progression = 0.0f;
    float dureeVol = 0.0f;
    float hauteurArc = 0.0f;
    float degats = 40.0f;
    float penetrationArmure = 0.45f;
    float rayonZone = 0.0f;
    float dureeVie = 1.5f;
    float timerFumeeVol = 0.0f;
    float angleRotation = 0.0f;
    bool estBalistiqueZone = false;
    bool actif = true;
};

struct FumeeSiege {
    Vector2 position{ 0.0f, 0.0f };
    Vector2 vitesse{ 0.0f, -18.0f };
    float rayonDebut = 6.0f;
    float rayonFin = 22.0f;
    float age = 0.0f;
    float dureeMax = 0.65f;
    Color couleur = LIGHTGRAY;
};

struct OndeChocSiege {
    Vector2 centre{ 0.0f, 0.0f };
    float rayonMax = 100.0f;
    float age = 0.0f;
    float dureeMax = 0.35f;
    Color couleur = GOLD;
    bool avecFlash = true;
};

struct NainArbaletrier {
    Vector2 position{ 0.0f, 0.0f };
    NainArbaletrierType type = NainArbaletrierType::ARBALETRIER_LEGER;
    EtatAnimUniteNain etatAnim = EtatAnimUniteNain::REPOS;
    float timerAnim = 0.0f;
    float portee = 280.0f;
    float tempsRecharge = 1.45f;
    float cooldownRestant = 0.0f;
    float degats = 38.0f;
    float penetrationArmure = 0.45f;
    int salveRestante = 1;
    int salveMax = 1;
    float delaiEntreSalves = 0.16f;
    float timerSalve = 0.0f;
};

struct NainArquebusier {
    Vector2 position{ 0.0f, 0.0f };
    NainArquebusierType type = NainArquebusierType::ARQUEBUSIER_FUSILIER;
    EtatAnimUniteNain etatAnim = EtatAnimUniteNain::REPOS;
    float timerAnim = 0.0f;
    float portee = 310.0f;
    float tempsRecharge = 2.25f;
    float cooldownRestant = 0.0f;
    float degats = 78.0f;
    float penetrationArmure = 0.75f;
    int nbProjectilesParTir = 1;
    float dispersionAngleRad = 0.0f;
};

struct NainInfanterie {
    Vector2 position{ 0.0f, 0.0f };
    Vector2 cibleOrdre{ 0.0f, 0.0f };
    EtatAnimUniteNain etatAnim = EtatAnimUniteNain::REPOS;
    float timerAnim = 0.0f;
    bool aOrdreAttaque = false;
    bool estBriseFer = false;
    bool enSoutienSiege = false;
    float pv = 240.0f;
    float pvMax = 240.0f;
    float vitesseDeplacement = 85.0f;
    float rayonEngagement = 26.0f;
    float reductionDegats = 0.30f;
    float degatsMelee = 32.0f;
    float tempsAttaque = 0.95f;
    float cooldownAttaque = 0.0f;
    bool vivant = true;
};

struct IngenieurNain {
    int id = 1;
    Vector2 position{ 0.0f, 0.0f };
    Vector2 cibleDeplacement{ 0.0f, 0.0f };
    EtatAnimUniteNain etatAnim = EtatAnimUniteNain::REPOS;
    float timerAnim = 0.0f;
    int indexEnginAssigne = -1;       // 1 ingénieur maximum par engin de siège
    bool enDeplacement = false;
    bool enTravailSurEngin = false;
    float vitesseDeplacement = 130.0f;
    float rayonAction = 54.0f;
    float bonusCadenceEngin = 0.80f;
    float bonusDeploiementEngin = 0.75f;
    float bonusDegatsEngin = 1.10f;
    bool vivant = true;
};

struct NainEnginSiege {
    Vector2 position{ 0.0f, 0.0f };
    Vector2 cibleMouvement{ 0.0f, 0.0f };
    NainEnginSiegeType type = NainEnginSiegeType::CATAPULTE_ROCHERS;
    PrioriteCibleSiege prioriteCible = PrioriteCibleSiege::EQUILIBRE;
    bool deployee = false;
    bool enRepositionnement = false;
    bool enMouvementVersCible = false;
    float vitesseMouvement = 68.0f;
    float tempsRepositionnement = 1.4f;
    float timerRepositionnement = 0.0f;
    float tempsDeploiement = 1.1f;
    float timerDeploiement = 0.0f;
    float tempsRecharge = 3.2f;
    float cooldownTir = 0.0f;
    float porteeMin = 80.0f;
    float porteeRapprochee = 320.0f;
    float porteeMax = 450.0f;
    float rayonZone = 115.0f;
    float degatsZone = 115.0f;
    float penetrationArmure = 0.35f;
    float angleCible = 0.0f;

    // Suivi visuel et synergie tactique en temps réel
    bool aCibleVerrouillee = false;
    bool enRotationVersCible = false;
    bool ennemiDansZoneProche = false;
    bool soutenuParInfanterie = false;
    bool soutenuParBriseFer = false;
    bool controleParIngenieur = false;
    int indexIngenieurAssigne = -1;
    Vector2 posCibleVerrouillee{ 0.0f, 0.0f };
};

class NainCampaignSystem {
public:
    struct FicheEnginSiegeUI {
        const char* nom = "";
        const char* sigle = "";
        const char* badge = "";
        const char* descriptionLigne1 = "";
        const char* descriptionLigne2 = "";
        float degats = 0.0f;
        float porteeMax = 0.0f;
        float porteeRapprochee = 0.0f;
        float rayonZone = 0.0f;
        float penetrationPct = 0.0f;
        float rechargeSec = 0.0f;
        float deploiementSec = 0.0f;
        float repositionnementSec = 0.0f;
        int coutBois = 0;
        int coutPierre = 0;
        int coutOr = 0;
    };

    struct CoutIngenieurUI {
        int coutBois = 40;
        int coutPierre = 25;
        int coutOr = 75;
    };

    std::vector<NainArbaletrier> arbaletriers;
    std::vector<NainArquebusier> arquebusiers;
    std::vector<NainInfanterie> infanterie;
    std::vector<NainEnginSiege> enginsSiege;
    std::vector<IngenieurNain> ingenieurs;
    std::vector<ProjectileNain> projectiles;
    std::vector<TraineeFeuArquebuse> traineesFeuArquebuse;
    std::vector<FumeeSiege> fumees;
    std::vector<OndeChocSiege> ondesChoc;
    SaisonNainCampaign saisonActive = SaisonNainCampaign::HIVER;
    int enginSelectionneIndex = -1;
    float shakeTimer = 0.0f;
    float shakeIntensite = 0.0f;

    static FicheEnginSiegeUI ObtenirFicheEnginSiegeUI(NainEnginSiegeType type);
    static CoutIngenieurUI ObtenirCoutIngenieurUI();
    static ModificateursSaisonniers ObtenirModificateursSaison(SaisonNainCampaign saison);
    static const char* NomCourtEnginSiege(NainEnginSiegeType type);

    void DefinirSaisonActive(SaisonNainCampaign saison);
    ModificateursSaisonniers ObtenirModificateursActifs() const;
    void Clear();
    void InitialiserUnitesDefaut(float screenWidth, float screenHeight);
    void AjouterArbaletrier(Vector2 pos, NainArbaletrierType type = NainArbaletrierType::ARBALETRIER_LEGER);
    void AjouterArquebusier(Vector2 pos, NainArquebusierType type = NainArquebusierType::ARQUEBUSIER_FUSILIER);
    void AjouterInfanterie(Vector2 pos, bool estBriseFer);
    void AjouterEnginSiege(Vector2 pos, NainEnginSiegeType type);

    int TrouverEnginSansIngenieur(int indexPrefere = -1) const;
    bool PeutRecruterIngenieurPourEngin(int indexEnginPrefere = -1) const;
    bool RecruterIngenieurPourEngin(int indexEnginPrefere = -1);

    void SelectionnerEnginSiege(int index);
    void OrdonnerDeplacementEnginSiege(size_t indexEngin, Vector2 nouvellePos);
    void OrdonnerDeplacementIngenieur(size_t indexIngenieur, Vector2 nouvellePos);
    void DeplacerOuRepositionnerEnginSiege(size_t index, Vector2 nouvellePos);
    void DefinirPrioriteCibleEnginSiege(size_t index, PrioriteCibleSiege priorite);
    void CyclePrioriteCibleEnginSiege(size_t index);
    void DonnerOrdreAttaqueInfanterie(Vector2 cibleMonde);
    void DonnerOrdreTirSurCible(Vector2 posCible, float dureeSec = 3.0f);
    void EffacerOrdreTirCible();
    void SubirDegatsInfanterie(size_t index, float degatsBruts);
    Vector2 ObtenirOffsetCameraShake() const;
    void Update(const GameState& state, EnemyManager& enemyManager, float dt);
    void Draw(const GameState& state) const;
    void DrawIngenieurs() const;
    void DrawModuleRecrutementAtelier(
        Rectangle zoneAtelier,
        int orDispo,
        int boisDispo,
        int pierreDispo,
        Rectangle* outBoutonRecruterIng = nullptr
    ) const;
    bool DessinerEtGererRecrutementIngenieurInterface(
        Rectangle zoneInterfaceSiege,
        int& orJoueur,
        int& boisJoueur,
        int& pierreJoueur,
        Vector2 souris,
        bool clicGauchePresse,
        const char** outMessageStatut = nullptr
    );

private:
    bool cibleCliqueeActive = false;
    Vector2 posCibleCliquee{ 0.0f, 0.0f };
    float timerCibleCliquee = 0.0f;

    static float ObtenirResistanceEnnemie(EnemyType type);
    static void AppliquerDegatsEnnemi(Enemy& ennemi, float degatsBruts, float penetrationArmure);
    static float CalculerScoreCibleSiege(const NainEnginSiege& engin, const Enemy& ennemi, float dist, bool dansZoneProche);
    void EvaluerSynergieSiegeInfanterie(EnemyManager& enemyManager);
    void AjouterTraineeFeuArquebuse(Vector2 depart, Vector2 arrivee, bool estTromblon);
    void AjouterFumee(Vector2 pos, Vector2 vel, float rDebut, float rFin, float duree, Color couleur);
    void AjouterOndeChoc(Vector2 centre, float rayonMax, float duree, Color couleur, bool avecFlash);
    void DeclencherScreenShake(float intensite, float duree);
    void SpawnFumeeTir(const NainEnginSiege& engin, Vector2 directionTir);
    void SpawnFumeeImpact(const ProjectileNain& proj);
    void UpdateArbaletriers(EnemyManager& enemyManager, float dt, const ModificateursSaisonniers& modSaison);
    void UpdateArquebusiers(EnemyManager& enemyManager, float dt, const ModificateursSaisonniers& modSaison);
    void UpdateInfanterie(EnemyManager& enemyManager, float dt, const ModificateursSaisonniers& modSaison);
    void UpdateIngenieurs(float dt, const ModificateursSaisonniers& modSaison);
    void UpdateEnginsSiege(EnemyManager& enemyManager, float dt, const ModificateursSaisonniers& modSaison);
    void UpdateProjectiles(EnemyManager& enemyManager, float dt);
    void UpdateTraineesFeuArquebuse(float dt);
    void UpdateFumees(float dt);
    void UpdateOndesChoc(float dt);
    void DrawArbaletriers() const;
    void DrawArquebusiers() const;
    void DrawInfanterie() const;
    void DrawEnginsSiege() const;
    void DrawProjectiles() const;
    void DrawTraineesFeuArquebuse() const;
    void DrawOndesChoc() const;
    void DrawFumees() const;
    void DrawIndicateurSaison() const;
};