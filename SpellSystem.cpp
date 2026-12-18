#include "SpellSystem.h"

#include <algorithm>
#include <cmath>

namespace {

constexpr int kTransmutationGoldGain = 75;

float GetSpellRadiusFallback(SpellType type) {
    switch (type) {
        case SpellType::METEORES:           return 120.0f;
        case SpellType::BLIZZARD:           return 110.0f;
        case SpellType::BOUCLIER_ARCANIQUE: return 130.0f;
        case SpellType::TRANSMUTATION_OR:   return 75.0f;
        case SpellType::SPECTRE:            return 70.0f;
        case SpellType::CHAINE_ECLAIRS:     return 95.0f;
        case SpellType::VORTEX:             return 115.0f;
        case SpellType::MUR_FEU:            return 95.0f;
        case SpellType::HATE_ARCANIQUE:    return 130.0f;
        case SpellType::MALEDICTION:        return 85.0f;
        case SpellType::BRUME:              return 115.0f;
        case SpellType::PUITS_GRAVITE:      return 140.0f;
        case SpellType::INVERSION_TEMPORELLE: return 150.0f;
        case SpellType::SIPHON_VITAL:       return 105.0f;
        case SpellType::NOVA_CRYOGENIQUE:   return 125.0f;
        case SpellType::ESSAIM_SPECTRAL:    return 105.0f;
        case SpellType::RUNE_RESONANCE:     return 90.0f;
        case SpellType::FIREBALL:           return 75.0f;
        default:                            return 80.0f;
    }
}

float GetSpellDurationFallback(SpellType type, const SpellInfo* info) {
    if (info != nullptr && info->duration > 0.0f) {
        return info->duration;
    }
    switch (type) {
        case SpellType::METEORES:           return 0.85f;
        case SpellType::TRANSMUTATION_OR:   return 0.90f;
        case SpellType::CHAINE_ECLAIRS:     return 0.55f;
        case SpellType::INVERSION_TEMPORELLE: return 0.75f;
        case SpellType::SIPHON_VITAL:       return 0.85f;
        case SpellType::FIREBALL:           return 0.50f;
        default:                            return 1.0f;
    }
}

} // namespace

SpellSystem::SpellSystem() {
    Reset();
}

void SpellSystem::Reset() {
    mageCount = 0;
    remainingCooldowns.fill(0.0f);
    activeEffects.clear();
}

void SpellSystem::SetMageCount(int count) {
    mageCount = std::clamp(count, 0, MaxMages);
}

void SpellSystem::AddMage(int delta) {
    mageCount = std::clamp(mageCount + delta, 0, MaxMages);
}

void SpellSystem::UnlockMage() {
    mageCount = MaxMages;
}

int SpellSystem::GetMageCount() const {
    return mageCount;
}

bool SpellSystem::HasMage() const {
    return mageCount >= 1;
}

bool SpellSystem::IsReady(SpellType type) const {
    if (type == SpellType::COUNT) {
        return false;
    }
    const int idx = static_cast<int>(type);
    if (idx < 0 || idx >= SpellCount) {
        return false;
    }
    return remainingCooldowns[idx] <= 0.0f;
}

float SpellSystem::GetRemainingCooldown(SpellType type) const {
    if (type == SpellType::COUNT) {
        return 0.0f;
    }
    const int idx = static_cast<int>(type);
    if (idx < 0 || idx >= SpellCount) {
        return 0.0f;
    }
    return std::max(0.0f, remainingCooldowns[idx]);
}

float SpellSystem::GetCooldownRemaining(SpellType spell) {
    return GetRemainingCooldown(spell);
}

void SpellSystem::SetCooldownRemaining(SpellType spell, float cooldown_timer) {
    if (spell == SpellType::COUNT) {
        return;
    }
    const int idx = static_cast<int>(spell);
    if (idx >= 0 && idx < SpellCount) {
        remainingCooldowns[idx] = std::max(0.0f, cooldown_timer);
    }
}

bool SpellSystem::CanAfford(SpellType type, int gold, int stone, int wood, int food) const {
    const SpellInfo* info = SpellSystemDetail::TryGetSpellInfo(type);
    if (info == nullptr) {
        return false;
    }
    return gold >= info->cost.gold &&
           stone >= info->cost.stone &&
           wood >= info->cost.wood &&
           food >= info->cost.food;
}

void SpellSystem::ApplySpellEffect(
    SpellType type,
    Vector2 targetPos,
    int& outGoldGain,
    std::string* outMessage
) {
    const SpellInfo* info = SpellSystemDetail::TryGetSpellInfo(type);
    ActiveSpellEffect effect{};
    effect.type = type;
    effect.position = targetPos;
    effect.origin = { targetPos.x - 160.0f, targetPos.y - 220.0f };
    effect.radius = (info != nullptr && info->radius > 0.0f) ? info->radius : GetSpellRadiusFallback(type);
    effect.duration = GetSpellDurationFallback(type, info);
    effect.elapsed = 0.0f;
    effect.chainPoints = (type == SpellType::CHAINE_ECLAIRS) ? 5 : 0;
    effect.directDamageApplied = false;
    effect.instantEffectApplied = false;

    if (type == SpellType::TRANSMUTATION_OR) {
        outGoldGain += kTransmutationGoldGain;
        if (outMessage != nullptr) {
            *outMessage = "Transmutation d'Or : +75 or";
        }
    } else if (outMessage != nullptr) {
        if (info != nullptr && !info->name.empty()) {
            *outMessage = info->name + " lance !";
        } else {
            *outMessage = "Sort lance !";
        }
    }

    activeEffects.push_back(effect);
}

bool SpellSystem::TryCastSpell(
    SpellType type,
    Vector2 targetPos,
    int& gold,
    int& stone,
    int& wood,
    int& food,
    int& outGoldGain,
    std::string* outMessage
) {
    outGoldGain = 0;

    if (type == SpellType::COUNT) {
        if (outMessage != nullptr) {
            *outMessage = "Aucun sort selectionne";
        }
        return false;
    }

    if (!HasMage()) {
        if (outMessage != nullptr) {
            *outMessage = "Magicien absent (0/1)";
        }
        return false;
    }

    if (!IsReady(type)) {
        if (outMessage != nullptr) {
            *outMessage = "Sort en cours de recharge";
        }
        return false;
    }

    const SpellInfo* info = SpellSystemDetail::TryGetSpellInfo(type);
    if (info == nullptr) {
        if (outMessage != nullptr) {
            *outMessage = "Donnees du sort introuvables";
        }
        return false;
    }

    if (!CanAfford(type, gold, stone, wood, food)) {
        if (outMessage != nullptr) {
            *outMessage = "Ressources insuffisantes";
        }
        return false;
    }

    gold -= info->cost.gold;
    stone -= info->cost.stone;
    wood -= info->cost.wood;
    food -= info->cost.food;

    const int idx = static_cast<int>(type);
    remainingCooldowns[idx] = std::max(0.0f, info->cooldown);

    ApplySpellEffect(type, targetPos, outGoldGain, outMessage);
    return true;
}

void SpellSystem::Update(float dt) {
    const float clampedDt = std::max(0.0f, dt);

    for (float& cd : remainingCooldowns) {
        if (cd > 0.0f) {
            cd = std::max(0.0f, cd - clampedDt);
        }
    }

    for (ActiveSpellEffect& effect : activeEffects) {
        effect.elapsed += clampedDt;
    }

    activeEffects.erase(
        std::remove_if(
            activeEffects.begin(),
            activeEffects.end(),
            [](const ActiveSpellEffect& e) {
                return e.duration <= 0.0f || e.elapsed >= e.duration;
            }
        ),
        activeEffects.end()
    );
}

const std::vector<ActiveSpellEffect>& SpellSystem::GetActiveEffects() const {
    return activeEffects;
}

std::vector<ActiveSpellEffect>& SpellSystem::GetMutableActiveEffects() {
    return activeEffects;
}

void SpellSystem::DrawTargetingPreview(SpellType selectedSpell, Vector2 mousePos) const {
    if (selectedSpell == SpellType::COUNT) {
        return;
    }

    const SpellInfo* info = SpellSystemDetail::TryGetSpellInfo(selectedSpell);
    const float radius = (info != nullptr && info->radius > 0.0f)
        ? info->radius
        : GetSpellRadiusFallback(selectedSpell);

    const bool canCastNow = HasMage() && IsReady(selectedSpell);
    const Color ringColor = canCastNow
        ? Color{ 120, 225, 255, 190 }
        : Color{ 235, 95, 95, 170 };
    const Color fillColor = canCastNow
        ? Color{ 120, 225, 255, 35 }
        : Color{ 235, 95, 95, 28 };

    DrawCircle(static_cast<int>(mousePos.x), static_cast<int>(mousePos.y), radius, fillColor);
    DrawCircleLines(static_cast<int>(mousePos.x), static_cast<int>(mousePos.y), radius, ringColor);
}

void SpellSystem::DrawCooldownOnSlot(SpellType type, Rectangle slot) const {
    if (!HasMage()) {
        DrawRectangleRec(slot, Color{ 20, 24, 34, 150 });
        DrawText("0/1", static_cast<int>(slot.x + slot.width * 0.5f) - 12,
                 static_cast<int>(slot.y + slot.height * 0.5f) - 8, 14, LIGHTGRAY);
        return;
    }

    const float rem = GetRemainingCooldown(type);
    if (rem <= 0.0f) {
        return;
    }

    DrawRectangleRec(slot, Color{ 18, 22, 32, 165 });
    const char* label = TextFormat("%.1fs", rem);
    const int tw = MeasureText(label, 14);
    DrawText(
        label,
        static_cast<int>(slot.x + (slot.width - static_cast<float>(tw)) * 0.5f),
        static_cast<int>(slot.y + (slot.height - 14.0f) * 0.5f),
        14,
        Color{ 255, 220, 115, 255 }
    );
}

void SpellSystem::DrawAnimations() const {
    using namespace SpellSystemDetail;

    for (const ActiveSpellEffect& e : activeEffects) {
        const float dur = std::max(0.01f, e.duration);
        const float t = std::clamp(e.elapsed / dur, 0.0f, 1.0f);
        const unsigned char alpha = static_cast<unsigned char>((1.0f - t) * 200.0f);

        switch (e.type) {
            case SpellType::METEORES: {
                const float fallT = std::min(1.0f, t / 0.65f);
                const Vector2 meteorPos = {
                    e.origin.x + (e.position.x - e.origin.x) * fallT,
                    e.origin.y + (e.position.y - e.origin.y) * fallT
                };
                if (t < 0.65f) {
                    DrawCircleV(meteorPos, 16.0f, Color{ 255, 110, 25, 240 });
                    DrawCircleV(meteorPos, 7.0f, Color{ 255, 235, 130, 255 });
                } else {
                    const float shockT = (t - 0.65f) / 0.35f;
                    DrawCircleLines(
                        static_cast<int>(e.position.x),
                        static_cast<int>(e.position.y),
                        e.radius * shockT,
                        Color{ 255, 130, 40, alpha }
                    );
                }
                break;
            }
            case SpellType::BLIZZARD:
            case SpellType::NOVA_CRYOGENIQUE: {
                DrawCircle(
                    static_cast<int>(e.position.x),
                    static_cast<int>(e.position.y),
                    e.radius * 0.65f,
                    Color{ 120, 210, 255, static_cast<unsigned char>(alpha * 0.35f) }
                );
                DrawCircleLines(
                    static_cast<int>(e.position.x),
                    static_cast<int>(e.position.y),
                    e.radius,
                    Color{ 170, 235, 255, alpha }
                );
                break;
            }
            case SpellType::BOUCLIER_ARCANIQUE: {
                DrawRing(
                    e.position,
                    e.radius * 0.45f,
                    e.radius * 0.52f,
                    0.0f,
                    360.0f,
                    28,
                    Color{ 110, 190, 255, alpha }
                );
                break;
            }
            case SpellType::TRANSMUTATION_OR: {
                const float riseY = e.position.y - t * 45.0f;
                DrawCircleLines(
                    static_cast<int>(e.position.x),
                    static_cast<int>(riseY),
                    22.0f + t * 25.0f,
                    Color{ 255, 215, 80, alpha }
                );
                DrawText(
                    "+75 Or",
                    static_cast<int>(e.position.x) - 24,
                    static_cast<int>(riseY) - 10,
                    18,
                    Color{ 255, 225, 100, static_cast<unsigned char>(std::min(255, alpha + 55)) }
                );
                break;
            }
            case SpellType::SPECTRE:
            case SpellType::ESSAIM_SPECTRAL: {
                const int count = (e.type == SpellType::ESSAIM_SPECTRAL) ? 5 : 1;
                for (int i = 0; i < count; ++i) {
                    const float angle = t * 6.0f + (static_cast<float>(i) * (2.0f * kPi / static_cast<float>(count)));
                    const float px = e.position.x + std::cos(angle) * (e.radius * 0.45f);
                    const float py = e.position.y + std::sin(angle) * (e.radius * 0.35f);
                    DrawCircleV({ px, py }, 10.0f, Color{ 165, 190, 255, alpha });
                }
                break;
            }
            case SpellType::CHAINE_ECLAIRS: {
                Vector2 prev = e.origin;
                const int steps = std::max(1, e.chainPoints);
                for (int i = 0; i < steps; ++i) {
                    const float ang = static_cast<float>(i) * 1.25f + t * 8.0f;
                    const Vector2 next = {
                        e.position.x + std::cos(ang) * (e.radius * 0.5f),
                        e.position.y + std::sin(ang) * (e.radius * 0.5f)
                    };
                    DrawLineEx(prev, next, 3.0f, Color{ 150, 225, 255, alpha });
                    DrawCircleV(next, 6.0f, Color{ 220, 245, 255, alpha });
                    prev = next;
                }
                break;
            }
            case SpellType::VORTEX:
            case SpellType::PUITS_GRAVITE: {
                const float rot = t * 10.0f;
                for (int ring = 1; ring <= 3; ++ring) {
                    const float r = (e.radius / 3.0f) * static_cast<float>(ring) * (1.0f - 0.35f * t);
                    DrawCircleLines(
                        static_cast<int>(e.position.x + std::cos(rot + ring) * 6.0f),
                        static_cast<int>(e.position.y + std::sin(rot + ring) * 6.0f),
                        std::max(6.0f, r),
                        Color{ 175, 110, 255, alpha }
                    );
                }
                break;
            }
            case SpellType::MUR_FEU: {
                DrawRectangle(
                    static_cast<int>(e.position.x - e.radius),
                    static_cast<int>(e.position.y - 16.0f),
                    static_cast<int>(e.radius * 2.0f),
                    32,
                    Color{ 255, 95, 30, static_cast<unsigned char>(alpha * 0.5f) }
                );
                break;
            }
            case SpellType::RUNE_RESONANCE: {
                DrawCircleLines(
                    static_cast<int>(e.position.x),
                    static_cast<int>(e.position.y),
                    e.radius * 0.6f,
                    Color{ 255, 180, 60, alpha }
                );
                DrawCircleLines(
                    static_cast<int>(e.position.x),
                    static_cast<int>(e.position.y),
                    e.radius * 0.3f,
                    Color{ 255, 110, 60, alpha }
                );
                break;
            }
            default: {
                DrawCircleLines(
                    static_cast<int>(e.position.x),
                    static_cast<int>(e.position.y),
                    e.radius * (0.4f + 0.6f * t),
                    Color{ 220, 220, 255, alpha }
                );
                break;
            }
        }
    }
}