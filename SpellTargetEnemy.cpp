//
// Created by pmboulnois on 21/11/2026.
//
#include "SpellTargetEnemy.h"
#include <algorithm>
bool SpellTargetEnemy::IsAlive() const {
    return hp > 0.0f;
}
void SpellTargetEnemy::ApplyDamage(float amount) {
    if (amount <= 0.0f) {
        return;
    }
    hp = std::max(0.0f, hp - amount);
}
void SpellTargetEnemy::UpdateEffects(float dt) {
    if (dt <= 0.0f) {
        return;
    }
    if (slowTimer > 0.0f) {
        slowTimer = std::max(0.0f, slowTimer - dt);
    }
    if (curseTimer > 0.0f) {
        curseTimer = std::max(0.0f, curseTimer - dt);
        if (curseTimer <= 0.0f) {
            cursed = false;
        }
    }
}