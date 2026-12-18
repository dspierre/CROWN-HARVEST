//
// Created by pmboulnois on 17/12/2026.
//
#include "ElvenTreantSystem.h"
#include <algorithm>
#include <cmath>

namespace {
// Valeurs d'equilibrage, a ajuster
constexpr float kPorteeDetection = 220.0f;
constexpr float kPorteeAttaque = 55.0f;
constexpr float kRayonZone = 95.0f;
constexpr float kRechargeCapacite = 9.0f;
constexpr float kDegatsContactParSeconde = 18.0f; // par ennemi au contact

float Distance(Vector2 a, Vector2 b) {
    return std::hypot(a.x - b.x, a.y - b.y);
}

bool Vivant(const Enemy& e) {
    return e.active && e.health > 0.0f;
}

// La recompense et la suppression restent gerees par main.cpp
void Blesser(Enemy& e, float degats) {
    e.health = std::max(0.0f, e.health - degats);
}
} // namespace

void ElvenTreantSystem::Clear() {
    m_treants.clear();
    m_zones.clear();
    m_nextId = 1;
}

bool ElvenTreantSystem::CanAfford(ElvenTreantType type, int gold, int ether, int wood, int stoneOrSap) const {
    const ElvenTreantCost& c = ElvenTreantDatabase::GetInfo(type).cost;
    return gold >= c.gold && ether >= c.ether && wood >= c.wood && stoneOrSap >= c.stoneOrSap;
}

bool ElvenTreantSystem::SummonTreant(ElvenTreantType type, Vector2 pos, int& gold, int& ether, int& wood, int& stoneOrSap) {
    if (!CanAfford(type, gold, ether, wood, stoneOrSap)) {
        return false;
    }
    const ElvenTreantInfo& info = ElvenTreantDatabase::GetInfo(type);
    gold -= info.cost.gold;
    ether -= info.cost.ether;
    wood -= info.cost.wood;
    stoneOrSap -= info.cost.stoneOrSap;

    ElvenTreantInstance inst;
    inst.id = m_nextId++;
    inst.type = type;
    inst.position = pos;
    inst.hp = info.maxHp;
    inst.maxHp = info.maxHp;
    inst.abilityCooldown = 2.0f;
    inst.animPhase = static_cast<float>(inst.id) * 0.9f;
    inst.rooted = (type == ElvenTreantType::TREANT_BASTION); // immobile
    m_treants.push_back(inst);
    return true;
}

void ElvenTreantSystem::Update(float dt, float speedMultiplier, std::vector<Enemy>& enemies) {
    // Zones actives : degats sur la duree
    for (auto& z : m_zones) {
        const float actif = std::min(dt, z.remaining);
        for (auto& e : enemies) {
            if (Vivant(e) && Distance(z.position, e.position) <= kRayonZone) {
                Blesser(e, z.dps * actif);
            }
        }
        z.remaining -= dt;
    }
    m_zones.erase(std::remove_if(m_zones.begin(), m_zones.end(),
        [](const Zone& z) { return z.remaining <= 0.0f; }), m_zones.end());

    for (auto& t : m_treants) {
        const ElvenTreantInfo& info = ElvenTreantDatabase::GetInfo(t.type);
        t.animPhase += dt * 2.2f;
        t.attackCooldown = std::max(0.0f, t.attackCooldown - dt);
        t.abilityCooldown = std::max(0.0f, t.abilityCooldown - dt);

        // Degats subis
        for (const auto& e : enemies) {
            if (Vivant(e) && Distance(t.position, e.position) <= kPorteeAttaque) {
                t.hp -= kDegatsContactParSeconde * (1.0f - info.physicalArmor) * dt;
            }
        }
        if (t.hp <= 0.0f) {
            continue;
        }

        Enemy* cible = nullptr;
        float meilleure = kPorteeDetection;
        for (auto& e : enemies) {
            if (!Vivant(e)) continue;
            const float d = Distance(t.position, e.position);
            if (d <= meilleure) {
                meilleure = d;
                cible = &e;
            }
        }
        if (cible == nullptr) continue;

        if (meilleure > kPorteeAttaque) {
            if (!t.rooted) {
                const float pas = std::min(info.moveSpeed * speedMultiplier * dt, meilleure - kPorteeAttaque);
                t.position.x += (cible->position.x - t.position.x) / meilleure * pas;
                t.position.y += (cible->position.y - t.position.y) / meilleure * pas;
            }
        } else if (t.attackCooldown <= 0.0f && info.attacksPerSecond > 0.0f) {
            Blesser(*cible, info.baseDamage);
            t.attackCooldown = 1.0f / info.attacksPerSecond;
        }

        // Capacite : impact immediat + zone ralentissante
        if (t.abilityCooldown <= 0.0f && Distance(t.position, cible->position) <= kRayonZone) {
            const Vector2 centre = cible->position;
            for (auto& e : enemies) {
                if (Vivant(e) && Distance(centre, e.position) <= kRayonZone) {
                    Blesser(e, info.directAbilityDamage);
                }
            }
            m_zones.push_back(Zone{ centre, info.zoneDuration, info.zoneDps, info.slowFactor });
            t.abilityCooldown = kRechargeCapacite;
        }
    }

    m_treants.erase(std::remove_if(m_treants.begin(), m_treants.end(),
        [](const ElvenTreantInstance& t) { return t.hp <= 0.0f; }), m_treants.end());
}

float ElvenTreantSystem::GetSlowMultiplier(Vector2 enemyPos) const {
    float slow = 0.0f; // les zones ne se cumulent pas : la plus forte gagne
    for (const auto& z : m_zones) {
        if (Distance(z.position, enemyPos) <= kRayonZone) {
            slow = std::max(slow, z.slow);
        }
    }
    return 1.0f - slow;
}

void ElvenTreantSystem::DrawSingleTreant(const ElvenTreantInstance& t) const {
    const float sway = std::sin(t.animPhase) * 2.5f;
    const float pulse = 0.5f + 0.5f * std::sin(t.animPhase * 1.6f);

    Color barkColor{ 92, 66, 44, 255 };
    Color foliageColor{ 64, 138, 76, 255 };
    Color accentColor{ 88, 225, 210, 255 };

    float radius = 24.0f;
    if (t.type == ElvenTreantType::TREANT_ETHER) {
        barkColor = Color{ 168, 162, 152, 255 };
        foliageColor = Color{ 150, 225, 235, 255 };
        accentColor = Color{ 110, 240, 255, static_cast<unsigned char>(160 + pulse * 95) };
        radius = 22.0f;
    } else if (t.type == ElvenTreantType::TREANT_BASTION) {
        barkColor = Color{ 74, 52, 34, 255 };
        foliageColor = Color{ 52, 112, 58, 255 };
        accentColor = Color{ 235, 175, 65, static_cast<unsigned char>(150 + pulse * 105) };
        radius = 29.0f;
    } else if (t.type == ElvenTreantType::TREANT_ESTUAIRES) {
        barkColor = Color{ 68, 86, 72, 255 };
        foliageColor = Color{ 68, 156, 128, 255 };
        accentColor = Color{ 72, 205, 195, static_cast<unsigned char>(150 + pulse * 105) };
        radius = 25.0f;
    }

    DrawEllipse(static_cast<int>(t.position.x), static_cast<int>(t.position.y + radius * 0.65f),
                radius * 1.15f, radius * 0.45f, Color{ 0, 0, 0, 95 });
    DrawCircle(static_cast<int>(t.position.x - radius * 0.65f), static_cast<int>(t.position.y + radius * 0.45f), radius * 0.35f, barkColor);
    DrawCircle(static_cast<int>(t.position.x + radius * 0.65f), static_cast<int>(t.position.y + radius * 0.45f), radius * 0.35f, barkColor);

    Rectangle body{ t.position.x - radius * 0.65f + sway * 0.4f, t.position.y - radius * 0.85f,
                    radius * 1.3f, radius * 1.45f };
    DrawRectangleRounded(body, 0.35f, 8, barkColor);

    DrawCircle(static_cast<int>(t.position.x + sway), static_cast<int>(t.position.y - radius * 1.1f), radius * 0.85f, foliageColor);
    DrawCircle(static_cast<int>(t.position.x - radius * 0.55f + sway), static_cast<int>(t.position.y - radius * 0.85f), radius * 0.55f, foliageColor);
    DrawCircle(static_cast<int>(t.position.x + radius * 0.55f + sway), static_cast<int>(t.position.y - radius * 0.85f), radius * 0.55f, foliageColor);
    DrawCircle(static_cast<int>(t.position.x + sway * 0.4f), static_cast<int>(t.position.y - radius * 0.2f), 5.0f, accentColor);

    const float barW = radius * 2.0f;
    const float barH = 6.0f;
    const float barX = t.position.x - barW * 0.5f;
    const float barY = t.position.y - radius * 2.15f;
    const float hpRatio = (t.maxHp > 0.0f) ? std::clamp(t.hp / t.maxHp, 0.0f, 1.0f) : 0.0f;

    DrawRectangle(static_cast<int>(barX), static_cast<int>(barY), static_cast<int>(barW), static_cast<int>(barH), Color{ 25, 25, 25, 210 });
    DrawRectangle(static_cast<int>(barX), static_cast<int>(barY), static_cast<int>(barW * hpRatio), static_cast<int>(barH), Color{ 95, 215, 115, 255 });
}

void ElvenTreantSystem::Draw() const {
    for (const auto& z : m_zones) {
        DrawCircle(static_cast<int>(z.position.x), static_cast<int>(z.position.y), kRayonZone, Color{ 90, 220, 190, 45 });
    }
    for (const auto& t : m_treants) {
        DrawSingleTreant(t);
    }
}
