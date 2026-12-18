//
// Created by pmboulnois on 03/12/2026.
//
//
// Created by pmboulnois on 02/12/2026.
//

#include "NainCampaignSystem.h"
#include <algorithm>
#include <cmath>
#include "raymath.h"

namespace {
constexpr float kTwoPi = 2.0f * PI;
constexpr float PORTEE_FLECHE_REF = 160.0f;
constexpr float SEUIL_ALIGNEMENT_TIR_RAD = 0.08f; // ~4.5 degrés
constexpr float RAYON_SOUTIEN_SIEGE = 145.0f;

float NormaliserAngleRad(float angle) {
    while (angle > PI) angle -= kTwoPi;
    while (angle < -PI) angle += kTwoPi;
    return angle;
}

float TournerVersAngle(float angleActuel, float angleCible, float vitesseRadParSec, float dt) {
    const float diff = NormaliserAngleRad(angleCible - angleActuel);
    const float pasMax = std::max(0.0f, vitesseRadParSec) * std::max(0.0f, dt);
    if (std::fabs(diff) <= pasMax) {
        return NormaliserAngleRad(angleCible);
    }
    return NormaliserAngleRad(angleActuel + (diff > 0.0f ? pasMax : -pasMax));
}

void DrawDashedCircle(Vector2 center, float radius, int segments, Color color) {
    if (radius <= 2.0f || segments < 8) return;
    const float step = kTwoPi / static_cast<float>(segments);
    for (int i = 0; i < segments; i += 2) {
        const float a0 = static_cast<float>(i) * step;
        const float a1 = static_cast<float>(i + 1) * step;
        const Vector2 p0 = { center.x + std::cos(a0) * radius, center.y + std::sin(a0) * radius };
        const Vector2 p1 = { center.x + std::cos(a1) * radius, center.y + std::sin(a1) * radius };
        DrawLineEx(p0, p1, 1.25f, color);
    }
}

void DrawOrientedSiegeTriangle(
    Vector2 center,
    float radius,
    float angleRad,
    float scaleX,
    float scaleY,
    Color fillColor,
    Color outlineColor
) {
    const float cosA = std::cos(angleRad);
    const float sinA = std::sin(angleRad);
    auto toWorld = [&](float localForward, float localSide) -> Vector2 {
        const float fx = localForward * radius * scaleX;
        const float sy = localSide * radius * scaleY;
        return Vector2{
            center.x + fx * cosA - sy * sinA,
            center.y + fx * sinA + sy * cosA
        };
    };
    const Vector2 tip   = toWorld(1.15f, 0.0f);
    const Vector2 left  = toWorld(-0.85f, -0.95f);
    const Vector2 right = toWorld(-0.85f, 0.95f);
    DrawTriangle(tip, left, right, fillColor);
    DrawTriangleLines(tip, left, right, outlineColor);
}

float VitesseRotationEngin(NainEnginSiegeType type) {
    switch (type) {
        case NainEnginSiegeType::CANON_BRONZE:
            return 7.5f;
        case NainEnginSiegeType::CATAPULTE_ROCHERS:
            return 5.5f;
        case NainEnginSiegeType::BOMBARDES_SIEGE:
            return 4.2f;
        case NainEnginSiegeType::TREBUCHET_NAIN:
            return 3.4f;
    }
    return 5.0f;
}

Color CouleurPrioriteCible(PrioriteCibleSiege priorite) {
    switch (priorite) {
        case PrioriteCibleSiege::EQUILIBRE:      return SKYBLUE;
        case PrioriteCibleSiege::PLUS_AVANCE:    return GOLD;
        case PrioriteCibleSiege::PLUS_RESISTANT: return RED;
        case PrioriteCibleSiege::PLUS_PROCHE:    return LIME;
    }
    return WHITE;
}

const char* CodePrioriteCible(PrioriteCibleSiege priorite) {
    switch (priorite) {
        case PrioriteCibleSiege::EQUILIBRE:      return "EQ";
        case PrioriteCibleSiege::PLUS_AVANCE:    return "AV";
        case PrioriteCibleSiege::PLUS_RESISTANT: return "PV";
        case PrioriteCibleSiege::PLUS_PROCHE:    return "PR";
    }
    return "EQ";
}
} // namespace

const char* NainCampaignSystem::NomCourtEnginSiege(NainEnginSiegeType type) {
    switch (type) {
        case NainEnginSiegeType::CATAPULTE_ROCHERS: return "Catapulte";
        case NainEnginSiegeType::TREBUCHET_NAIN:    return "Trebuchet";
        case NainEnginSiegeType::CANON_BRONZE:      return "Canon";
        case NainEnginSiegeType::BOMBARDES_SIEGE:   return "Bombarde";
    }
    return "Engin";
}

NainCampaignSystem::CoutIngenieurUI NainCampaignSystem::ObtenirCoutIngenieurUI() {
    return CoutIngenieurUI{ 40, 25, 75 };
}

ModificateursSaisonniers NainCampaignSystem::ObtenirModificateursSaison(SaisonNainCampaign saison) {
    ModificateursSaisonniers mod{};
    switch (saison) {
        case SaisonNainCampaign::HIVER:
            mod.multRecharge = 0.85f;
            mod.multDeploiement = 0.88f;
            mod.multDegats = 1.10f;
            mod.multVitesseInfanterie = 1.05f;
            mod.libelle = "HIVER (+CADENCE / +ATQ)";
            mod.couleurBadge = SKYBLUE;
            break;
        case SaisonNainCampaign::AUTOMNE:
            mod.multRecharge = 1.18f;
            mod.multDeploiement = 1.15f;
            mod.multDegats = 0.92f;
            mod.multVitesseInfanterie = 0.92f;
            mod.libelle = "AUTOMNE (-CADENCE / -ATQ)";
            mod.couleurBadge = GOLD;
            break;
        case SaisonNainCampaign::PRINTEMPS:
            mod.multRecharge = 0.97f;
            mod.multDeploiement = 0.95f;
            mod.multDegats = 1.0f;
            mod.multVitesseInfanterie = 1.02f;
            mod.libelle = "PRINTEMPS (+MANOEUVRE)";
            mod.couleurBadge = GREEN;
            break;
        case SaisonNainCampaign::ETE:
        default:
            mod.multRecharge = 1.0f;
            mod.multDeploiement = 1.0f;
            mod.multDegats = 1.0f;
            mod.multVitesseInfanterie = 1.0f;
            mod.libelle = "ETE (STANDARD)";
            mod.couleurBadge = GOLD;
            break;
    }
    return mod;
}

void NainCampaignSystem::DefinirSaisonActive(SaisonNainCampaign saison) {
    saisonActive = saison;
}

ModificateursSaisonniers NainCampaignSystem::ObtenirModificateursActifs() const {
    return ObtenirModificateursSaison(saisonActive);
}

NainCampaignSystem::FicheEnginSiegeUI NainCampaignSystem::ObtenirFicheEnginSiegeUI(NainEnginSiegeType type) {
    FicheEnginSiegeUI fiche{};
    switch (type) {
        case NainEnginSiegeType::CATAPULTE_ROCHERS:
            fiche.nom = "Catapulte Rochers";
            fiche.sigle = "C";
            fiche.badge = "ARTILLERIE";
            fiche.descriptionLigne1 = "Blocs de pierre en cloche";
            fiche.descriptionLigne2 = "pour frapper en zone.";
            fiche.degats = 115.0f;
            fiche.porteeMax = 450.0f;
            fiche.porteeRapprochee = PORTEE_FLECHE_REF * 2.0f;
            fiche.rayonZone = 115.0f;
            fiche.penetrationPct = 35.0f;
            fiche.rechargeSec = 3.2f;
            fiche.deploiementSec = 1.1f;
            fiche.repositionnementSec = 1.4f;
            fiche.coutBois = 70;
            fiche.coutPierre = 45;
            fiche.coutOr = 110;
            break;
        case NainEnginSiegeType::TREBUCHET_NAIN:
            fiche.nom = "Trebuchet Nain";
            fiche.sigle = "T";
            fiche.badge = "SIEGE LOURD";
            fiche.descriptionLigne1 = "Pierre lourde en arc haut";
            fiche.descriptionLigne2 = "a tres longue portee.";
            fiche.degats = 195.0f;
            fiche.porteeMax = 580.0f;
            fiche.porteeRapprochee = PORTEE_FLECHE_REF * 3.0f;
            fiche.rayonZone = 145.0f;
            fiche.penetrationPct = 55.0f;
            fiche.rechargeSec = 4.5f;
            fiche.deploiementSec = 1.8f;
            fiche.repositionnementSec = 2.5f;
            fiche.coutBois = 95;
            fiche.coutPierre = 85;
            fiche.coutOr = 175;
            break;
        case NainEnginSiegeType::CANON_BRONZE:
            fiche.nom = "Canon Bronze";
            fiche.sigle = "CB";
            fiche.badge = "PERCE-BLINDAGE";
            fiche.descriptionLigne1 = "Boulet rapide a sillage";
            fiche.descriptionLigne2 = "de poudre et tir tendu.";
            fiche.degats = 145.0f;
            fiche.porteeMax = 500.0f;
            fiche.porteeRapprochee = PORTEE_FLECHE_REF * 1.5f;
            fiche.rayonZone = 75.0f;
            fiche.penetrationPct = 75.0f;
            fiche.rechargeSec = 2.8f;
            fiche.deploiementSec = 1.2f;
            fiche.repositionnementSec = 1.2f;
            fiche.coutBois = 50;
            fiche.coutPierre = 90;
            fiche.coutOr = 160;
            break;
        case NainEnginSiegeType::BOMBARDES_SIEGE:
            fiche.nom = "Bombarde Siege";
            fiche.sigle = "BS";
            fiche.badge = "APOCALYPSE";
            fiche.descriptionLigne1 = "Obus explosif a tres grand";
            fiche.descriptionLigne2 = "rayon et fort souffle.";
            fiche.degats = 230.0f;
            fiche.porteeMax = 460.0f;
            fiche.porteeRapprochee = PORTEE_FLECHE_REF * 2.0f;
            fiche.rayonZone = 160.0f;
            fiche.penetrationPct = 85.0f;
            fiche.rechargeSec = 5.2f;
            fiche.deploiementSec = 2.1f;
            fiche.repositionnementSec = 2.8f;
            fiche.coutBois = 80;
            fiche.coutPierre = 120;
            fiche.coutOr = 220;
            break;
    }
    return fiche;
}

void NainCampaignSystem::Clear() {
    arbaletriers.clear();
    arquebusiers.clear();
    infanterie.clear();
    enginsSiege.clear();
    ingenieurs.clear();
    projectiles.clear();
    traineesFeuArquebuse.clear();
    fumees.clear();
    ondesChoc.clear();
    enginSelectionneIndex = -1;
    shakeTimer = 0.0f;
    shakeIntensite = 0.0f;
    EffacerOrdreTirCible();
}

void NainCampaignSystem::InitialiserUnitesDefaut(float screenWidth, float screenHeight) {
    (void)screenWidth;
    (void)screenHeight;
    Clear();
}
void NainCampaignSystem::AjouterArbaletrier(Vector2 pos, NainArbaletrierType type) {
    NainArbaletrier arb{};
    arb.position = pos;
    arb.type = type;
    arb.etatAnim = EtatAnimUniteNain::REPOS;
    arb.timerAnim = 0.0f;
    arb.cooldownRestant = 0.0f;
    arb.timerSalve = 0.0f;
    switch (type) {
        case NainArbaletrierType::ARBALETRIER_LEGER:
            arb.portee = 340.0f;
            arb.tempsRecharge = 0.95f;
            arb.degats = 36.0f;
            arb.penetrationArmure = 0.45f;
            arb.salveMax = 1;
            arb.salveRestante = 1;
            arb.delaiEntreSalves = 0.0f;
            break;
        case NainArbaletrierType::ARBALETRIER_LOURD:
            arb.portee = 385.0f;
            arb.tempsRecharge = 1.50f;
            arb.degats = 72.0f;
            arb.penetrationArmure = 0.72f;
            arb.salveMax = 1;
            arb.salveRestante = 1;
            arb.delaiEntreSalves = 0.0f;
            break;
        case NainArbaletrierType::ARBALETRIER_REPETITEUR:
            arb.portee = 315.0f;
            arb.tempsRecharge = 1.30f;
            arb.degats = 24.0f;
            arb.penetrationArmure = 0.35f;
            arb.salveMax = 3;
            arb.salveRestante = 3;
            arb.delaiEntreSalves = 0.10f;
            break;
    }
    arbaletriers.push_back(arb);
}



void NainCampaignSystem::AjouterInfanterie(Vector2 pos, bool estBriseFer) {
    NainInfanterie unit{};
    unit.position = pos;
    unit.cibleOrdre = pos;
    unit.etatAnim = EtatAnimUniteNain::REPOS;
    unit.timerAnim = 0.0f;
    unit.aOrdreAttaque = false;
    unit.estBriseFer = estBriseFer;
    unit.enSoutienSiege = false;
    unit.pvMax = estBriseFer ? 340.0f : 200.0f;
    unit.pv = unit.pvMax;
    unit.vitesseDeplacement = estBriseFer ? 72.0f : 96.0f;
    unit.rayonEngagement = 28.0f;
    unit.reductionDegats = estBriseFer ? 0.60f : 0.25f;
    unit.degatsMelee = estBriseFer ? 36.0f : 28.0f;
    unit.tempsAttaque = estBriseFer ? 1.05f : 0.85f;
    unit.cooldownAttaque = 0.0f;
    unit.vivant = true;
    infanterie.push_back(unit);
}
void NainCampaignSystem::AjouterArquebusier(Vector2 pos, NainArquebusierType type) {
    NainArquebusier arq{};
    arq.position = pos;
    arq.type = type;
    arq.etatAnim = EtatAnimUniteNain::REPOS;
    arq.timerAnim = 0.0f;
    arq.cooldownRestant = 0.0f;
    switch (type) {
        case NainArquebusierType::ARQUEBUSIER_FUSILIER:
            arq.portee = 395.0f;
            arq.tempsRecharge = 1.55f;
            arq.degats = 84.0f;
            arq.penetrationArmure = 0.80f;
            arq.nbProjectilesParTir = 1;
            arq.dispersionAngleRad = 0.0f;
            break;
        case NainArquebusierType::ARQUEBUSIER_TROMBLON:
            arq.portee = 305.0f;
            arq.tempsRecharge = 1.75f;
            arq.degats = 34.0f;
            arq.penetrationArmure = 0.55f;
            arq.nbProjectilesParTir = 4;
            arq.dispersionAngleRad = 0.28f;
            break;
    }
    arquebusiers.push_back(arq);
}
void NainCampaignSystem::AjouterEnginSiege(Vector2 pos, NainEnginSiegeType type) {
    const ModificateursSaisonniers modSaison = ObtenirModificateursActifs();
    const FicheEnginSiegeUI fiche = ObtenirFicheEnginSiegeUI(type);

    NainEnginSiege engin{};
    engin.position = pos;
    engin.cibleMouvement = pos;
    engin.type = type;
    engin.prioriteCible = PrioriteCibleSiege::EQUILIBRE;
    engin.deployee = false;
    engin.enRepositionnement = false;
    engin.enMouvementVersCible = false;
    engin.tempsDeploiement = fiche.deploiementSec;
    engin.tempsRepositionnement = fiche.repositionnementSec;
    engin.timerDeploiement = 0.0f;
    engin.timerRepositionnement = 0.0f;
    engin.tempsRecharge = fiche.rechargeSec;
    engin.cooldownTir = 0.0f;
    engin.porteeMin = 80.0f;
    engin.porteeRapprochee = fiche.porteeRapprochee;
    engin.porteeMax = fiche.porteeMax;
    engin.rayonZone = fiche.rayonZone;
    engin.degatsZone = fiche.degats;
    engin.penetrationArmure = fiche.penetrationPct / 100.0f;
    engin.angleCible = 0.0f;
    engin.aCibleVerrouillee = false;
    engin.enRotationVersCible = false;
    engin.ennemiDansZoneProche = false;
    engin.soutenuParInfanterie = false;
    engin.soutenuParBriseFer = false;
    engin.controleParIngenieur = false;
    engin.indexIngenieurAssigne = -1;
    engin.posCibleVerrouillee = { 0.0f, 0.0f };

    switch (type) {
        case NainEnginSiegeType::CATAPULTE_ROCHERS:
            engin.vitesseMouvement = 74.0f;
            break;
        case NainEnginSiegeType::TREBUCHET_NAIN:
            engin.vitesseMouvement = 54.0f;
            break;
        case NainEnginSiegeType::CANON_BRONZE:
            engin.vitesseMouvement = 78.0f;
            break;
        case NainEnginSiegeType::BOMBARDES_SIEGE:
            engin.vitesseMouvement = 48.0f;
            break;
    }
    enginsSiege.push_back(engin);
    const int nouvelIndex = static_cast<int>(enginsSiege.size()) - 1;
    enginSelectionneIndex = nouvelIndex;
    (void)modSaison;
    AjouterFumee(pos, { 0.0f, -15.0f }, 8.0f, 22.0f, 0.55f, Fade(Color{ 195, 185, 168, 255 }, 0.72f));
}

int NainCampaignSystem::TrouverEnginSansIngenieur(int indexPrefere) const {
    if (indexPrefere >= 0 && static_cast<size_t>(indexPrefere) < enginsSiege.size()) {
        if (enginsSiege[static_cast<size_t>(indexPrefere)].indexIngenieurAssigne < 0) {
            return indexPrefere;
        }
    }
    for (size_t i = 0; i < enginsSiege.size(); ++i) {
        if (enginsSiege[i].indexIngenieurAssigne < 0) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool NainCampaignSystem::PeutRecruterIngenieurPourEngin(int indexEnginPrefere) const {
    const int cible = (indexEnginPrefere >= 0) ? indexEnginPrefere : enginSelectionneIndex;
    return TrouverEnginSansIngenieur(cible) >= 0;
}

bool NainCampaignSystem::RecruterIngenieurPourEngin(int indexEnginPrefere) {
    const int cible = (indexEnginPrefere >= 0) ? indexEnginPrefere : enginSelectionneIndex;
    const int idxEngin = TrouverEnginSansIngenieur(cible);
    if (idxEngin < 0 || static_cast<size_t>(idxEngin) >= enginsSiege.size()) {
        return false;
    }
    NainEnginSiege& engin = enginsSiege[static_cast<size_t>(idxEngin)];
    IngenieurNain ing{};
    ing.id = static_cast<int>(ingenieurs.size()) + 1;
    ing.position = { engin.position.x - 26.0f, engin.position.y + 18.0f };
    ing.cibleDeplacement = ing.position;
    ing.etatAnim = EtatAnimUniteNain::REPOS;
    ing.timerAnim = 0.0f;
    ing.indexEnginAssigne = idxEngin;
    ing.enDeplacement = false;
    ing.enTravailSurEngin = true;
    ing.vivant = true;

    const int idxIng = static_cast<int>(ingenieurs.size());
    ingenieurs.push_back(ing);
    engin.indexIngenieurAssigne = idxIng;
    engin.controleParIngenieur = true;
    enginSelectionneIndex = idxEngin;
    return true;
}

void NainCampaignSystem::SelectionnerEnginSiege(int index) {
    if (enginsSiege.empty()) {
        enginSelectionneIndex = -1;
        return;
    }
    if (index < 0) {
        enginSelectionneIndex = static_cast<int>(enginsSiege.size()) - 1;
    } else {
        enginSelectionneIndex = index % static_cast<int>(enginsSiege.size());
    }
}

void NainCampaignSystem::OrdonnerDeplacementEnginSiege(size_t indexEngin, Vector2 nouvellePos) {
    if (indexEngin >= enginsSiege.size()) return;
    const ModificateursSaisonniers modSaison = ObtenirModificateursActifs();
    NainEnginSiege& engin = enginsSiege[indexEngin];

    const Vector2 delta = Vector2Subtract(nouvellePos, engin.position);
    if (Vector2Length(delta) > 0.001f) {
        engin.angleCible = std::atan2(delta.y, delta.x);
    }

    engin.cibleMouvement = nouvellePos;
    engin.enMouvementVersCible = (Vector2Distance(engin.position, nouvellePos) > 4.0f);
    engin.deployee = false;
    engin.enRepositionnement = true;
    engin.aCibleVerrouillee = false;
    engin.enRotationVersCible = false;
    engin.ennemiDansZoneProche = false;
    engin.timerDeploiement = 0.0f;

    bool aIngenieur = false;
    if (engin.indexIngenieurAssigne >= 0 && static_cast<size_t>(engin.indexIngenieurAssigne) < ingenieurs.size()) {
        IngenieurNain& ing = ingenieurs[static_cast<size_t>(engin.indexIngenieurAssigne)];
        if (ing.vivant) {
            ing.cibleDeplacement = { nouvellePos.x - 24.0f, nouvellePos.y + 18.0f };
            ing.enDeplacement = true;
            aIngenieur = true;
        }
    }

    const float multIng = aIngenieur ? 0.78f : 1.0f;
    engin.timerRepositionnement = engin.tempsRepositionnement * modSaison.multDeploiement * multIng;
    engin.cooldownTir = std::max(engin.cooldownTir, engin.timerRepositionnement * 0.55f);
    AjouterFumee(engin.position, { 0.0f, -14.0f }, 7.0f, 18.0f, 0.5f, Fade(Color{ 185, 175, 158, 255 }, 0.75f));
}

void NainCampaignSystem::OrdonnerDeplacementIngenieur(size_t indexIngenieur, Vector2 nouvellePos) {
    if (indexIngenieur >= ingenieurs.size()) return;
    IngenieurNain& ing = ingenieurs[indexIngenieur];
    if (!ing.vivant) return;
    ing.cibleDeplacement = nouvellePos;
    ing.enDeplacement = (Vector2Distance(ing.position, nouvellePos) > 4.0f);
}

void NainCampaignSystem::DeplacerOuRepositionnerEnginSiege(size_t index, Vector2 nouvellePos) {
    OrdonnerDeplacementEnginSiege(index, nouvellePos);
}

void NainCampaignSystem::DefinirPrioriteCibleEnginSiege(size_t index, PrioriteCibleSiege priorite) {
    if (index >= enginsSiege.size()) return;
    enginsSiege[index].prioriteCible = priorite;
}

void NainCampaignSystem::CyclePrioriteCibleEnginSiege(size_t index) {
    if (index >= enginsSiege.size()) return;
    PrioriteCibleSiege& p = enginsSiege[index].prioriteCible;
    switch (p) {
        case PrioriteCibleSiege::EQUILIBRE:
            p = PrioriteCibleSiege::PLUS_AVANCE;
            break;
        case PrioriteCibleSiege::PLUS_AVANCE:
            p = PrioriteCibleSiege::PLUS_RESISTANT;
            break;
        case PrioriteCibleSiege::PLUS_RESISTANT:
            p = PrioriteCibleSiege::PLUS_PROCHE;
            break;
        case PrioriteCibleSiege::PLUS_PROCHE:
            p = PrioriteCibleSiege::EQUILIBRE;
            break;
    }
}

void NainCampaignSystem::DonnerOrdreAttaqueInfanterie(Vector2 cibleMonde) {
    for (auto& unit : infanterie) {
        if (!unit.vivant) continue;
        unit.cibleOrdre = cibleMonde;
        unit.aOrdreAttaque = true;
    }
}

void NainCampaignSystem::DonnerOrdreTirSurCible(Vector2 posCible, float dureeSec) {
    cibleCliqueeActive = true;
    posCibleCliquee = posCible;
    timerCibleCliquee = std::max(0.25f, dureeSec);
}

void NainCampaignSystem::EffacerOrdreTirCible() {
    cibleCliqueeActive = false;
    timerCibleCliquee = 0.0f;
}

void NainCampaignSystem::SubirDegatsInfanterie(size_t index, float degatsBruts) {
    if (index >= infanterie.size()) return;
    NainInfanterie& unit = infanterie[index];
    if (!unit.vivant || degatsBruts <= 0.0f) return;
    const float bonusBouclier = unit.enSoutienSiege ? 0.08f : 0.0f;
    const float degatsReels = degatsBruts * std::clamp(1.0f - (unit.reductionDegats + bonusBouclier), 0.10f, 1.0f);
    unit.pv -= degatsReels;
    unit.etatAnim = EtatAnimUniteNain::TOUCHE_MORT;
    unit.timerAnim = 0.16f;
    if (unit.pv <= 0.0f) {
        unit.pv = 0.0f;
        unit.vivant = false;
    }
}
void NainCampaignSystem::EvaluerSynergieSiegeInfanterie(EnemyManager& enemyManager) {
    std::vector<Enemy>& ennemis = enemyManager.GetEnemies();

    for (auto& unit : infanterie) {
        unit.enSoutienSiege = false;
    }

    for (size_t i = 0; i < enginsSiege.size(); ++i) {
        NainEnginSiege& engin = enginsSiege[i];
        engin.ennemiDansZoneProche = false;
        engin.soutenuParInfanterie = false;
        engin.soutenuParBriseFer = false;
        engin.controleParIngenieur = false;
        const Enemy* menaceProche = nullptr;
        float distMenaceProche = engin.porteeRapprochee;

        for (const auto& e : ennemis) {
            if (!e.active || e.health <= 0.0f) continue;
            const float d = Vector2Distance(engin.position, e.position);
            if (d <= engin.porteeRapprochee) {
                engin.ennemiDansZoneProche = true;
                if (d < distMenaceProche) {
                    distMenaceProche = d;
                    menaceProche = &e;
                }
            }
        }

        for (auto& unit : infanterie) {
            if (!unit.vivant) continue;
            const float distEngin = Vector2Distance(unit.position, engin.position);
            if (distEngin <= RAYON_SOUTIEN_SIEGE) {
                engin.soutenuParInfanterie = true;
                unit.enSoutienSiege = true;
                if (unit.estBriseFer) {
                    engin.soutenuParBriseFer = true;
                }
            }

            if (engin.ennemiDansZoneProche && menaceProche != nullptr && !unit.aOrdreAttaque && distEngin <= engin.porteeRapprochee) {
                Vector2 dirMenace = Vector2Subtract(menaceProche->position, engin.position);
                const float len = Vector2Length(dirMenace);
                if (len > 1.0f) {
                    dirMenace = Vector2Scale(dirMenace, 1.0f / len);
                    const float distEcran = std::clamp(len * 0.55f, 36.0f, 95.0f);
                    unit.cibleOrdre = Vector2Add(engin.position, Vector2Scale(dirMenace, distEcran));
                    unit.enSoutienSiege = true;
                }
            }
        }

        if (engin.indexIngenieurAssigne >= 0 && static_cast<size_t>(engin.indexIngenieurAssigne) < ingenieurs.size()) {
            const IngenieurNain& ing = ingenieurs[static_cast<size_t>(engin.indexIngenieurAssigne)];
            if (ing.vivant && Vector2Distance(ing.position, engin.position) <= ing.rayonAction + 26.0f) {
                engin.controleParIngenieur = true;
            }
        }
    }
}

Vector2 NainCampaignSystem::ObtenirOffsetCameraShake() const {
    if (shakeTimer <= 0.0f || shakeIntensite <= 0.0f) {
        return Vector2{ 0.0f, 0.0f };
    }
    const float t = static_cast<float>(GetTime());
    const float atten = std::clamp(shakeTimer / 0.35f, 0.0f, 1.0f);
    const float amp = shakeIntensite * atten;
    return Vector2{
        std::sin(t * 57.0f) * amp,
        std::cos(t * 63.0f) * amp * 0.85f
    };
}

float NainCampaignSystem::CalculerScoreCibleSiege(
    const NainEnginSiege& engin,
    const Enemy& ennemi,
    float dist,
    bool dansZoneProche
) {
    switch (engin.prioriteCible) {
        case PrioriteCibleSiege::PLUS_AVANCE:
            return static_cast<float>(ennemi.currentWaypointIndex) * 1000.0f
                 + (dansZoneProche ? 250.0f : 0.0f)
                 + ennemi.maxHealth * 0.05f;
        case PrioriteCibleSiege::PLUS_RESISTANT:
            return ennemi.maxHealth * 10.0f
                 + ennemi.health
                 + (dansZoneProche ? 150.0f : 0.0f);
        case PrioriteCibleSiege::PLUS_PROCHE: {
            const float invDist = std::max(0.0f, 2000.0f - dist);
            return invDist + (dansZoneProche ? 1000.0f : 0.0f);
        }
        case PrioriteCibleSiege::EQUILIBRE:
        default: {
            const float bonusProximite = dansZoneProche ? 160.0f : 0.0f;
            return ennemi.maxHealth
                 + static_cast<float>(ennemi.currentWaypointIndex) * 30.0f
                 + bonusProximite;
        }
    }
}

float NainCampaignSystem::ObtenirResistanceEnnemie(EnemyType type) {
    switch (type) {
        case EnemyType::BOSS:         return 0.55f;
        case EnemyType::GOLEM:        return 0.50f;
        case EnemyType::DRAGONNET:    return 0.30f;
        case EnemyType::ORC:          return 0.25f;
        case EnemyType::NECROMANCIEN: return 0.15f;
        case EnemyType::SHAMAN:       return 0.15f;
        case EnemyType::ASSASSIN:     return 0.10f;
        case EnemyType::ARAIGNEE:     return 0.10f;
        case EnemyType::GOBELIN:      return 0.05f;
        case EnemyType::SQUELETTE:    return 0.05f;
        case EnemyType::HARPYE:       return 0.0f;
    }
    return 0.0f;
}

void NainCampaignSystem::AppliquerDegatsEnnemi(Enemy& ennemi, float degatsBruts, float penetrationArmure) {
    if (!ennemi.active || ennemi.health <= 0.0f || degatsBruts <= 0.0f) return;
    const float resistanceBase = ObtenirResistanceEnnemie(ennemi.type);
    const float resistanceEffective = std::max(0.0f, resistanceBase * (1.0f - std::clamp(penetrationArmure, 0.0f, 1.0f)));
    const float degatsFinaux = degatsBruts * (1.0f - resistanceEffective);
    ennemi.health -= degatsFinaux;
    if (ennemi.health < 0.0f) {
        ennemi.health = 0.0f;
    }
    ennemi.hp = ennemi.health;
}

void NainCampaignSystem::AjouterTraineeFeuArquebuse(Vector2 depart, Vector2 arrivee, bool estTromblon) {
    if (traineesFeuArquebuse.size() > 120) {
        traineesFeuArquebuse.erase(traineesFeuArquebuse.begin(), traineesFeuArquebuse.begin() + 24);
    }
    TraineeFeuArquebuse t{};
    t.depart = depart;
    t.arrivee = arrivee;
    t.age = 0.0f;
    t.dureeMax = estTromblon ? 0.19f : 0.15f;
    t.epaisseurDebut = estTromblon ? 12.0f : 9.0f;
    t.epaisseurFin = estTromblon ? 3.0f : 1.8f;
    t.estTromblon = estTromblon;
    traineesFeuArquebuse.push_back(t);
}

void NainCampaignSystem::AjouterFumee(Vector2 pos, Vector2 vel, float rDebut, float rFin, float duree, Color couleur) {
    if (fumees.size() > 260) {
        fumees.erase(fumees.begin(), fumees.begin() + 40);
    }
    FumeeSiege f{};
    f.position = pos;
    f.vitesse = vel;
    f.rayonDebut = rDebut;
    f.rayonFin = rFin;
    f.age = 0.0f;
    f.dureeMax = std::max(0.08f, duree);
    f.couleur = couleur;
    fumees.push_back(f);
}

void NainCampaignSystem::AjouterOndeChoc(
    Vector2 centre,
    float rayonMax,
    float duree,
    Color couleur,
    bool avecFlash
) {
    if (ondesChoc.size() > 80) {
        ondesChoc.erase(ondesChoc.begin(), ondesChoc.begin() + 20);
    }
    OndeChocSiege onde{};
    onde.centre = centre;
    onde.rayonMax = std::max(10.0f, rayonMax);
    onde.age = 0.0f;
    onde.dureeMax = std::max(0.06f, duree);
    onde.couleur = couleur;
    onde.avecFlash = avecFlash;
    ondesChoc.push_back(onde);
}

void NainCampaignSystem::DeclencherScreenShake(float intensite, float duree) {
    shakeIntensite = std::max(shakeIntensite, intensite);
    shakeTimer = std::max(shakeTimer, duree);
}

void NainCampaignSystem::SpawnFumeeTir(const NainEnginSiege& engin, Vector2 directionTir) {
    const Vector2 bouche = Vector2Add(engin.position, Vector2Scale(directionTir, 18.0f));
    const Vector2 perp = { -directionTir.y, directionTir.x };

    if (engin.type == NainEnginSiegeType::CANON_BRONZE) {
        AjouterFumee(bouche, Vector2Add(Vector2Scale(directionTir, 30.0f), { 0.0f, -16.0f }), 7.0f, 22.0f, 0.55f, Fade(Color{ 225, 222, 215, 255 }, 0.80f));
        AjouterFumee(Vector2Add(bouche, Vector2Scale(perp, 8.0f)), { perp.x * 16.0f, -20.0f }, 5.0f, 16.0f, 0.45f, Fade(LIGHTGRAY, 0.68f));
        AjouterFumee(Vector2Add(bouche, Vector2Scale(perp, -8.0f)), { -perp.x * 16.0f, -20.0f }, 5.0f, 16.0f, 0.45f, Fade(LIGHTGRAY, 0.68f));
    } else if (engin.type == NainEnginSiegeType::BOMBARDES_SIEGE) {
        AjouterFumee(bouche, Vector2Add(Vector2Scale(directionTir, 36.0f), { 0.0f, -24.0f }), 10.0f, 32.0f, 0.80f, Fade(DARKGRAY, 0.88f));
        AjouterFumee(Vector2Add(bouche, Vector2Scale(perp, 12.0f)), { perp.x * 24.0f, -28.0f }, 8.0f, 26.0f, 0.70f, Fade(LIGHTGRAY, 0.76f));
        AjouterFumee(Vector2Add(bouche, Vector2Scale(perp, -12.0f)), { -perp.x * 24.0f, -28.0f }, 8.0f, 26.0f, 0.70f, Fade(LIGHTGRAY, 0.76f));
        AjouterFumee(engin.position, { 0.0f, -20.0f }, 9.0f, 24.0f, 0.65f, Fade(GRAY, 0.68f));
    } else if (engin.type == NainEnginSiegeType::TREBUCHET_NAIN) {
        AjouterFumee(bouche, { 0.0f, -20.0f }, 6.0f, 18.0f, 0.55f, Fade(Color{ 195, 188, 175, 255 }, 0.68f));
    } else {
        AjouterFumee(bouche, { 0.0f, -16.0f }, 5.0f, 14.0f, 0.45f, Fade(Color{ 190, 182, 168, 255 }, 0.58f));
    }
}

void NainCampaignSystem::SpawnFumeeImpact(const ProjectileNain& proj) {
    if (proj.type == NainProjectileType::OBUS_BOMBARDE) {
        AjouterFumee(proj.cible, { 0.0f, -26.0f }, 12.0f, 40.0f, 0.85f, Fade(DARKGRAY, 0.88f));
        AjouterFumee({ proj.cible.x - 16.0f, proj.cible.y }, { -18.0f, -20.0f }, 9.0f, 26.0f, 0.65f, Fade(LIGHTGRAY, 0.75f));
        AjouterFumee({ proj.cible.x + 16.0f, proj.cible.y }, { 18.0f, -20.0f }, 9.0f, 26.0f, 0.65f, Fade(LIGHTGRAY, 0.75f));
    } else if (proj.type == NainProjectileType::PIERRE_TREBUCHET) {
        AjouterFumee(proj.cible, { 0.0f, -22.0f }, 10.0f, 34.0f, 0.75f, Fade(Color{ 185, 178, 165, 255 }, 0.82f));
        AjouterFumee({ proj.cible.x, proj.cible.y - 8.0f }, { 0.0f, -30.0f }, 8.0f, 24.0f, 0.60f, Fade(GRAY, 0.70f));
    } else if (proj.type == NainProjectileType::BOULET_CANON) {
        AjouterFumee(proj.cible, { 0.0f, -18.0f }, 7.0f, 22.0f, 0.50f, Fade(Color{ 220, 216, 208, 255 }, 0.72f));
    } else if (proj.type == NainProjectileType::PIERRE_TIRAILLEUR) {
        AjouterFumee(proj.position, { 0.0f, -10.0f }, 3.0f, 9.0f, 0.25f, Fade(Color{ 170, 162, 148, 255 }, 0.50f));
    } else {
        AjouterFumee(proj.cible, { 0.0f, -16.0f }, 8.0f, 25.0f, 0.55f, Fade(Color{ 195, 188, 175, 255 }, 0.68f));
    }
}

void NainCampaignSystem::UpdateIngenieurs(float dt, const ModificateursSaisonniers& modSaison) {
    for (auto& ing : ingenieurs) {
        if (!ing.vivant) {
            ing.etatAnim = EtatAnimUniteNain::TOUCHE_MORT;
            continue;
        }
        if (ing.timerAnim > 0.0f) {
            ing.timerAnim = std::max(0.0f, ing.timerAnim - dt);
        }
        ing.enTravailSurEngin = false;

        if (ing.indexEnginAssigne >= 0 && static_cast<size_t>(ing.indexEnginAssigne) < enginsSiege.size()) {
            const NainEnginSiege& engin = enginsSiege[static_cast<size_t>(ing.indexEnginAssigne)];
            const Vector2 posteTravail = { engin.position.x - 24.0f, engin.position.y + 18.0f };
            if (!ing.enDeplacement && Vector2Distance(ing.position, posteTravail) > 10.0f) {
                ing.cibleDeplacement = posteTravail;
                ing.enDeplacement = true;
            }
        }

        if (ing.enDeplacement) {
            Vector2 delta = Vector2Subtract(ing.cibleDeplacement, ing.position);
            const float dist = Vector2Length(delta);
            const float pas = ing.vitesseDeplacement * modSaison.multVitesseInfanterie * dt;
            if (dist <= pas || dist <= 0.001f) {
                ing.position = ing.cibleDeplacement;
                ing.enDeplacement = false;
            } else {
                ing.position = Vector2Add(ing.position, Vector2Scale(delta, pas / dist));
            }
            ing.etatAnim = EtatAnimUniteNain::DEPLACEMENT;
        } else {
            bool travaille = false;
            if (ing.indexEnginAssigne >= 0 && static_cast<size_t>(ing.indexEnginAssigne) < enginsSiege.size()) {
                const NainEnginSiege& engin = enginsSiege[static_cast<size_t>(ing.indexEnginAssigne)];
                if (Vector2Distance(ing.position, engin.position) <= ing.rayonAction + 26.0f) {
                    ing.enTravailSurEngin = true;
                    travaille = true;
                }
            }
            ing.etatAnim = travaille ? EtatAnimUniteNain::RECHARGEMENT : EtatAnimUniteNain::REPOS;
        }
    }
}

void NainCampaignSystem::UpdateArbaletriers(
    EnemyManager& enemyManager,
    float dt,
    const ModificateursSaisonniers& modSaison
) {
    std::vector<Enemy>& ennemis = enemyManager.GetEnemies();
    for (auto& arb : arbaletriers) {
        if (arb.timerAnim > 0.0f) {
            arb.timerAnim = std::max(0.0f, arb.timerAnim - dt);
        }
        if (arb.cooldownRestant > 0.0f) {
            arb.cooldownRestant = std::max(0.0f, arb.cooldownRestant - dt);
        }
        if (arb.timerSalve > 0.0f) {
            arb.timerSalve = std::max(0.0f, arb.timerSalve - dt);
        }

        if (!cibleCliqueeActive) {
            if (arb.timerAnim <= 0.0f) {
                arb.etatAnim = EtatAnimUniteNain::REPOS;
            }
            continue;
        }

        const bool enCoursDeSalve = (arb.salveRestante > 0 && arb.salveRestante < arb.salveMax);
        if (!enCoursDeSalve && arb.cooldownRestant > 0.0f) {
            arb.etatAnim = EtatAnimUniteNain::RECHARGEMENT;
            continue;
        }
        if (enCoursDeSalve && arb.timerSalve > 0.0f) {
            arb.etatAnim = EtatAnimUniteNain::VISEE_TIR;
            continue;
        }

        const Enemy* cible = nullptr;
        float meilleureDistClic = 95.0f;
        for (const auto& e : ennemis) {
            if (!e.active || e.health <= 0.0f) continue;
            const float dUnite = Vector2Distance(arb.position, e.position);
            const float dClic = Vector2Distance(posCibleCliquee, e.position);
            if (dUnite <= arb.portee && dClic <= meilleureDistClic) {
                meilleureDistClic = dClic;
                cible = &e;
            }
        }

        if (cible != nullptr) {
            Vector2 dir = Vector2Subtract(cible->position, arb.position);
            const float len = Vector2Length(dir);
            if (len > 0.0001f) {
                dir = Vector2Scale(dir, 1.0f / len);
                ProjectileNain proj{};
                proj.depart = arb.position;
                proj.cible = cible->position;
                proj.position = arb.position;
                proj.direction = dir;
                proj.type = NainProjectileType::CARREAU_ARBALETE;
                proj.vitesse = (arb.type == NainArbaletrierType::ARBALETRIER_LOURD) ? 760.0f : 690.0f;
                proj.degats = arb.degats * modSaison.multDegats;
                proj.penetrationArmure = arb.penetrationArmure;
                proj.dureeVie = arb.portee / proj.vitesse + 0.15f;
                proj.estBalistiqueZone = false;
                proj.actif = true;
                projectiles.push_back(proj);

                arb.etatAnim = EtatAnimUniteNain::VISEE_TIR;
                arb.timerAnim = 0.18f;
                arb.salveRestante--;
                if (arb.salveRestante <= 0) {
                    arb.salveRestante = arb.salveMax;
                    arb.cooldownRestant = arb.tempsRecharge * modSaison.multRecharge;
                } else {
                    arb.timerSalve = arb.delaiEntreSalves * modSaison.multRecharge;
                }
            }
        } else if (arb.timerAnim <= 0.0f) {
            arb.etatAnim = EtatAnimUniteNain::REPOS;
        }
    }
}
void NainCampaignSystem::UpdateArquebusiers(
    EnemyManager& enemyManager,
    float dt,
    const ModificateursSaisonniers& modSaison
) {
    std::vector<Enemy>& ennemis = enemyManager.GetEnemies();

    for (auto& arq : arquebusiers) {
        if (arq.timerAnim > 0.0f) {
            arq.timerAnim = std::max(0.0f, arq.timerAnim - dt);
        }
        if (arq.cooldownRestant > 0.0f) {
            arq.cooldownRestant = std::max(0.0f, arq.cooldownRestant - dt);
        }

        if (!cibleCliqueeActive) {
            if (arq.timerAnim <= 0.0f) {
                arq.etatAnim = EtatAnimUniteNain::REPOS;
            }
            continue;
        }

        if (arq.cooldownRestant > 0.0f) {
            arq.etatAnim = (arq.timerAnim > 0.0f) ? EtatAnimUniteNain::VISEE_TIR : EtatAnimUniteNain::RECHARGEMENT;
            continue;
        }

        const Enemy* cible = nullptr;
        float meilleureDistClic = 95.0f;
        for (const auto& e : ennemis) {
            if (!e.active || e.health <= 0.0f) continue;
            const float dUnite = Vector2Distance(arq.position, e.position);
            const float dClic = Vector2Distance(posCibleCliquee, e.position);
            if (dUnite <= arq.portee && dClic <= meilleureDistClic) {
                meilleureDistClic = dClic;
                cible = &e;
            }
        }

        if (cible != nullptr) {
            Vector2 dirBase = Vector2Subtract(cible->position, arq.position);
            const float len = Vector2Length(dirBase);
            if (len > 0.0001f) {
                dirBase = Vector2Scale(dirBase, 1.0f / len);
                const bool estTromblon = (arq.type == NainArquebusierType::ARQUEBUSIER_TROMBLON);
                const Vector2 boucheCanon = Vector2Add(arq.position, Vector2Scale(dirBase, 14.0f));
                const int count = std::max(1, arq.nbProjectilesParTir);

                for (int k = 0; k < count; ++k) {
                    float offsetAngle = 0.0f;
                    if (count > 1 && arq.dispersionAngleRad > 0.0f) {
                        const float frac = static_cast<float>(k) / static_cast<float>(count - 1) - 0.5f;
                        offsetAngle = frac * arq.dispersionAngleRad;
                    }
                    const Vector2 dir = Vector2Rotate(dirBase, offsetAngle);
                    const Vector2 pointArrivee = Vector2Add(boucheCanon, Vector2Scale(dir, std::min(len, arq.portee)));

                    ProjectileNain proj{};
                    proj.depart = boucheCanon;
                    proj.cible = pointArrivee;
                    proj.position = boucheCanon;
                    proj.direction = dir;
                    proj.type = estTromblon
                        ? NainProjectileType::MITRAILLE_TROMBLON
                        : NainProjectileType::BALLE_ARQUEBUSE;
                    proj.vitesse = estTromblon ? 620.0f : 860.0f;
                    proj.degats = arq.degats * modSaison.multDegats;
                    proj.penetrationArmure = arq.penetrationArmure;
                    proj.dureeVie = arq.portee / proj.vitesse + 0.12f;
                    proj.estBalistiqueZone = false;
                    proj.actif = true;
                    projectiles.push_back(proj);

                    AjouterTraineeFeuArquebuse(boucheCanon, pointArrivee, estTromblon);
                }

                SpawnFumeeTir(
                    NainEnginSiege{
                        arq.position,
                        arq.position,
                        estTromblon ? NainEnginSiegeType::BOMBARDES_SIEGE : NainEnginSiegeType::CANON_BRONZE
                    },
                    dirBase
                );

                arq.etatAnim = EtatAnimUniteNain::VISEE_TIR;
                arq.timerAnim = 0.22f;
                arq.cooldownRestant = arq.tempsRecharge * modSaison.multRecharge;
            }
        } else if (arq.timerAnim <= 0.0f) {
            arq.etatAnim = EtatAnimUniteNain::REPOS;
        }
    }
}
void NainCampaignSystem::UpdateInfanterie(
    EnemyManager& enemyManager,
    float dt,
    const ModificateursSaisonniers& modSaison
) {
    std::vector<Enemy>& ennemis = enemyManager.GetEnemies();

    for (auto& unit : infanterie) {
        if (!unit.vivant) {
            unit.etatAnim = EtatAnimUniteNain::TOUCHE_MORT;
            continue;
        }

        if (unit.timerAnim > 0.0f) {
            unit.timerAnim = std::max(0.0f, unit.timerAnim - dt);
        }
        if (unit.cooldownAttaque > 0.0f) {
            unit.cooldownAttaque = std::max(0.0f, unit.cooldownAttaque - dt);
        }

        Enemy* ennemiProche = nullptr;
        float distEnnemiProche = unit.aOrdreAttaque ? 95.0f : 165.0f;

        if (cibleCliqueeActive) {
            for (auto& e : ennemis) {
                if (!e.active || e.health <= 0.0f) continue;
                if (Vector2Distance(posCibleCliquee, e.position) <= 52.0f) {
                    const float d = Vector2Distance(unit.position, e.position);
                    if (d <= 220.0f) {
                        distEnnemiProche = d;
                        ennemiProche = &e;
                        break;
                    }
                }
            }
        }

        if (ennemiProche == nullptr) {
            for (auto& e : ennemis) {
                if (!e.active || e.health <= 0.0f) continue;
                const float d = Vector2Distance(unit.position, e.position);
                if (d <= distEnnemiProche) {
                    distEnnemiProche = d;
                    ennemiProche = &e;
                }
            }
        }

        if (ennemiProche != nullptr && distEnnemiProche <= unit.rayonEngagement + ennemiProche->radius) {
            if (unit.cooldownAttaque <= 0.0f) {
                const float multSynergie = unit.enSoutienSiege ? 1.12f : 1.0f;
                AppliquerDegatsEnnemi(
                    *ennemiProche,
                    unit.degatsMelee * modSaison.multDegats * multSynergie,
                    unit.estBriseFer ? 0.35f : 0.15f
                );
                unit.cooldownAttaque = unit.tempsAttaque * modSaison.multRecharge;
                unit.etatAnim = EtatAnimUniteNain::VISEE_TIR;
                unit.timerAnim = 0.20f;
            } else if (unit.timerAnim <= 0.0f) {
                unit.etatAnim = EtatAnimUniteNain::REPOS;
            }
            continue;
        }

        Vector2 destination = unit.position;
        bool doitBouger = false;

        if (ennemiProche != nullptr) {
            destination = ennemiProche->position;
            doitBouger = true;
        } else if (unit.aOrdreAttaque) {
            const float distOrdre = Vector2Distance(unit.position, unit.cibleOrdre);
            if (distOrdre > 6.0f) {
                destination = unit.cibleOrdre;
                doitBouger = true;
            } else {
                unit.aOrdreAttaque = false;
            }
        } else if (unit.enSoutienSiege) {
            const float distEcran = Vector2Distance(unit.position, unit.cibleOrdre);
            if (distEcran > 8.0f) {
                destination = unit.cibleOrdre;
                doitBouger = true;
            }
        }

        if (doitBouger) {
            Vector2 delta = Vector2Subtract(destination, unit.position);
            const float dist = Vector2Length(delta);
            const float bonusVitesseSoutien = unit.enSoutienSiege ? 1.10f : 1.0f;
            const float pas = unit.vitesseDeplacement * modSaison.multVitesseInfanterie * bonusVitesseSoutien * dt;
            if (dist > 0.0001f) {
                if (dist <= pas) {
                    unit.position = destination;
                } else {
                    unit.position = Vector2Add(unit.position, Vector2Scale(delta, pas / dist));
                }
                unit.etatAnim = EtatAnimUniteNain::DEPLACEMENT;
            }
        } else if (unit.timerAnim <= 0.0f) {
            unit.etatAnim = EtatAnimUniteNain::REPOS;
        }
    }
}

void NainCampaignSystem::UpdateEnginsSiege(
    EnemyManager& enemyManager,
    float dt,
    const ModificateursSaisonniers& modSaison
) {
    std::vector<Enemy>& ennemis = enemyManager.GetEnemies();
    for (auto& engin : enginsSiege) {
        engin.aCibleVerrouillee = false;
        engin.enRotationVersCible = false;

        for (const auto& e : ennemis) {
            if (!e.active || e.health <= 0.0f) continue;
            if (Vector2Distance(engin.position, e.position) <= engin.porteeRapprochee) {
                engin.ennemiDansZoneProche = true;
                break;
            }
        }

        const float multSynergieRecharge = engin.soutenuParBriseFer ? 0.86f : (engin.soutenuParInfanterie ? 0.92f : 1.0f);
        const float multSynergieDegats = engin.soutenuParBriseFer ? 1.12f : (engin.soutenuParInfanterie ? 1.06f : 1.0f);
        const float multIngRecharge = engin.controleParIngenieur ? 0.80f : 1.0f;
        const float multIngDeploiement = engin.controleParIngenieur ? 0.75f : 1.0f;
        const float multIngDegats = engin.controleParIngenieur ? 1.10f : 1.0f;

        if (engin.enMouvementVersCible) {
            Vector2 delta = Vector2Subtract(engin.cibleMouvement, engin.position);
            const float dist = Vector2Length(delta);
            const float multVitesseIng = engin.controleParIngenieur ? 1.25f : 1.0f;
            const float pas = engin.vitesseMouvement * modSaison.multVitesseInfanterie * multVitesseIng * dt;
            if (dist <= pas || dist <= 0.001f) {
                engin.position = engin.cibleMouvement;
                engin.enMouvementVersCible = false;
            } else {
                engin.position = Vector2Add(engin.position, Vector2Scale(delta, pas / dist));
            }
            continue;
        }

        if (!engin.deployee) {
            if (engin.enRepositionnement && engin.timerRepositionnement > 0.0f) {
                engin.timerRepositionnement = std::max(0.0f, engin.timerRepositionnement - dt);
                continue;
            }
            engin.enRepositionnement = false;
            const float dureeDeploiementSaison = std::max(
                0.1f,
                engin.tempsDeploiement * modSaison.multDeploiement * multIngDeploiement
            );
            engin.timerDeploiement += dt;
            if (engin.timerDeploiement >= dureeDeploiementSaison) {
                engin.deployee = true;
                engin.timerDeploiement = dureeDeploiementSaison;
            }
            continue;
        }

        if (engin.cooldownTir > 0.0f) {
            engin.cooldownTir = std::max(0.0f, engin.cooldownTir - dt);
        }

        const Enemy* meilleureCible = nullptr;
        float meilleurScore = -1.0f;
        for (const auto& e : ennemis) {
            if (!e.active || e.health <= 0.0f) continue;
            const float dist = Vector2Distance(engin.position, e.position);
            const bool dansZoneProche = (dist <= engin.porteeRapprochee);
            const bool dansZoneStandard = (dist >= engin.porteeMin && dist <= engin.porteeMax);
            if (dansZoneProche || dansZoneStandard) {
                float score = CalculerScoreCibleSiege(engin, e, dist, dansZoneProche);
                if (cibleCliqueeActive && Vector2Distance(posCibleCliquee, e.position) <= 52.0f) {
                    score += 50000.0f;
                }
                if (score > meilleurScore) {
                    meilleurScore = score;
                    meilleureCible = &e;
                }
            }
        }

        bool aligneSurCible = false;
        if (meilleureCible != nullptr) {
            engin.aCibleVerrouillee = true;
            engin.posCibleVerrouillee = meilleureCible->position;
            const Vector2 deltaCible = Vector2Subtract(meilleureCible->position, engin.position);
            if (Vector2Length(deltaCible) > 0.0001f) {
                const float angleVoulu = std::atan2(deltaCible.y, deltaCible.x);
                const float vitesseRot = VitesseRotationEngin(engin.type) * (engin.controleParIngenieur ? 1.25f : 1.0f);
                engin.angleCible = TournerVersAngle(
                    engin.angleCible,
                    angleVoulu,
                    vitesseRot,
                    dt
                );
                const float ecartAngle = std::fabs(NormaliserAngleRad(angleVoulu - engin.angleCible));
                aligneSurCible = (ecartAngle <= SEUIL_ALIGNEMENT_TIR_RAD);
                engin.enRotationVersCible = !aligneSurCible;
            } else {
                aligneSurCible = true;
            }
        }

        if (engin.cooldownTir > 0.0f || !aligneSurCible || meilleureCible == nullptr) {
            continue;
        }

        Vector2 dirTir = Vector2Subtract(meilleureCible->position, engin.position);
        const float lenTir = Vector2Length(dirTir);
        if (lenTir > 0.0001f) {
            dirTir = Vector2Scale(dirTir, 1.0f / lenTir);
        } else {
            dirTir = { 1.0f, 0.0f };
        }

        ProjectileNain proj{};
        proj.depart = engin.position;
        proj.cible = meilleureCible->position;
        proj.position = engin.position;
        proj.direction = dirTir;
        proj.historiquePositions.push_back(proj.position);
        proj.progression = 0.0f;
        proj.rayonZone = engin.rayonZone;
        proj.degats = engin.degatsZone * modSaison.multDegats * multSynergieDegats * multIngDegats;
        proj.penetrationArmure = engin.penetrationArmure;
        proj.timerFumeeVol = 0.0f;
        proj.angleRotation = 0.0f;
        proj.estBalistiqueZone = true;
        proj.actif = true;
        switch (engin.type) {
            case NainEnginSiegeType::CATAPULTE_ROCHERS:
                proj.type = NainProjectileType::ROCHER_CATAPULTE;
                proj.dureeVol = 0.90f;
                proj.hauteurArc = 105.0f;
                break;
            case NainEnginSiegeType::TREBUCHET_NAIN:
                proj.type = NainProjectileType::PIERRE_TREBUCHET;
                proj.dureeVol = 1.30f;
                proj.hauteurArc = 185.0f;
                break;
            case NainEnginSiegeType::CANON_BRONZE:
                proj.type = NainProjectileType::BOULET_CANON;
                proj.dureeVol = 0.48f;
                proj.hauteurArc = 26.0f;
                break;
            case NainEnginSiegeType::BOMBARDES_SIEGE:
                proj.type = NainProjectileType::OBUS_BOMBARDE;
                proj.dureeVol = 1.05f;
                proj.hauteurArc = 125.0f;
                break;
        }
        projectiles.push_back(proj);
        SpawnFumeeTir(engin, dirTir);
        if (engin.type == NainEnginSiegeType::BOMBARDES_SIEGE) {
            DeclencherScreenShake(6.5f, 0.24f);
        } else if (engin.type == NainEnginSiegeType::TREBUCHET_NAIN) {
            DeclencherScreenShake(4.2f, 0.18f);
        } else if (engin.type == NainEnginSiegeType::CANON_BRONZE) {
            DeclencherScreenShake(2.2f, 0.10f);
        }
        engin.cooldownTir = engin.tempsRecharge * modSaison.multRecharge * multSynergieRecharge * multIngRecharge;
    }
}

void NainCampaignSystem::UpdateProjectiles(EnemyManager& enemyManager, float dt) {
    std::vector<Enemy>& ennemis = enemyManager.GetEnemies();
    for (auto& p : projectiles) {
        if (!p.actif) continue;
        if (!p.estBalistiqueZone) {
            p.dureeVie -= dt;
            if (p.dureeVie <= 0.0f) {
                p.actif = false;
                continue;
            }
            p.position = Vector2Add(p.position, Vector2Scale(p.direction, p.vitesse * dt));
            if (p.type == NainProjectileType::PIERRE_TIRAILLEUR) {
                p.angleRotation = NormaliserAngleRad(p.angleRotation + 16.0f * dt);
                const float distTotale = std::max(1.0f, Vector2Distance(p.depart, p.cible));
                const float distParcourue = std::clamp(Vector2Distance(p.depart, p.position), 0.0f, distTotale);
                const float tArc = distParcourue / distTotale;
                p.hauteurArc = std::sin(tArc * PI) * (p.hauteurArc > 0.0f ? p.hauteurArc : 14.0f);
            }
            for (auto& e : ennemis) {
                if (!e.active || e.health <= 0.0f) continue;
                const float rayonToucher = e.radius + 6.0f;
                if (Vector2Distance(p.position, e.position) <= rayonToucher) {
                    AppliquerDegatsEnnemi(e, p.degats, p.penetrationArmure);
                    if (p.type == NainProjectileType::PIERRE_TIRAILLEUR) {
                        SpawnFumeeImpact(p);
                    }
                    p.actif = false;
                    break;
                }
            }
        } else {
            p.progression += dt / std::max(0.05f, p.dureeVol);
            const float t = std::clamp(p.progression, 0.0f, 1.0f);
            p.position = Vector2Lerp(p.depart, p.cible, t);
            p.position.y -= std::sin(t * PI) * p.hauteurArc;
            p.angleRotation = NormaliserAngleRad(p.angleRotation + 11.0f * dt);
            p.historiquePositions.push_back(p.position);
            if (p.historiquePositions.size() > 24) {
                p.historiquePositions.erase(p.historiquePositions.begin());
            }

            p.timerFumeeVol -= dt;
            if (p.timerFumeeVol <= 0.0f && t < 0.95f) {
                if (p.type == NainProjectileType::OBUS_BOMBARDE) {
                    AjouterFumee(p.position, { 0.0f, -14.0f }, 6.0f, 18.0f, 0.45f, Fade(DARKGRAY, 0.65f));
                    p.timerFumeeVol = 0.06f;
                } else if (p.type == NainProjectileType::PIERRE_TREBUCHET) {
                    AjouterFumee(p.position, { 0.0f, -12.0f }, 5.0f, 15.0f, 0.42f, Fade(Color{ 185, 178, 165, 255 }, 0.55f));
                    p.timerFumeeVol = 0.07f;
                } else if (p.type == NainProjectileType::BOULET_CANON) {
                    AjouterFumee(p.position, { 0.0f, -8.0f }, 3.5f, 10.0f, 0.25f, Fade(Color{ 225, 220, 210, 255 }, 0.42f));
                    p.timerFumeeVol = 0.04f;
                } else {
                    AjouterFumee(p.position, { 0.0f, -10.0f }, 4.0f, 12.0f, 0.35f, Fade(Color{ 195, 188, 175, 255 }, 0.40f));
                    p.timerFumeeVol = 0.08f;
                }
            }

            if (t >= 1.0f) {
                SpawnFumeeImpact(p);
                Color colOnde = Color{ 190, 175, 150, 255 };
                float dureeOnde = 0.32f;
                bool avecFlash = true;
                if (p.type == NainProjectileType::OBUS_BOMBARDE) {
                    colOnde = Color{ 140, 134, 128, 255 };
                    dureeOnde = 0.44f;
                    avecFlash = true;
                    DeclencherScreenShake(5.0f, 0.20f);
                } else if (p.type == NainProjectileType::PIERRE_TREBUCHET) {
                    colOnde = Color{ 205, 196, 178, 255 };
                    dureeOnde = 0.38f;
                    avecFlash = true;
                    DeclencherScreenShake(3.0f, 0.14f);
                } else if (p.type == NainProjectileType::BOULET_CANON) {
                    colOnde = GOLD;
                    dureeOnde = 0.24f;
                    avecFlash = true;
                } else {
                    colOnde = Color{ 185, 170, 145, 255 };
                    dureeOnde = 0.30f;
                    avecFlash = false;
                }
                AjouterOndeChoc(p.cible, p.rayonZone, dureeOnde, colOnde, avecFlash);

                for (auto& e : ennemis) {
                    if (!e.active || e.health <= 0.0f) continue;
                    const float dist = Vector2Distance(p.cible, e.position);
                    if (dist <= p.rayonZone + e.radius) {
                        const float attenuation = 1.0f - 0.30f * std::clamp(dist / std::max(1.0f, p.rayonZone), 0.0f, 1.0f);
                        AppliquerDegatsEnnemi(e, p.degats * attenuation, p.penetrationArmure);
                    }
                }
                p.actif = false;
            }
        }
    }

    projectiles.erase(
        std::remove_if(projectiles.begin(), projectiles.end(), [](const ProjectileNain& p) { return !p.actif; }),
        projectiles.end()
    );
}

void NainCampaignSystem::UpdateTraineesFeuArquebuse(float dt) {
    for (auto& t : traineesFeuArquebuse) {
        t.age += dt;
    }
    traineesFeuArquebuse.erase(
        std::remove_if(traineesFeuArquebuse.begin(), traineesFeuArquebuse.end(), [](const TraineeFeuArquebuse& t) {
            return t.age >= t.dureeMax;
        }),
        traineesFeuArquebuse.end()
    );
}

void NainCampaignSystem::UpdateFumees(float dt) {
    for (auto& f : fumees) {
        f.age += dt;
        f.position = Vector2Add(f.position, Vector2Scale(f.vitesse, dt));
        f.vitesse = Vector2Scale(f.vitesse, std::max(0.0f, 1.0f - 1.8f * dt));
    }
    fumees.erase(
        std::remove_if(fumees.begin(), fumees.end(), [](const FumeeSiege& f) { return f.age >= f.dureeMax; }),
        fumees.end()
    );
}

void NainCampaignSystem::UpdateOndesChoc(float dt) {
    for (auto& onde : ondesChoc) {
        onde.age += dt;
    }
    ondesChoc.erase(
        std::remove_if(ondesChoc.begin(), ondesChoc.end(), [](const OndeChocSiege& o) {
            return o.age >= o.dureeMax;
        }),
        ondesChoc.end()
    );
}

void NainCampaignSystem::Update(const GameState& state, EnemyManager& enemyManager, float dt) {
    if (!state.IsNainCampaign()) {
        return;
    }
    if (cibleCliqueeActive) {
        timerCibleCliquee -= dt;
        if (timerCibleCliquee <= 0.0f) {
            EffacerOrdreTirCible();
        }
    }
    const ModificateursSaisonniers modSaison = ObtenirModificateursActifs();
    EvaluerSynergieSiegeInfanterie(enemyManager);
    UpdateIngenieurs(dt, modSaison);
    UpdateArbaletriers(enemyManager, dt, modSaison);
    UpdateArquebusiers(enemyManager, dt, modSaison);
    UpdateInfanterie(enemyManager, dt, modSaison);
    UpdateEnginsSiege(enemyManager, dt, modSaison);
    UpdateProjectiles(enemyManager, dt);
    UpdateTraineesFeuArquebuse(dt);
    UpdateFumees(dt);
    UpdateOndesChoc(dt);
    if (shakeTimer > 0.0f) {
        shakeTimer = std::max(0.0f, shakeTimer - dt);
        if (shakeTimer <= 0.0f) {
            shakeIntensite = 0.0f;
        }
    }
}
void NainCampaignSystem::DrawIndicateurSaison() const {
    const ModificateursSaisonniers mod = ObtenirModificateursActifs();
    const int x = 14;
    const int y = 14;
    const int w = 248;
    const int h = 24;
    DrawRectangle(x, y, w, h, Fade(BLACK, 0.72f));
    DrawRectangleLines(x, y, w, h, mod.couleurBadge);
    DrawText(mod.libelle, x + 10, y + 6, 12, mod.couleurBadge);
}

void NainCampaignSystem::DrawArbaletriers() const {
    const float temps = static_cast<float>(GetTime());
    for (size_t i = 0; i < arbaletriers.size(); ++i) {
        const auto& arb = arbaletriers[i];
        Color couleur = Color{ 125, 80, 45, 255 };
        Color bord = GOLD;
        if (arb.type == NainArbaletrierType::ARBALETRIER_LOURD) {
            couleur = Color{ 150, 65, 45, 255 };
            bord = GOLD;
        } else if (arb.type == NainArbaletrierType::ARBALETRIER_REPETITEUR) {
            couleur = Color{ 105, 95, 55, 255 };
            bord = YELLOW;
        }

        float offsetTir = 0.0f;
        float bobRepos = std::sin(temps * 4.0f + static_cast<float>(i) * 1.1f) * 1.0f;
        if (arb.etatAnim == EtatAnimUniteNain::VISEE_TIR && arb.timerAnim > 0.0f) {
            offsetTir = 3.0f;
        } else if (arb.etatAnim == EtatAnimUniteNain::RECHARGEMENT) {
            offsetTir = -1.5f;
        }

        DrawCircleV(arb.position, 13.0f, couleur);
        DrawCircleLinesV(arb.position, 13.0f, bord);
        DrawCircleV({ arb.position.x + offsetTir, arb.position.y - 4.0f + bobRepos }, 5.5f, SKYBLUE);

        if (arb.cooldownRestant > 0.0f && arb.tempsRecharge > 0.0f) {
            const float ratio = 1.0f - std::clamp(arb.cooldownRestant / arb.tempsRecharge, 0.0f, 1.0f);
            DrawRectangle(static_cast<int>(arb.position.x - 14.0f), static_cast<int>(arb.position.y - 22.0f), 28, 4, DARKGRAY);
            DrawRectangle(static_cast<int>(arb.position.x - 14.0f), static_cast<int>(arb.position.y - 22.0f), static_cast<int>(28.0f * ratio), 4, bord);
        }
    }
}

void NainCampaignSystem::DrawArquebusiers() const {
    const float temps = static_cast<float>(GetTime());
    for (size_t i = 0; i < arquebusiers.size(); ++i) {
        const auto& arq = arquebusiers[i];
        const bool estTromblon = (arq.type == NainArquebusierType::ARQUEBUSIER_TROMBLON);
        const Color couleur = estTromblon ? Color{ 130, 50, 50, 255 } : Color{ 85, 70, 55, 255 };
        const Color bord = estTromblon ? RED : WHITE;

        float recul = 0.0f;
        float bobRepos = std::sin(temps * 3.6f + static_cast<float>(i) * 1.4f) * 1.0f;
        if (arq.etatAnim == EtatAnimUniteNain::VISEE_TIR && arq.timerAnim > 0.0f) {
            recul = -3.5f;
        } else if (arq.etatAnim == EtatAnimUniteNain::RECHARGEMENT) {
            recul = -1.2f;
        }

        DrawCircleV(arq.position, 13.5f, couleur);
        DrawCircleLinesV(arq.position, 13.5f, bord);
        DrawCircleV({ arq.position.x + recul, arq.position.y - 4.0f + bobRepos }, 5.5f, GOLD);

        if (arq.cooldownRestant > 0.0f && arq.tempsRecharge > 0.0f) {
            const float ratio = 1.0f - std::clamp(arq.cooldownRestant / arq.tempsRecharge, 0.0f, 1.0f);
            DrawRectangle(static_cast<int>(arq.position.x - 14.0f), static_cast<int>(arq.position.y - 22.0f), 28, 4, DARKGRAY);
            DrawRectangle(static_cast<int>(arq.position.x - 14.0f), static_cast<int>(arq.position.y - 22.0f), static_cast<int>(28.0f * ratio), 4, GOLD);
        }
    }
}

void NainCampaignSystem::DrawInfanterie() const {
    const float temps = static_cast<float>(GetTime());
    for (size_t i = 0; i < infanterie.size(); ++i) {
        const auto& unit = infanterie[i];
        if (!unit.vivant) continue;
        const float rayon = unit.estBriseFer ? 15.0f : 12.0f;
        const Color couleur = unit.estBriseFer ? Color{ 95, 125, 165, 255 } : Color{ 165, 95, 55, 255 };

        float pasMarche = 0.0f;
        float frappeAvance = 0.0f;
        if (unit.etatAnim == EtatAnimUniteNain::DEPLACEMENT) {
            pasMarche = std::sin(temps * 14.0f + static_cast<float>(i)) * 2.2f;
        } else if (unit.etatAnim == EtatAnimUniteNain::VISEE_TIR && unit.timerAnim > 0.0f) {
            frappeAvance = 3.5f;
        }

        if (unit.enSoutienSiege) {
            DrawCircleLines(static_cast<int>(unit.position.x), static_cast<int>(unit.position.y), rayon + 4.0f, Fade(SKYBLUE, 0.65f));
        }
        DrawCircleV({ unit.position.x + frappeAvance, unit.position.y + pasMarche }, rayon, couleur);
        DrawCircleLinesV({ unit.position.x + frappeAvance, unit.position.y + pasMarche }, rayon, unit.estBriseFer ? GOLD : BLACK);

        if (unit.aOrdreAttaque) {
            DrawLineEx(unit.position, unit.cibleOrdre, 1.5f, Fade(YELLOW, 0.6f));
            DrawCircleLines(static_cast<int>(unit.cibleOrdre.x), static_cast<int>(unit.cibleOrdre.y), 8.0f, YELLOW);
        }
        if (unit.pv < unit.pvMax && unit.pvMax > 0.0f) {
            const float pct = std::clamp(unit.pv / unit.pvMax, 0.0f, 1.0f);
            const int x = static_cast<int>(unit.position.x - 15.0f);
            const int y = static_cast<int>(unit.position.y - rayon - 10.0f);
            DrawRectangle(x, y, 30, 4, BLACK);
            DrawRectangle(x, y, static_cast<int>(30.0f * pct), 4, GREEN);
        }
    }
}

void NainCampaignSystem::DrawIngenieurs() const {
    const float temps = static_cast<float>(GetTime());
    for (size_t i = 0; i < ingenieurs.size(); ++i) {
        const auto& ing = ingenieurs[i];
        if (!ing.vivant) continue;
        if (ing.enDeplacement) {
            DrawLineEx(ing.position, ing.cibleDeplacement, 1.5f, Fade(GOLD, 0.65f));
            DrawCircleLines(static_cast<int>(ing.cibleDeplacement.x), static_cast<int>(ing.cibleDeplacement.y), 7.0f, GOLD);
        }
        if (ing.indexEnginAssigne >= 0 && static_cast<size_t>(ing.indexEnginAssigne) < enginsSiege.size()) {
            const Vector2 posEngin = enginsSiege[static_cast<size_t>(ing.indexEnginAssigne)].position;
            DrawLineEx(ing.position, posEngin, 1.0f, Fade(LIME, 0.40f));
        }

        const float r = 12.0f;
        float animOffset = 0.0f;
        if (ing.etatAnim == EtatAnimUniteNain::DEPLACEMENT) {
            animOffset = std::sin(temps * 13.0f + static_cast<float>(i)) * 2.0f;
        } else if (ing.etatAnim == EtatAnimUniteNain::RECHARGEMENT) {
            animOffset = std::sin(temps * 18.0f + static_cast<float>(i)) * 1.6f;
        }

        DrawCircleV({ ing.position.x + animOffset, ing.position.y }, r, Color{ 195, 130, 45, 255 });
        DrawCircleLinesV({ ing.position.x + animOffset, ing.position.y }, r, ing.enTravailSurEngin ? LIME : GOLD);
        DrawCircleV({ ing.position.x + animOffset, ing.position.y - 3.0f }, 4.5f, YELLOW);
        DrawText(
            TextFormat("ING#%d", ing.id),
            static_cast<int>(ing.position.x - 13.0f),
            static_cast<int>(ing.position.y + r + 2.0f),
            9,
            GOLD
        );
    }
}

void NainCampaignSystem::DrawEnginsSiege() const {
    const float temps = static_cast<float>(GetTime());
    const ModificateursSaisonniers modSaison = ObtenirModificateursActifs();

    for (size_t i = 0; i < enginsSiege.size(); ++i) {
        const auto& engin = enginsSiege[i];
        const bool estSelectionne = (static_cast<int>(i) == enginSelectionneIndex);

        float rayon = 17.0f;
        Color couleur = Color{ 130, 75, 35, 255 };
        Color bord = GOLD;

        switch (engin.type) {
            case NainEnginSiegeType::CATAPULTE_ROCHERS:
                rayon = 17.0f;
                couleur = Color{ 135, 80, 38, 255 };
                bord = GOLD;
                break;
            case NainEnginSiegeType::TREBUCHET_NAIN:
                rayon = 20.0f;
                couleur = Color{ 110, 62, 32, 255 };
                bord = GOLD;
                break;
            case NainEnginSiegeType::CANON_BRONZE:
                rayon = 17.5f;
                couleur = Color{ 145, 110, 45, 255 };
                bord = YELLOW;
                break;
            case NainEnginSiegeType::BOMBARDES_SIEGE:
                rayon = 21.0f;
                couleur = Color{ 68, 72, 82, 255 };
                bord = Color{ 190, 180, 165, 255 };
                break;
        }

        if (estSelectionne) {
            DrawCircleLines(static_cast<int>(engin.position.x), static_cast<int>(engin.position.y), rayon + 12.0f, Fade(GOLD, 0.85f));
        }

        if (engin.enMouvementVersCible) {
            DrawLineEx(engin.position, engin.cibleMouvement, 1.5f, Fade(SKYBLUE, 0.70f));
            DrawCircleLines(static_cast<int>(engin.cibleMouvement.x), static_cast<int>(engin.cibleMouvement.y), 9.0f, SKYBLUE);
        }

        const Color colZoneProche = engin.ennemiDansZoneProche
            ? Fade(GOLD, 0.36f)
            : Fade(SKYBLUE, 0.16f);
        DrawDashedCircle(engin.position, engin.porteeRapprochee, 44, colZoneProche);

        if (engin.soutenuParInfanterie) {
            const Color colSoutien = engin.soutenuParBriseFer ? Fade(GOLD, 0.36f) : Fade(SKYBLUE, 0.28f);
            DrawCircleLines(static_cast<int>(engin.position.x), static_cast<int>(engin.position.y), rayon + 9.0f, colSoutien);
        }

        if (engin.controleParIngenieur) {
            DrawCircleLines(static_cast<int>(engin.position.x), static_cast<int>(engin.position.y), rayon + 6.5f, Fade(LIME, 0.65f));
        }

        if (engin.enRepositionnement) {
            const float anneauR = rayon + 6.0f + std::sin(temps * 7.0f) * 2.0f;
            DrawCircleLines(static_cast<int>(engin.position.x), static_cast<int>(engin.position.y), anneauR, Fade(YELLOW, 0.80f));
        } else if (engin.aCibleVerrouillee) {
            const Color colLock = engin.enRotationVersCible ? Fade(YELLOW, 0.45f) : Fade(Color{ 210, 195, 165, 255 }, 0.45f);
            DrawLineEx(engin.position, engin.posCibleVerrouillee, 1.25f, colLock);
            DrawCircleLines(
                static_cast<int>(engin.posCibleVerrouillee.x),
                static_cast<int>(engin.posCibleVerrouillee.y),
                11.0f,
                colLock
            );
            if (engin.enRotationVersCible) {
                const float arcR = rayon + 5.0f;
                DrawCircleSectorLines(
                    engin.position,
                    arcR,
                    (engin.angleCible - 0.35f) * RAD2DEG,
                    (engin.angleCible + 0.35f) * RAD2DEG,
                    8,
                    YELLOW
                );
            }
        }

        if (!engin.deployee) {
            couleur.a = 175;
        }

        float angle = engin.angleCible;
        const float multSynergieRecharge = engin.soutenuParBriseFer ? 0.86f : (engin.soutenuParInfanterie ? 0.92f : 1.0f);
        const float multIngRecharge = engin.controleParIngenieur ? 0.80f : 1.0f;
        const float rechargeEffective = std::max(
            0.1f,
            engin.tempsRecharge * modSaison.multRecharge * multSynergieRecharge * multIngRecharge
        );

        const float rechargeRatio = (rechargeEffective > 0.0f)
            ? std::clamp(1.0f - (engin.cooldownTir / rechargeEffective), 0.0f, 1.0f)
            : 1.0f;

        const float reculFactor = (engin.deployee && engin.cooldownTir > 0.0f && rechargeRatio < 0.18f)
            ? (1.0f - (rechargeRatio / 0.18f))
            : 0.0f;

        float reculPx = 0.0f;
        float scaleX = 1.0f;
        float scaleY = 1.0f;
        Vector2 drawPos = engin.position;

        if (!engin.deployee) {
            const float pulse = 0.85f + 0.15f * std::sin(temps * 8.0f);
            scaleX = pulse;
            scaleY = pulse;
        } else if (engin.type == NainEnginSiegeType::CATAPULTE_ROCHERS) {
            const float tension = (rechargeRatio > 0.75f) ? ((rechargeRatio - 0.75f) / 0.25f) * 0.25f : 0.0f;
            scaleX = 1.0f + tension - 0.18f * reculFactor;
            scaleY = 1.0f - tension * 0.5f + 0.15f * reculFactor;
            reculPx = 5.0f * reculFactor;
        } else if (engin.type == NainEnginSiegeType::TREBUCHET_NAIN) {
            angle = NormaliserAngleRad(angle + std::sin(temps * 2.2f + static_cast<float>(i) * 1.3f) * 0.18f);
            scaleY = 1.0f + 0.16f * std::sin(temps * 3.0f);
            reculPx = 4.0f * reculFactor;
        } else if (engin.type == NainEnginSiegeType::CANON_BRONZE) {
            reculPx = 8.0f * reculFactor;
            scaleX = 1.0f - 0.12f * reculFactor;
        } else if (engin.type == NainEnginSiegeType::BOMBARDES_SIEGE) {
            const float chargeVib = (rechargeRatio > 0.82f) ? std::sin(temps * 45.0f) * 2.2f : 0.0f;
            drawPos.x += chargeVib;
            drawPos.y += std::cos(temps * 38.0f) * 1.5f;
            reculPx = 11.0f * reculFactor;
            scaleX = 1.0f + 0.10f * reculFactor;
            scaleY = 1.0f + 0.14f * reculFactor;
        }

        drawPos.x -= std::cos(angle) * reculPx;
        drawPos.y -= std::sin(angle) * reculPx;

        DrawOrientedSiegeTriangle(
            drawPos,
            rayon,
            angle,
            scaleX,
            scaleY,
            couleur,
            engin.deployee ? bord : GOLD
        );

        if (reculFactor > 0.15f &&
            (engin.type == NainEnginSiegeType::CANON_BRONZE ||
             engin.type == NainEnginSiegeType::BOMBARDES_SIEGE)) {
            const Vector2 muzzle = {
                drawPos.x + std::cos(angle) * (rayon * 1.35f),
                drawPos.y + std::sin(angle) * (rayon * 1.35f)
            };
            DrawOrientedSiegeTriangle(muzzle, rayon * 0.45f, angle, 1.2f, 0.8f, YELLOW, GOLD);
        }

        const Color colPrio = CouleurPrioriteCible(engin.prioriteCible);
        DrawText(
            TextFormat("#%zu %s%s", i + 1, CodePrioriteCible(engin.prioriteCible), (engin.indexIngenieurAssigne >= 0) ? " +ING" : ""),
            static_cast<int>(engin.position.x - 18.0f),
            static_cast<int>(engin.position.y + rayon + 3.0f),
            10,
            colPrio
        );

        if (!engin.deployee) {
            const float multIngDeploiement = engin.controleParIngenieur ? 0.75f : 1.0f;
            const float repMax = std::max(0.1f, engin.tempsRepositionnement * modSaison.multDeploiement * multIngDeploiement);
            const float depMax = std::max(0.1f, engin.tempsDeploiement * modSaison.multDeploiement * multIngDeploiement);
            if (engin.enRepositionnement) {
                const float pct = 1.0f - std::clamp(engin.timerRepositionnement / repMax, 0.0f, 1.0f);
                DrawRectangle(static_cast<int>(engin.position.x - 18.0f), static_cast<int>(engin.position.y - rayon - 11.0f), 36, 5, BLACK);
                DrawRectangle(static_cast<int>(engin.position.x - 18.0f), static_cast<int>(engin.position.y - rayon - 11.0f), static_cast<int>(36.0f * pct), 5, YELLOW);
            } else {
                const float pct = std::clamp(engin.timerDeploiement / depMax, 0.0f, 1.0f);
                DrawRectangle(static_cast<int>(engin.position.x - 18.0f), static_cast<int>(engin.position.y - rayon - 11.0f), 36, 5, BLACK);
                DrawRectangle(static_cast<int>(engin.position.x - 18.0f), static_cast<int>(engin.position.y - rayon - 11.0f), static_cast<int>(36.0f * pct), 5, GOLD);
            }
        } else if (engin.cooldownTir > 0.0f) {
            const float pct = 1.0f - std::clamp(engin.cooldownTir / rechargeEffective, 0.0f, 1.0f);
            DrawRectangle(static_cast<int>(engin.position.x - 18.0f), static_cast<int>(engin.position.y - rayon - 11.0f), 36, 5, BLACK);
            DrawRectangle(static_cast<int>(engin.position.x - 18.0f), static_cast<int>(engin.position.y - rayon - 11.0f), static_cast<int>(36.0f * pct), 5, GOLD);
        }
    }
}

void NainCampaignSystem::DrawProjectiles() const {
    for (const auto& p : projectiles) {
        if (!p.actif) continue;

        if (!p.estBalistiqueZone) {
            if (p.type == NainProjectileType::CARREAU_ARBALETE) {
                const Vector2 queue = Vector2Subtract(p.position, Vector2Scale(p.direction, 18.0f));
                const Vector2 pointe = Vector2Add(p.position, Vector2Scale(p.direction, 8.0f));
                DrawLineEx(queue, pointe, 3.0f, Color{ 225, 232, 240, 255 });
                DrawCircleV(pointe, 2.5f, GOLD);
            } else if (p.type == NainProjectileType::PIERRE_TIRAILLEUR) {
                const Vector2 posVisuelle = { p.position.x, p.position.y - p.hauteurArc };
                DrawPoly(posVisuelle, 5, 5.5f, p.angleRotation, Color{ 155, 145, 132, 255 });
                DrawCircleLines(static_cast<int>(posVisuelle.x), static_cast<int>(posVisuelle.y), 5.5f, DARKGRAY);
            } else {
                const Vector2 queue = Vector2Subtract(p.position, Vector2Scale(p.direction, 11.0f));
                DrawLineEx(queue, p.position, 2.0f, Fade(Color{ 210, 205, 195, 255 }, 0.55f));
                DrawCircleV(p.position, (p.type == NainProjectileType::BALLE_ARQUEBUSE) ? 3.2f : 2.5f, Color{ 65, 62, 60, 255 });
            }
            continue;
        }

        const float t = std::clamp(p.progression, 0.0f, 1.0f);
        const Vector2 posSol = Vector2Lerp(p.depart, p.cible, t);
        const float hauteurActuelle = std::sin(t * PI) * p.hauteurArc;
        const float echelleOmbre = std::clamp(1.0f - (hauteurActuelle / 240.0f) * 0.45f, 0.55f, 1.0f);
        const float rayonOmbre = ((p.type == NainProjectileType::PIERRE_TREBUCHET || p.type == NainProjectileType::OBUS_BOMBARDE) ? 8.5f : 6.0f) * echelleOmbre;
        DrawCircleV(posSol, rayonOmbre, Fade(BLACK, 0.28f));

        for (size_t k = 1; k < p.historiquePositions.size(); ++k) {
            const float ratio = static_cast<float>(k) / static_cast<float>(p.historiquePositions.size());
            float epaisseur = 2.6f * ratio;
            Color colTrainee = Fade(Color{ 175, 165, 150, 255 }, 0.14f + 0.26f * ratio);

            if (p.type == NainProjectileType::BOULET_CANON) {
                epaisseur = 3.6f * ratio;
                colTrainee = Fade(Color{ 225, 222, 215, 255 }, 0.18f + 0.36f * ratio);
            } else if (p.type == NainProjectileType::PIERRE_TREBUCHET) {
                epaisseur = 3.2f * ratio;
                colTrainee = Fade(Color{ 190, 182, 168, 255 }, 0.14f + 0.26f * ratio);
            } else if (p.type == NainProjectileType::OBUS_BOMBARDE) {
                epaisseur = 5.2f * ratio;
                colTrainee = Fade(Color{ 95, 92, 88, 255 }, 0.20f + 0.42f * ratio);
            }

            DrawLineEx(p.historiquePositions[k - 1], p.historiquePositions[k], epaisseur, colTrainee);
        }

        if (t < 0.14f &&
            (p.type == NainProjectileType::BOULET_CANON || p.type == NainProjectileType::OBUS_BOMBARDE)) {
            const float rFlash = (p.type == NainProjectileType::OBUS_BOMBARDE) ? 14.0f : 10.0f;
            const float atten = 1.0f - (t / 0.14f);
            DrawCircleV(p.depart, rFlash * atten, Fade(Color{ 255, 235, 175, 255 }, 0.65f * atten));
        }

        if (p.type == NainProjectileType::BOULET_CANON) {
            const float rBoulet = 6.0f;
            DrawCircleV(p.position, rBoulet, Color{ 42, 40, 38, 255 });
            DrawCircleLinesV(p.position, rBoulet, Color{ 25, 24, 23, 255 });
            DrawCircleV({ p.position.x - 1.8f, p.position.y - 1.8f }, 1.7f, Color{ 165, 162, 155, 255 });
        } else if (p.type == NainProjectileType::PIERRE_TREBUCHET) {
            const float rPierre = 9.0f;
            const Vector2 p0 = Vector2Add(p.position, Vector2Rotate({ rPierre, 0.0f }, p.angleRotation));
            const Vector2 p1 = Vector2Add(p.position, Vector2Rotate({ 0.0f, rPierre * 0.85f }, p.angleRotation));
            const Vector2 p2 = Vector2Add(p.position, Vector2Rotate({ -rPierre * 0.95f, 0.2f }, p.angleRotation));
            const Vector2 p3 = Vector2Add(p.position, Vector2Rotate({ -0.2f, -rPierre * 0.90f }, p.angleRotation));

            DrawTriangle(p0, p1, p2, Color{ 165, 157, 142, 255 });
            DrawTriangle(p0, p2, p3, Color{ 132, 125, 112, 255 });
            DrawLineEx(p0, p1, 1.4f, Color{ 55, 52, 48, 255 });
            DrawLineEx(p1, p2, 1.4f, Color{ 55, 52, 48, 255 });
            DrawLineEx(p2, p3, 1.4f, Color{ 55, 52, 48, 255 });
            DrawLineEx(p3, p0, 1.4f, Color{ 55, 52, 48, 255 });
        } else if (p.type == NainProjectileType::OBUS_BOMBARDE) {
            const float rObus = 8.8f;
            DrawCircleV(p.position, rObus, Color{ 48, 46, 45, 255 });
            DrawCircleLinesV(p.position, rObus, Color{ 20, 20, 20, 255 });
            DrawCircleV({ p.position.x - 2.0f, p.position.y - 2.0f }, 2.0f, Color{ 130, 126, 120, 255 });
            const Vector2 meche = Vector2Subtract(p.position, Vector2Scale(p.direction, rObus + 2.0f));
            DrawCircleV(meche, 2.2f, Color{ 235, 175, 70, 220 });
        } else {
            const float rRocher = 6.8f;
            DrawCircleV(p.position, rRocher, Color{ 148, 138, 122, 255 });
            DrawCircleLinesV(p.position, rRocher, Color{ 62, 58, 52, 255 });
            DrawCircleV({ p.position.x - 1.5f, p.position.y - 1.5f }, 1.8f, Color{ 178, 168, 152, 255 });
        }
    }
}

void NainCampaignSystem::DrawTraineesFeuArquebuse() const {
    for (const auto& t : traineesFeuArquebuse) {
        const float ratio = std::clamp(1.0f - (t.age / std::max(0.01f, t.dureeMax)), 0.0f, 1.0f);
        if (ratio <= 0.0f) continue;

        constexpr int segments = 10;
        for (int i = 0; i < segments; ++i) {
            const float f0 = static_cast<float>(i) / static_cast<float>(segments);
            const float f1 = static_cast<float>(i + 1) / static_cast<float>(segments);

            const Vector2 p0 = Vector2Lerp(t.depart, t.arrivee, f0);
            const Vector2 p1 = Vector2Lerp(t.depart, t.arrivee, f1);

            const float epaisseurBase = Lerp(t.epaisseurDebut, t.epaisseurFin, f0);
            const float epaisseur = std::max(1.5f, epaisseurBase * ratio * (t.estTromblon ? 1.35f : 1.0f));

            Color couleur = (f0 < 0.25f)
                ? Color{ 255, 240, 150, static_cast<unsigned char>(255 * ratio) }
                : Color{ 255, 110, 25, static_cast<unsigned char>(235 * ratio) };

            DrawLineEx(p0, p1, epaisseur, couleur);
        }

        DrawCircleV(t.depart, (t.estTromblon ? 14.0f : 10.5f) * ratio, Color{ 255, 245, 180, static_cast<unsigned char>(240 * ratio) });
        DrawCircleV(t.depart, (t.estTromblon ? 7.5f : 5.5f) * ratio, WHITE);
    }
}

void NainCampaignSystem::DrawOndesChoc() const {
    for (const auto& onde : ondesChoc) {
        const float t = std::clamp(onde.age / std::max(0.01f, onde.dureeMax), 0.0f, 1.0f);
        const float easeOut = 1.0f - (1.0f - t) * (1.0f - t);
        const float rayonActuel = std::max(4.0f, onde.rayonMax * easeOut);
        const float alpha = 1.0f - t;

        if (onde.avecFlash && t < 0.35f) {
            const float flashAlpha = (1.0f - (t / 0.35f)) * 0.45f;
            DrawCircleV(onde.centre, onde.rayonMax * 0.65f, Fade(YELLOW, flashAlpha));
        }

        Color colCercle = onde.couleur;
        colCercle.a = static_cast<unsigned char>(std::clamp(alpha * 230.0f, 0.0f, 255.0f));
        DrawCircleLines(
            static_cast<int>(onde.centre.x),
            static_cast<int>(onde.centre.y),
            rayonActuel,
            colCercle
        );
        if (rayonActuel > 12.0f) {
            Color colInterne = onde.couleur;
            colInterne.a = static_cast<unsigned char>(std::clamp(alpha * 120.0f, 0.0f, 255.0f));
            DrawCircleLines(
                static_cast<int>(onde.centre.x),
                static_cast<int>(onde.centre.y),
                rayonActuel * 0.72f,
                colInterne
            );
        }
    }
}

void NainCampaignSystem::DrawFumees() const {
    for (const auto& f : fumees) {
        const float t = std::clamp(f.age / std::max(0.01f, f.dureeMax), 0.0f, 1.0f);
        const float rayon = Lerp(f.rayonDebut, f.rayonFin, t);
        const float alpha = (1.0f - t) * (static_cast<float>(f.couleur.a) / 255.0f);
        Color col = f.couleur;
        col.a = static_cast<unsigned char>(std::clamp(alpha * 255.0f, 0.0f, 255.0f));
        DrawCircleV(f.position, rayon, col);
    }
}

void NainCampaignSystem::Draw(const GameState& state) const {
    if (!state.IsNainCampaign()) {
        return;
    }
    DrawArbaletriers();
    DrawArquebusiers();
    DrawInfanterie();
    DrawEnginsSiege();
    DrawIngenieurs();
    DrawProjectiles();
    DrawTraineesFeuArquebuse();
    DrawOndesChoc();
    DrawFumees();
    DrawIndicateurSaison();
}

void NainCampaignSystem::DrawModuleRecrutementAtelier(
    Rectangle zoneAtelier,
    int orDispo,
    int boisDispo,
    int pierreDispo,
    Rectangle* outBoutonRecruterIng
) const {
    const CoutIngenieurUI cout = ObtenirCoutIngenieurUI();
    const int idxCible = TrouverEnginSansIngenieur(enginSelectionneIndex);
    const bool peutPayer = (orDispo >= cout.coutOr && boisDispo >= cout.coutBois && pierreDispo >= cout.coutPierre);
    const bool aPlaceEngin = (idxCible >= 0);
    const bool recrutementPossible = (peutPayer && aPlaceEngin);

    const float barW = std::min(560.0f, zoneAtelier.width - 36.0f);
    const float barH = 34.0f;
    const float bx = zoneAtelier.x + 18.0f;
    const float by = zoneAtelier.y + zoneAtelier.height - barH - 12.0f;

    DrawRectangleRounded({ bx, by, barW, barH }, 0.18f, 6, Fade(Color{ 48, 30, 14, 255 }, 0.96f));
    DrawRectangleRoundedLines({ bx, by, barW, barH }, 0.18f, 6, recrutementPossible ? GOLD : GRAY);

    const char* texteCible = aPlaceEngin
        ? TextFormat("Ingenieur pour #%d %s", idxCible + 1, NomCourtEnginSiege(enginsSiege[static_cast<size_t>(idxCible)].type))
        : (enginsSiege.empty() ? "Recrutez d'abord un engin [1-4]" : "Tous les engins ont un ingenieur");

    DrawText(
        TextFormat("%s | Bois:%d Pierre:%d Or:%d", texteCible, cout.coutBois, cout.coutPierre, cout.coutOr),
        static_cast<int>(bx + 10.0f),
        static_cast<int>(by + 10.0f),
        11,
        recrutementPossible ? WHITE : LIGHTGRAY
    );

    const Rectangle btnRect{ bx + barW - 148.0f, by + 5.0f, 138.0f, barH - 10.0f };
    if (outBoutonRecruterIng != nullptr) {
        *outBoutonRecruterIng = btnRect;
    }

    DrawRectangleRounded(
        btnRect,
        0.2f,
        6,
        recrutementPossible ? Color{ 198, 136, 24, 255 } : Color{ 70, 62, 54, 255 }
    );
    DrawRectangleRoundedLines(btnRect, 0.2f, 6, recrutementPossible ? GOLD : GRAY);
    DrawText(
        "Recruter Ing [5]",
        static_cast<int>(btnRect.x + 14.0f),
        static_cast<int>(btnRect.y + 6.0f),
        11,
        recrutementPossible ? BLACK : LIGHTGRAY
    );
}

bool NainCampaignSystem::DessinerEtGererRecrutementIngenieurInterface(
    Rectangle zoneInterfaceSiege,
    int& orJoueur,
    int& boisJoueur,
    int& pierreJoueur,
    Vector2 souris,
    bool clicGauchePresse,
    const char** outMessageStatut
) {
    const CoutIngenieurUI coutIng = ObtenirCoutIngenieurUI();

    int idxCible = -1;
    if (enginSelectionneIndex >= 0 && static_cast<size_t>(enginSelectionneIndex) < enginsSiege.size()) {
        if (enginsSiege[static_cast<size_t>(enginSelectionneIndex)].indexIngenieurAssigne < 0) {
            idxCible = enginSelectionneIndex;
        }
    }
    if (idxCible < 0) {
        idxCible = TrouverEnginSansIngenieur(-1);
    }

    const bool aEnginCible = (idxCible >= 0 && static_cast<size_t>(idxCible) < enginsSiege.size());
    const bool aRessources = (orJoueur >= coutIng.coutOr &&
                              boisJoueur >= coutIng.coutBois &&
                              pierreJoueur >= coutIng.coutPierre);
    const bool recrutementDispo = (aEnginCible && aRessources);

    const float largeurBloc = std::min(520.0f, zoneInterfaceSiege.width - 32.0f);
    const float hauteurBloc = 36.0f;
    const float xBloc = zoneInterfaceSiege.x + 16.0f;
    const float yBloc = zoneInterfaceSiege.y + zoneInterfaceSiege.height - hauteurBloc - 12.0f;

    const Rectangle fondBloc = { xBloc, yBloc, largeurBloc, hauteurBloc };
    const Rectangle btnRecruter = { xBloc + largeurBloc - 154.0f, yBloc + 4.0f, 146.0f, hauteurBloc - 8.0f };

    DrawRectangleRounded(fondBloc, 0.16f, 6, Fade(Color{ 42, 26, 12, 255 }, 0.96f));
    DrawRectangleRoundedLines(fondBloc, 0.16f, 6, recrutementDispo ? GOLD : GRAY);

    const char* texteCible = aEnginCible
        ? TextFormat("Ingenieur #%d (%s) | B:%d P:%d O:%d",
                     idxCible + 1,
                     NomCourtEnginSiege(enginsSiege[static_cast<size_t>(idxCible)].type),
                     coutIng.coutBois,
                     coutIng.coutPierre,
                     coutIng.coutOr)
        : (enginsSiege.empty()
            ? "Recrutez un engin [1-4] d'abord"
            : "Tous les engins ont leur ingenieur (1 max/engin)");

    DrawText(
        texteCible,
        static_cast<int>(xBloc + 10.0f),
        static_cast<int>(yBloc + 11.0f),
        11,
        recrutementDispo ? RAYWHITE : LIGHTGRAY
    );

    DrawRectangleRounded(
        btnRecruter,
        0.18f,
        6,
        recrutementDispo ? Color{ 205, 138, 22, 255 } : Color{ 68, 58, 48, 255 }
    );
    DrawRectangleRoundedLines(btnRecruter, 0.18f, 6, recrutementDispo ? GOLD : GRAY);
    DrawText(
        "Recruter Ing [5]",
        static_cast<int>(btnRecruter.x + 16.0f),
        static_cast<int>(btnRecruter.y + 7.0f),
        12,
        recrutementDispo ? BLACK : LIGHTGRAY
    );

    const bool clicBouton = clicGauchePresse && CheckCollisionPointRec(souris, btnRecruter);
    const bool toucheCinq = IsKeyPressed(KEY_FIVE);
    if (clicBouton || toucheCinq) {
        if (!aEnginCible) {
            if (outMessageStatut) {
                *outMessageStatut = enginsSiege.empty()
                    ? "Construisez d'abord un engin de siege"
                    : "Chaque engin a deja son ingenieur";
            }
            return false;
        }
        if (!aRessources) {
            if (outMessageStatut) {
                *outMessageStatut = "Ressources insuffisantes pour recruter l'ingenieur";
            }
            return false;
        }
        if (RecruterIngenieurPourEngin(idxCible)) {
            orJoueur -= coutIng.coutOr;
            boisJoueur -= coutIng.coutBois;
            pierreJoueur -= coutIng.coutPierre;
            if (outMessageStatut) {
                *outMessageStatut = TextFormat(
                    "Ingenieur assigne a l'engin #%d (%s)",
                    idxCible + 1,
                    NomCourtEnginSiege(enginsSiege[static_cast<size_t>(idxCible)].type)
                );
            }
            return true;
        }
    }
    return false;
}