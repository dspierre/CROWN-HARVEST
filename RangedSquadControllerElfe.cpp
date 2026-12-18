//
// Created by pmboulnois on 08/12/2026.
//
#include "RangedSquadControllerElfe.h"
#include <algorithm>
#include <cmath>

namespace {
float Distance(Vector2 a, Vector2 b) {
    return std::hypot(b.x - a.x, b.y - a.y);
}

Rectangle MakeNormalizedRect(Vector2 a, Vector2 b) {
    const float x = std::min(a.x, b.x);
    const float y = std::min(a.y, b.y);
    const float w = std::abs(b.x - a.x);
    const float h = std::abs(b.y - a.y);
    return { x, y, w, h };
}
} // namespace

void ElfRangedSquadController::SpawnUnit(ElfRangedUnitType type, Vector2 spawnPos, Vector2* rallyPoint) {
    const auto& all = ElfRangedUnitDatabase::GetAllUnits();
    const size_t idx = std::min(static_cast<size_t>(type), all.size() - 1);
    const auto& info = all[idx];

    ElfControlledArcher u;
    u.id = nextId_++;
    u.type = info.type;
    u.position = spawnPos;
    u.active = true;
    u.selected = true;
    u.maxHealth = info.isElite ? 160.0f : (idx == 1 ? 120.0f : 95.0f);
    u.health = u.maxHealth;
    u.moveSpeed = info.isElite ? 150.0f : (idx == 1 ? 135.0f : 175.0f);

    const float minRange = info.isElite ? 950.0f : (idx == 1 ? 260.0f : 190.0f);
    u.range = std::max(minRange, info.stats.range);

    u.attackCooldown = info.stats.attackCooldown;
    u.attackTimer = 0.0f;
    u.damage = info.stats.damage;
    u.armorPenetration = info.stats.armorPenetration;

    if (rallyPoint != nullptr) {
        const float angle = static_cast<float>(u.id) * 0.85f;
        const float offset = 18.0f;
        u.moveTarget = {
            rallyPoint->x + std::cos(angle) * offset,
            rallyPoint->y + std::sin(angle) * offset
        };
        u.hasMoveOrder = true;
        u.isRetreating = false;
    }

    units_.push_back(u);
}

void ElfRangedSquadController::OrderMoveSelected(Vector2 worldPos) {
    int index = 0;
    for (auto& u : units_) {
        if (!u.active || !u.selected) continue;
        const float angle = static_cast<float>(index) * 0.75f;
        const float spread = index == 0 ? 0.0f : 22.0f;
        u.moveTarget = {
            worldPos.x + std::cos(angle) * spread,
            worldPos.y + std::sin(angle) * spread
        };
        u.hasMoveOrder = true;
        u.isRetreating = false;
        ++index;
    }
}

void ElfRangedSquadController::OrderStepBackSelected(Vector2 referencePos, float distance) {
    for (auto& u : units_) {
        if (!u.active || !u.selected) continue;
        float dx = u.position.x - referencePos.x;
        float dy = u.position.y - referencePos.y;
        float len = std::hypot(dx, dy);
        if (len < 0.001f) {
            dx = -1.0f;
            dy = 0.0f;
            len = 1.0f;
        } else {
            dx /= len;
            dy /= len;
        }
        u.moveTarget = {
            u.position.x + dx * distance,
            u.position.y + dy * distance
        };
        u.hasMoveOrder = true;
        u.isRetreating = true;
    }
}

void ElfRangedSquadController::OrderRetreatSelected() {
    if (!hasRetreatPoint_) return;
    int index = 0;
    for (auto& u : units_) {
        if (!u.active || !u.selected) continue;
        const float angle = static_cast<float>(index) * 0.8f;
        u.moveTarget = {
            retreatPoint_.x + std::cos(angle) * 20.0f,
            retreatPoint_.y + std::sin(angle) * 20.0f
        };
        u.hasMoveOrder = true;
        u.isRetreating = true;
        ++index;
    }
}

void ElfRangedSquadController::UpdateSelection(Vector2 mouse) {
    if (IsKeyPressed(KEY_A)) {
        for (auto& u : units_) {
            if (u.active) u.selected = true;
        }
        return;
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        isDraggingSelect_ = true;
        dragStart_ = mouse;
        dragCurrent_ = mouse;
    }

    if (isDraggingSelect_) {
        dragCurrent_ = mouse;
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            const Rectangle box = MakeNormalizedRect(dragStart_, dragCurrent_);
            const bool isClick = (box.width < 6.0f && box.height < 6.0f);
            const bool additive = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);

            if (!additive) {
                for (auto& u : units_) {
                    u.selected = false;
                }
            }

            if (isClick) {
                for (auto& u : units_) {
                    if (!u.active) continue;
                    if (CheckCollisionPointCircle(mouse, u.position, 18.0f)) {
                        u.selected = true;
                        break;
                    }
                }
            } else {
                for (auto& u : units_) {
                    if (!u.active) continue;
                    if (CheckCollisionPointRec(u.position, box)) {
                        u.selected = true;
                    }
                }
            }

            isDraggingSelect_ = false;
        }
    }
}

void ElfRangedSquadController::UpdateMovement(float dt, Vector2 mouse) {
    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
        OrderMoveSelected(mouse);
    }
    if (IsKeyPressed(KEY_S)) {
        OrderStepBackSelected(mouse, 90.0f);
    }
    if (IsKeyPressed(KEY_G)) {
        OrderRetreatSelected();
    }

    for (auto& u : units_) {
        if (!u.active || !u.hasMoveOrder) continue;

        const float dx = u.moveTarget.x - u.position.x;
        const float dy = u.moveTarget.y - u.position.y;
        const float dist = std::hypot(dx, dy);

        if (dist <= 4.0f) {
            u.hasMoveOrder = false;
            u.isRetreating = false;
            continue;
        }

        const float speed = u.isRetreating ? u.moveSpeed * 1.25f : u.moveSpeed;
        const float step = std::min(dist, speed * dt);
        u.position.x += (dx / dist) * step;
        u.position.y += (dy / dist) * step;
    }
}

void ElfRangedSquadController::UpdateAutoTargetingAndShooting(float dt, std::vector<ElfEnemyTarget>& enemies) {
    const bool manualFire = IsKeyPressed(KEY_SPACE);

    for (auto& u : units_) {
        if (!u.active) continue;
        u.attackTimer = std::max(0.0f, u.attackTimer - dt);

        const ElfEnemyTarget* bestTarget = nullptr;
        float bestDist = u.range;

        for (const auto& e : enemies) {
            if (!e.active || e.health <= 0.0f) continue;
            const float d = Distance(u.position, e.position);
            if (d <= bestDist) {
                bestDist = d;
                bestTarget = &e;
            }
        }

        u.targetEnemyId = (bestTarget != nullptr) ? bestTarget->id : -1;

        const bool canAutoFire = (bestTarget != nullptr) && !u.isRetreating;
        const bool canManualFire = manualFire && u.selected;

        if ((canAutoFire || canManualFire) && u.attackTimer <= 0.0f) {
            Vector2 aimDir{ 1.0f, 0.0f };
            if (bestTarget != nullptr) {
                const float dx = bestTarget->position.x - u.position.x;
                const float dy = bestTarget->position.y - u.position.y;
                const float len = std::hypot(dx, dy);
                if (len > 0.001f) {
                    aimDir = { dx / len, dy / len };
                }
            } else {
                const Vector2 m = GetMousePosition();
                const float dx = m.x - u.position.x;
                const float dy = m.y - u.position.y;
                const float len = std::hypot(dx, dy);
                if (len > 0.001f) {
                    aimDir = { dx / len, dy / len };
                }
            }

            const bool isElite = (u.type == ElfRangedUnitType::SENTINELLE_ETOILE_D_ARGENT);
            const float arrowSpeed = isElite ? 850.0f : 580.0f;
            ElfArrowProjectile proj;
            proj.position = u.position;
            proj.velocity = { aimDir.x * arrowSpeed, aimDir.y * arrowSpeed };
            proj.damage = u.damage;
            proj.armorPenetration = u.armorPenetration;
            proj.targetEnemyId = (bestTarget != nullptr) ? bestTarget->id : -1;
            proj.life = isElite ? 1.65f : 1.2f;
            proj.active = true;
            proj.isFlaming = true;
            proj.burnDuration = isElite ? 3.5f : 2.5f;
            proj.burnDps = isElite ? 12.0f : 7.0f;
            projectiles_.push_back(proj);

            u.attackTimer = u.attackCooldown;
        }
    }
}

void ElfRangedSquadController::UpdateProjectiles(float dt, std::vector<ElfEnemyTarget>& enemies) {
    for (auto& p : projectiles_) {
        if (!p.active) continue;
        p.life -= dt;
        if (p.life <= 0.0f) {
            p.active = false;
            continue;
        }
        p.position.x += p.velocity.x * dt;
        p.position.y += p.velocity.y * dt;

        for (auto& e : enemies) {
            if (!e.active || e.health <= 0.0f) continue;
            if (Distance(p.position, e.position) <= e.radius + 6.0f) {
                const float effectiveArmor = std::max(0.0f, e.armor * (1.0f - p.armorPenetration));
                const float dealt = static_cast<float>(p.damage) * (1.0f - std::clamp(effectiveArmor, 0.0f, 0.85f));
                e.health -= std::max(1.0f, dealt);

                if (p.isFlaming && e.health > 0.0f) {
                    e.burnRemaining = std::max(e.burnRemaining, p.burnDuration);
                    e.burnDps = std::max(e.burnDps, p.burnDps);
                }

                if (e.health <= 0.0f) {
                    e.health = 0.0f;
                    e.burnRemaining = 0.0f;
                    e.burnDps = 0.0f;
                    e.active = false;
                }
                p.active = false;
                break;
            }
        }
    }

    projectiles_.erase(
        std::remove_if(projectiles_.begin(), projectiles_.end(), [](const ElfArrowProjectile& p) { return !p.active; }),
        projectiles_.end()
    );
}

void ElfRangedSquadController::UpdateBurningEnemies(float dt, std::vector<ElfEnemyTarget>& enemies) {
    burningTargets_.clear();

    for (auto& e : enemies) {
        if (!e.active || e.health <= 0.0f) {
            e.burnRemaining = 0.0f;
            e.burnDps = 0.0f;
            continue;
        }

        if (dt > 0.0f && e.burnRemaining > 0.0f && e.burnDps > 0.0f) {
            const float burnTick = std::min(dt, e.burnRemaining);
            e.health -= e.burnDps * burnTick;
            e.burnRemaining = std::max(0.0f, e.burnRemaining - dt);

            if (e.health <= 0.0f) {
                e.health = 0.0f;
                e.burnRemaining = 0.0f;
                e.burnDps = 0.0f;
                e.active = false;
                continue;
            }

            if (e.burnRemaining <= 0.0f) {
                e.burnDps = 0.0f;
            }
        }

        if (e.active && e.health > 0.0f && e.burnRemaining > 0.0f) {
            burningTargets_.push_back(ElfBurningVisual{ e.position, e.radius, e.burnRemaining });
        }
    }
}

void ElfRangedSquadController::Update(float dt, Vector2 mouse, bool uiBlocksWorld, std::vector<ElfEnemyTarget>& enemies) {
    if (!uiBlocksWorld) {
        UpdateSelection(mouse);
        UpdateMovement(dt, mouse);
    } else {
        isDraggingSelect_ = false;
    }

    UpdateAutoTargetingAndShooting(dt, enemies);
    UpdateProjectiles(dt, enemies);
    UpdateBurningEnemies(dt, enemies);
}

void ElfRangedSquadController::DrawWorld(Vector2 mouse) const {
    const int activeUnits = GetActiveCount();
    const int activeArrows = static_cast<int>(projectiles_.size());
    const Vector2 firstPos = activeArrows > 0 ? projectiles_.front().position : Vector2{ -1.0f, -1.0f };
    DrawText(
        TextFormat("Units:%d | Arrows:%d | P0:(%.0f,%.0f)", activeUnits, activeArrows, firstPos.x, firstPos.y),
        20, 170, 22, YELLOW
    );

    const float animTime = static_cast<float>(GetTime());
    for (const auto& b : burningTargets_) {
        const float pulse = 1.0f + 0.14f * std::sin(animTime * 14.0f + b.position.x * 0.05f);
        const float ringRadius = (b.radius + 7.0f) * pulse;

        DrawCircleV(b.position, ringRadius + 4.0f, Color{ 255, 75, 15, 65 });
        DrawCircleLines(
            static_cast<int>(b.position.x),
            static_cast<int>(b.position.y),
            ringRadius,
            Color{ 255, 125, 25, 235 }
        );

        for (int k = 0; k < 4; ++k) {
            const float angle = animTime * 4.5f + static_cast<float>(k) * (PI * 0.5f);
            const Vector2 flamePos{
                b.position.x + std::cos(angle) * ringRadius,
                b.position.y + std::sin(angle) * ringRadius
            };
            DrawCircleV(flamePos, 4.5f * pulse, Color{ 255, 200, 55, 240 });
        }
    }

    for (const auto& u : units_) {
        if (!u.active) continue;

        if (u.hasMoveOrder) {
            DrawLineEx(u.position, u.moveTarget, 2.5f, u.isRetreating ? Color{ 245, 110, 75, 210 } : Color{ 120, 240, 185, 200 });
            DrawCircleLines(static_cast<int>(u.moveTarget.x), static_cast<int>(u.moveTarget.y), 7.0f, u.isRetreating ? Color{ 245, 110, 75, 245 } : Color{ 255, 215, 90, 245 });
        }

        const bool isElite = (u.type == ElfRangedUnitType::SENTINELLE_ETOILE_D_ARGENT);
        const bool isLongBow = (u.type == ElfRangedUnitType::ARCHER_LONG_ARC_SYLVESTRE);
        const bool hovered = CheckCollisionPointCircle(mouse, u.position, 22.0f);

        const Color rangeColor = isElite
            ? Color{ 120, 235, 255, 125 }
            : (isLongBow ? Color{ 100, 245, 175, 115 } : Color{ 190, 245, 120, 105 });

        // Cercle de portée visible en permanence pour tous les archers actifs
        DrawCircleLines(
            static_cast<int>(u.position.x),
            static_cast<int>(u.position.y),
            u.range,
            rangeColor
        );

        if (hovered || u.selected) {
            const char* label = TextFormat("%.0f px", u.range);
            const int textX = static_cast<int>(u.position.x + 20.0f);
            const int textY = static_cast<int>(u.position.y - 28.0f);
            DrawText(label, textX, textY, 16, rangeColor);
        }

        if (u.selected) {
            DrawCircleLines(static_cast<int>(u.position.x), static_cast<int>(u.position.y), 22.0f, Color{ 255, 215, 90, 255 });
        }

        const Color bodyCol = isElite
            ? Color{ 70, 215, 245, 255 }
            : (isLongBow ? Color{ 35, 165, 125, 255 } : Color{ 55, 195, 115, 255 });

        DrawCircleV(u.position, isElite ? 17.0f : 15.0f, bodyCol);
        DrawCircleLines(static_cast<int>(u.position.x), static_cast<int>(u.position.y), isElite ? 17.0f : 15.0f, RAYWHITE);
    }

    for (const auto& p : projectiles_) {
        if (!p.active) continue;

        if (p.isFlaming) {
            const float speed = std::hypot(p.velocity.x, p.velocity.y);
            const Vector2 dir = (speed > 0.001f)
                ? Vector2{ p.velocity.x / speed, p.velocity.y / speed }
                : Vector2{ 1.0f, 0.0f };
            const Vector2 perp{ -dir.y, dir.x };

            const Vector2 flameTail{ p.position.x - p.velocity.x * 0.15f, p.position.y - p.velocity.y * 0.15f };
            const Vector2 midFlame{ p.position.x - p.velocity.x * 0.07f, p.position.y - p.velocity.y * 0.07f };
            const Vector2 tip{ p.position.x + dir.x * 10.0f, p.position.y + dir.y * 10.0f };

            DrawCircleV(p.position, 16.0f, Color{ 255, 75, 20, 95 });
            DrawCircleLines(static_cast<int>(p.position.x), static_cast<int>(p.position.y), 14.0f, Color{ 255, 120, 30, 235 });

            DrawLineEx(flameTail, p.position, 10.0f, Color{ 255, 65, 15, 165 });
            DrawLineEx(midFlame, p.position, 7.0f, Color{ 255, 145, 25, 225 });

            DrawLineEx(midFlame, tip, 4.5f, Color{ 255, 245, 160, 255 });
            DrawTriangle(
                tip,
                { p.position.x - dir.x * 5.0f + perp.x * 6.0f, p.position.y - dir.y * 5.0f + perp.y * 6.0f },
                { p.position.x - dir.x * 5.0f - perp.x * 6.0f, p.position.y - dir.y * 5.0f - perp.y * 6.0f },
                Color{ 255, 210, 50, 255 }
            );
            DrawCircleV(p.position, 5.5f, RAYWHITE);
        } else {
            const Vector2 longTrail{ p.position.x - p.velocity.x * 0.14f, p.position.y - p.velocity.y * 0.14f };
            const Vector2 midShaft{ p.position.x - p.velocity.x * 0.05f, p.position.y - p.velocity.y * 0.05f };

            DrawCircleV(p.position, 14.0f, Color{ 255, 70, 70, 95 });
            DrawCircleLines(static_cast<int>(p.position.x), static_cast<int>(p.position.y), 14.0f, Color{ 255, 90, 90, 255 });
            DrawLineEx(longTrail, p.position, 8.5f, Color{ 90, 245, 195, 185 });
            DrawLineEx(midShaft, p.position, 6.5f, RAYWHITE);
            DrawCircleV(p.position, 6.5f, Color{ 255, 230, 80, 255 });
        }
    }

    if (isDraggingSelect_) {
        const Rectangle box = MakeNormalizedRect(dragStart_, dragCurrent_);
        DrawRectangleRec(box, Color{ 112, 224, 176, 55 });
        DrawRectangleLinesEx(box, 2.0f, Color{ 255, 215, 90, 255 });
    }
}