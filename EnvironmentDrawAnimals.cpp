//
// Created by pmboulnois on 20/11/2026.
//
#include "EnvironmentDrawAnimals.h"

#include <algorithm>
#include <cmath>
#include <random>
#include <vector>

namespace {

constexpr float kTwoPi = 6.28318530718f;

std::mt19937& GetRng() {
    static std::mt19937 rng{ std::random_device{}() };
    return rng;
}

float RandomFloat(float minVal, float maxVal) {
    if (maxVal <= minVal) return minVal;
    std::uniform_real_distribution<float> dist(minVal, maxVal);
    return dist(GetRng());
}

float ComputeWalkBob(const AmbientAnimal& animal, float time, float frequency, float amplitude) {
    if (!animal.moving) {
        return std::sin(time * 2.4f + animal.phase) * 0.65f;
    }
    return std::fabs(std::sin(time * frequency + animal.phase)) * amplitude;
}

float ComputeGrazeDrop(const AmbientAnimal& animal, float time, float maxDrop) {
    if (animal.moving) return 0.0f;
    const float wave = std::sin(time * 1.45f + animal.phase);
    return (wave > 0.30f) ? ((wave - 0.30f) / 0.70f) * maxDrop : 0.0f;
}

float ComputeHeadNod(const AmbientAnimal& animal, float time, float amplitude = 0.7f) {
    const float freq = animal.moving ? 6.5f : 2.1f;
    return std::sin(time * freq + animal.phase * 1.3f) * amplitude;
}

bool IsEyeBlinking(const AmbientAnimal& animal, float time) {
    const float cycle = std::fmod(time * 0.55f + animal.phase * 1.7f, 5.2f);
    return cycle > 5.05f;
}

Color ShadeColor(Color c, float factor) {
    const auto clampByte = [](float v) -> unsigned char {
        return static_cast<unsigned char>(std::clamp(std::lround(v), 0L, 255L));
    };
    return Color{
        clampByte(static_cast<float>(c.r) * factor),
        clampByte(static_cast<float>(c.g) * factor),
        clampByte(static_cast<float>(c.b) * factor),
        c.a
    };
}

float SignedPolygonArea(const std::vector<Vector2>& pts) {
    if (pts.size() < 3) return 0.0f;
    float area2 = 0.0f;
    const size_t n = pts.size();
    for (size_t i = 0; i < n; ++i) {
        const Vector2& a = pts[i];
        const Vector2& b = pts[(i + 1) % n];
        area2 += (a.x * b.y - b.x * a.y);
    }
    return area2 * 0.5f;
}

bool IsPointInTriangle(const Vector2& p, const Vector2& a, const Vector2& b, const Vector2& c) {
    const auto cross = [](const Vector2& u, const Vector2& v, const Vector2& w) {
        return (v.x - u.x) * (w.y - u.y) - (v.y - u.y) * (w.x - u.x);
    };
    const float c1 = cross(a, b, p);
    const float c2 = cross(b, c, p);
    const float c3 = cross(c, a, p);
    const bool hasNeg = (c1 < -1e-4f) || (c2 < -1e-4f) || (c3 < -1e-4f);
    const bool hasPos = (c1 >  1e-4f) || (c2 >  1e-4f) || (c3 >  1e-4f);
    return !(hasNeg && hasPos);
}

void DrawGroundShadow(float x, float groundY, float radiusX, float radiusY, unsigned char alpha = 68) {
    DrawEllipse(
        static_cast<int>(std::lround(x)),
        static_cast<int>(std::lround(groundY)),
        radiusX,
        radiusY,
        Color{ 12, 16, 10, alpha }
    );
    DrawEllipse(
        static_cast<int>(std::lround(x)),
        static_cast<int>(std::lround(groundY)),
        radiusX * 0.58f,
        radiusY * 0.54f,
        Color{ 10, 14, 8, static_cast<unsigned char>(std::min(255, static_cast<int>(alpha) + 28)) }
    );
}

void DrawOrganicSilhouette(
    float originX,
    float originY,
    float dir,
    const std::vector<Vector2>& localPoints,
    Color fill,
    Color outline,
    float lineThick = 1.35f,
    float headThresholdX = 6.0f,
    float grazeDrop = 0.0f
) {
    if (localPoints.size() < 3) return;

    std::vector<Vector2> poly;
    poly.reserve(localPoints.size());
    for (const Vector2& p : localPoints) {
        const float drop = (p.x >= headThresholdX) ? grazeDrop : 0.0f;
        poly.push_back(Vector2{ originX + p.x * dir, originY + p.y + drop });
    }

    const float area = SignedPolygonArea(poly);
    if (std::fabs(area) < 1e-3f) return;

    if (area < 0.0f) {
        std::reverse(poly.begin(), poly.end());
    }

    std::vector<size_t> indices(poly.size());
    for (size_t i = 0; i < poly.size(); ++i) {
        indices[i] = i;
    }

    int safetyCounter = static_cast<int>(poly.size() * poly.size()) + 8;
    while (indices.size() > 3 && safetyCounter-- > 0) {
        bool earFound = false;
        const size_t m = indices.size();

        for (size_t i = 0; i < m; ++i) {
            const size_t prevIdx = indices[(i + m - 1) % m];
            const size_t currIdx = indices[i];
            const size_t nextIdx = indices[(i + 1) % m];

            const Vector2& a = poly[prevIdx];
            const Vector2& b = poly[currIdx];
            const Vector2& c = poly[nextIdx];

            const float crossVal = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
            if (crossVal <= 1e-4f) continue;

            bool containsOtherPoint = false;
            for (size_t j = 0; j < m; ++j) {
                const size_t testIdx = indices[j];
                if (testIdx == prevIdx || testIdx == currIdx || testIdx == nextIdx) continue;
                if (IsPointInTriangle(poly[testIdx], a, b, c)) {
                    containsOtherPoint = true;
                    break;
                }
            }

            if (!containsOtherPoint) {
                DrawTriangle(a, c, b, fill);
                indices.erase(indices.begin() + static_cast<long>(i));
                earFound = true;
                break;
            }
        }

        if (!earFound) {
            const Vector2& a = poly[indices[0]];
            const Vector2& b = poly[indices[1]];
            const Vector2& c = poly[indices[2]];
            DrawTriangle(a, c, b, fill);
            indices.erase(indices.begin() + 1);
        }
    }

    if (indices.size() == 3) {
        DrawTriangle(poly[indices[0]], poly[indices[2]], poly[indices[1]], fill);
    }

    if (lineThick > 0.0f) {
        const size_t n = poly.size();
        for (size_t i = 0; i < n; ++i) {
            DrawLineEx(poly[i], poly[(i + 1) % n], lineThick, outline);
        }
    }
}

void DrawEyeWithGlint(
    const AmbientAnimal& animal,
    float time,
    float ex,
    float ey,
    float radius,
    Color irisColor,
    Color closedColor,
    bool withGlint = true
) {
    if (IsEyeBlinking(animal, time)) {
        DrawLineEx({ ex - radius, ey }, { ex + radius, ey }, 1.25f, closedColor);
        return;
    }

    const int ix = static_cast<int>(std::lround(ex));
    const int iy = static_cast<int>(std::lround(ey));
    DrawCircle(ix, iy, radius, irisColor);

    if (withGlint && radius >= 1.05f) {
        DrawCircle(
            static_cast<int>(std::lround(ex + radius * 0.28f)),
            static_cast<int>(std::lround(ey - radius * 0.28f)),
            std::max(0.45f, radius * 0.36f),
            WHITE
        );
    }
}

void DrawWoolPuff(float x, float y, float radius, Color fill, Color shade, Color outline) {
    const int ix = static_cast<int>(std::lround(x));
    const int iy = static_cast<int>(std::lround(y));
    DrawCircle(ix, iy, radius, fill);
    DrawEllipse(
        ix,
        static_cast<int>(std::lround(y + radius * 0.42f)),
        radius * 0.80f,
        radius * 0.36f,
        shade
    );
    DrawCircleLines(ix, iy, radius, outline);
}

} // namespace

EnvironmentDrawAnimals::EnvironmentDrawAnimals() = default;

void EnvironmentDrawAnimals::Clear() {
    animals.clear();
}

void EnvironmentDrawAnimals::AddAnimal(AnimalKind kind, Vector2 position, float roamRadius, float speed) {
    AmbientAnimal animal{};
    animal.kind = kind;
    animal.position = position;
    animal.homePosition = position;
    animal.roamRadius = std::max(0.0f, roamRadius);
    animal.speed = std::max(0.0f, speed);
    animal.direction = (RandomFloat(0.0f, 1.0f) < 0.5f) ? -1.0f : 1.0f;
    animal.phase = RandomFloat(0.0f, kTwoPi);
    animal.stateTimer = RandomFloat(1.0f, 3.2f);
    animal.moving = RandomFloat(0.0f, 1.0f) > 0.25f;
    animals.push_back(animal);
}

void EnvironmentDrawAnimals::InitDefaultAnimals(float screenWidth, float screenHeight) {
    Clear();
    const float sx = std::max(800.0f, screenWidth);
    const float sy = std::max(500.0f, screenHeight);

    AddAnimal(AnimalKind::COW, { sx * 0.22f, sy * 0.68f }, 26.0f, 8.0f);
    AddAnimal(AnimalKind::COW, { sx * 0.28f, sy * 0.74f }, 22.0f, 7.5f);

    AddAnimal(AnimalKind::SHEEP, { sx * 0.42f, sy * 0.72f }, 24.0f, 9.0f);
    AddAnimal(AnimalKind::SHEEP, { sx * 0.47f, sy * 0.77f }, 20.0f, 8.5f);
    AddAnimal(AnimalKind::SHEEP, { sx * 0.52f, sy * 0.71f }, 18.0f, 9.5f);

    AddAnimal(AnimalKind::PIG, { sx * 0.64f, sy * 0.66f }, 18.0f, 7.0f);
    AddAnimal(AnimalKind::PIG, { sx * 0.69f, sy * 0.70f }, 16.0f, 6.5f);

    AddAnimal(AnimalKind::CHICKEN, { sx * 0.78f, sy * 0.62f }, 22.0f, 14.0f);
    AddAnimal(AnimalKind::CHICKEN, { sx * 0.82f, sy * 0.65f }, 18.0f, 15.0f);
    AddAnimal(AnimalKind::CHICKEN, { sx * 0.80f, sy * 0.69f }, 20.0f, 13.5f);

    AddAnimal(AnimalKind::BEAR, { sx * 0.14f, sy * 0.42f }, 28.0f, 7.0f);
    AddAnimal(AnimalKind::WOLF, { sx * 0.34f, sy * 0.36f }, 36.0f, 16.0f);
    AddAnimal(AnimalKind::WOLF, { sx * 0.39f, sy * 0.40f }, 30.0f, 15.0f);
    AddAnimal(AnimalKind::IBEX, { sx * 0.86f, sy * 0.34f }, 24.0f, 11.0f);
    AddAnimal(AnimalKind::IBEX, { sx * 0.90f, sy * 0.39f }, 20.0f, 10.5f);

    AddAnimal(AnimalKind::BIRD, { sx * 0.20f, sy * 0.18f }, 140.0f, 38.0f);
    AddAnimal(AnimalKind::BIRD, { sx * 0.35f, sy * 0.22f }, 160.0f, 35.0f);
    AddAnimal(AnimalKind::BIRD, { sx * 0.60f, sy * 0.16f }, 150.0f, 40.0f);
}

void EnvironmentDrawAnimals::Update(float dt, float screenWidth, float screenHeight) {
    const float safeDt = std::clamp(dt, 0.0f, 0.1f);
    const float w = std::max(100.0f, screenWidth);
    const float h = std::max(100.0f, screenHeight);

    for (AmbientAnimal& animal : animals) {
        if (animal.kind == AnimalKind::BIRD) {
            UpdateBird(animal, safeDt, w, h);
        } else {
            UpdateGroundAnimal(animal, safeDt, w, h);
        }
    }
}

void EnvironmentDrawAnimals::UpdateGroundAnimal(AmbientAnimal& animal, float dt, float screenWidth, float screenHeight) {
    animal.stateTimer -= dt;
    if (animal.stateTimer <= 0.0f) {
        animal.moving = !animal.moving;
        animal.stateTimer = animal.moving ? RandomFloat(1.4f, 3.4f) : RandomFloat(0.9f, 2.2f);
        if (animal.moving && RandomFloat(0.0f, 1.0f) < 0.65f) {
            animal.direction = -animal.direction;
        }
    }

    const float minY = std::min(140.0f, screenHeight * 0.25f);
    const float maxY = std::max(minY + 10.0f, screenHeight - 36.0f);
    animal.position.y = std::clamp(animal.homePosition.y, minY, maxY);

    if (!animal.moving) return;

    const float minX = std::min(36.0f, screenWidth * 0.1f);
    const float maxX = std::max(minX + 10.0f, screenWidth - 36.0f);

    const float nextX = animal.position.x + animal.direction * animal.speed * dt;
    if (std::fabs(nextX - animal.homePosition.x) > animal.roamRadius) {
        animal.direction = -animal.direction;
        animal.position.x = std::clamp(animal.position.x + animal.direction * animal.speed * dt, minX, maxX);
    } else {
        animal.position.x = std::clamp(nextX, minX, maxX);
    }
}

void EnvironmentDrawAnimals::UpdateBird(AmbientAnimal& animal, float dt, float screenWidth, float screenHeight) {
    animal.position.x += animal.direction * animal.speed * dt;
    if (animal.position.x > screenWidth + 40.0f) {
        animal.position.x = -40.0f;
    } else if (animal.position.x < -40.0f) {
        animal.position.x = screenWidth + 40.0f;
    }

    const float minY = 50.0f;
    const float maxY = std::max(120.0f, screenHeight * 0.35f);
    const float targetY = animal.homePosition.y + std::sin(animal.position.x * 0.015f + animal.phase) * 14.0f;
    animal.position.y = std::clamp(targetY, minY, maxY);
}

void EnvironmentDrawAnimals::DrawGroundAnimals(float time) const {
    std::vector<const AmbientAnimal*> sorted;
    sorted.reserve(animals.size());
    for (const AmbientAnimal& animal : animals) {
        if (animal.kind != AnimalKind::BIRD) {
            sorted.push_back(&animal);
        }
    }

    std::sort(sorted.begin(), sorted.end(), [](const AmbientAnimal* a, const AmbientAnimal* b) {
        if (a->position.y != b->position.y) {
            return a->position.y < b->position.y;
        }
        return a->position.x < b->position.x;
    });

    for (const AmbientAnimal* animalPtr : sorted) {
        const AmbientAnimal& animal = *animalPtr;
        switch (animal.kind) {
            case AnimalKind::COW:     DrawCow(animal, time); break;
            case AnimalKind::SHEEP:   DrawSheep(animal, time); break;
            case AnimalKind::PIG:     DrawPig(animal, time); break;
            case AnimalKind::CHICKEN: DrawChicken(animal, time); break;
            case AnimalKind::BEAR:    DrawBear(animal, time); break;
            case AnimalKind::WOLF:    DrawWolf(animal, time); break;
            case AnimalKind::IBEX:    DrawIbex(animal, time); break;
            case AnimalKind::BIRD:
            default:
                break;
        }
    }
}

void EnvironmentDrawAnimals::DrawFlyingBirds(float time) const {
    for (const AmbientAnimal& animal : animals) {
        if (animal.kind == AnimalKind::BIRD) {
            DrawBird(animal, time);
        }
    }
}

void EnvironmentDrawAnimals::DrawQuadLegs(
    const AmbientAnimal& animal,
    float time,
    float y,
    float back_x,
    float front_x,
    int leg_height,
    Color color,
    Color leg_far,
    const Color* hoof_col
) const {
    const float swing = animal.moving ? std::sin(time * 8.0f + animal.phase) * 2.8f : 0.0f;
    const float dir = animal.direction;
    const float topY = static_cast<float>(static_cast<int>(std::lround(y)));
    const float botY = topY + static_cast<float>(leg_height);

    const Color farTint = ShadeColor(leg_far, 0.88f);
    const float farBackTopX = animal.position.x + (back_x * dir) - swing * 0.75f;
    const float farBackBotX = farBackTopX - swing * 0.42f;
    const float farFrontTopX = animal.position.x + (front_x * dir) + swing * 0.75f;
    const float farFrontBotX = farFrontTopX + swing * 0.42f;

    DrawLineEx({ farBackTopX, topY }, { farBackBotX, botY }, 3.2f, farTint);
    DrawLineEx({ farFrontTopX, topY }, { farFrontBotX, botY }, 3.2f, farTint);

    const float nearBackTopX = animal.position.x + (back_x * dir) + swing;
    const float nearBackBotX = nearBackTopX + swing * 0.52f;
    const float nearFrontTopX = animal.position.x + (front_x * dir) - swing;
    const float nearFrontBotX = nearFrontTopX - swing * 0.52f;

    DrawLineEx({ nearBackTopX, topY }, { nearBackBotX, botY }, 3.6f, color);
    DrawLineEx({ nearFrontTopX, topY }, { nearFrontBotX, botY }, 3.6f, color);

    if (hoof_col != nullptr) {
        const float hoofLen = std::max(2.0f, static_cast<float>(leg_height) * 0.32f);
        const float hoofStartY = botY - hoofLen;
        const Color farHoof = ShadeColor(*hoof_col, 0.85f);

        DrawLineEx({ farBackBotX, hoofStartY }, { farBackBotX, botY }, 3.2f, farHoof);
        DrawLineEx({ farFrontBotX, hoofStartY }, { farFrontBotX, botY }, 3.2f, farHoof);
        DrawLineEx({ nearBackBotX, hoofStartY }, { nearBackBotX, botY }, 3.6f, *hoof_col);
        DrawLineEx({ nearFrontBotX, hoofStartY }, { nearFrontBotX, botY }, 3.6f, *hoof_col);
    }
}

void EnvironmentDrawAnimals::DrawWalkLegs(
    const AmbientAnimal& animal,
    float time,
    float y,
    float back_offset_x,
    float front_offset_x,
    int leg_height,
    Color color,
    const Color* hoof_col
) const {
    DrawQuadLegs(animal, time, y, back_offset_x, front_offset_x, leg_height, color, color, hoof_col);
}

void EnvironmentDrawAnimals::DrawCow(const AmbientAnimal& animal, float time) const {
    const float bob = ComputeWalkBob(animal, time, 5.2f, 1.9f);
    const float graze = ComputeGrazeDrop(animal, time, 2.5f) + ComputeHeadNod(animal, time, 0.5f);
    const float x = animal.position.x;
    const float y = animal.position.y - bob;
    const float dir = animal.direction;

    const Color coatLight = Color{ 252, 250, 246, 255 };
    const Color coatShade = Color{ 226, 222, 214, 255 };
    const Color spotCol = Color{ 40, 36, 33, 255 };
    const Color legFar = Color{ 192, 188, 182, 255 };
    const Color legNear = Color{ 242, 240, 236, 255 };
    const Color hoofCol = Color{ 26, 23, 21, 255 };
    const Color snoutPink = Color{ 244, 174, 184, 255 };
    const Color outlineCol = Color{ 82, 76, 70, 225 };

    DrawGroundShadow(x, y + 8.5f, 15.2f, 4.7f, 66);
    DrawQuadLegs(animal, time, y + 2.0f, -7.5f, 5.5f, 7, legNear, legFar, &hoofCol);

    const float tailSwing = std::sin(time * 4.0f + animal.phase) * 2.5f;
    const Vector2 tailBase = { x - dir * 11.2f, y - 5.2f };
    const Vector2 tailTip = { x - dir * 17.0f, y + 2.2f + tailSwing };
    DrawLineEx(tailBase, tailTip, 2.3f, spotCol);
    DrawEllipse(
        static_cast<int>(std::lround(tailTip.x)),
        static_cast<int>(std::lround(tailTip.y)),
        2.6f,
        1.8f,
        spotCol
    );

    const std::vector<Vector2> cowPoly = {
        { -11.5f, -7.8f },
        {  -2.0f, -8.9f },
        {   7.5f, -8.5f },
        {  10.0f, -10.6f },
        {  16.8f, -9.8f },
        {  17.8f, -3.5f },
        {  15.6f, -0.4f },
        {  10.5f, -1.5f },
        {   8.0f,  3.2f },
        {  -9.5f,  3.4f },
        { -12.0f, -1.5f }
    };
    DrawOrganicSilhouette(x, y, dir, cowPoly, coatLight, outlineCol, 1.35f, 8.5f, graze);

    DrawEllipse(
        static_cast<int>(std::lround(x - dir * 1.0f)),
        static_cast<int>(std::lround(y + 1.8f)),
        9.5f,
        2.2f,
        coatShade
    );
    DrawEllipse(
        static_cast<int>(std::lround(x - dir * 5.2f)),
        static_cast<int>(std::lround(y - 4.2f)),
        4.1f,
        2.7f,
        spotCol
    );
    DrawCircle(
        static_cast<int>(std::lround(x + dir * 2.8f)),
        static_cast<int>(std::lround(y - 2.2f)),
        3.2f,
        spotCol
    );
    DrawEllipse(
        static_cast<int>(std::lround(x - dir * 1.5f)),
        static_cast<int>(std::lround(y + 3.6f)),
        3.8f,
        1.9f,
        snoutPink
    );

    const float headX = x + dir * 13.8f;
    const float headY = y - 5.0f + graze;
    const Color hornCol = Color{ 228, 210, 174, 255 };

    DrawLineEx({ headX - dir * 1.6f, headY - 4.8f }, { headX - dir * 3.4f, headY - 9.0f }, 2.5f, hornCol);
    DrawLineEx({ headX - dir * 1.6f, headY - 4.8f }, { headX - dir * 3.4f, headY - 9.0f }, 1.1f, ShadeColor(hornCol, 0.78f));

    const int earX = static_cast<int>(std::lround(headX - dir * 2.6f));
    const int earY = static_cast<int>(std::lround(headY - 3.6f));
    DrawEllipse(earX, earY, 2.6f, 1.45f, coatLight);
    DrawCircleLines(earX, earY, 2.2f, outlineCol);

    DrawEllipse(
        static_cast<int>(std::lround(headX + dir * 2.8f)),
        static_cast<int>(std::lround(headY + 1.8f)),
        2.7f,
        2.0f,
        snoutPink
    );
    DrawCircle(
        static_cast<int>(std::lround(headX + dir * 3.5f)),
        static_cast<int>(std::lround(headY + 1.4f)),
        0.65f,
        Color{ 130, 62, 74, 255 }
    );
    DrawEyeWithGlint(animal, time, headX + dir * 1.2f, headY - 2.4f, 1.45f, BLACK, outlineCol);
}

void EnvironmentDrawAnimals::DrawSheep(const AmbientAnimal& animal, float time) const {
    const float bob = ComputeWalkBob(animal, time, 6.2f, 1.65f);
    const float graze = ComputeGrazeDrop(animal, time, 2.1f) + ComputeHeadNod(animal, time, 0.55f);
    const float x = animal.position.x;
    const float y = animal.position.y - bob;
    const float dir = animal.direction;

    const Color woolMain = Color{ 252, 250, 246, 255 };
    const Color woolShade = Color{ 202, 198, 188, 255 };
    const Color woolLight = Color{ 255, 255, 252, 255 };
    const Color faceDark = Color{ 54, 50, 48, 255 };
    const Color legFar = Color{ 42, 39, 37, 255 };
    const Color hoofCol = Color{ 26, 24, 22, 255 };
    const Color outlineCol = Color{ 108, 103, 95, 215 };

    DrawGroundShadow(x, y + 6.5f, 12.0f, 3.9f, 62);
    DrawQuadLegs(animal, time, y + 1.0f, -5.0f, 3.0f, 5, faceDark, legFar, &hoofCol);

    // Silhouette moelleuse du corps laineux
    const std::vector<Vector2> woolPoly = {
        { -10.2f, -3.6f },
        {  -8.6f, -7.6f },
        {  -4.4f, -9.4f },
        {   0.2f, -9.8f },
        {   4.8f, -8.8f },
        {   8.4f, -5.2f },
        {   8.2f,  0.2f },
        {   3.8f,  1.8f },
        {  -4.8f,  1.8f },
        {  -9.6f,  0.4f }
    };
    DrawOrganicSilhouette(x, y, dir, woolPoly, woolShade, outlineCol, 1.25f, 6.2f, 0.0f);

    // Touffes de toison en relief bien reparties sur le dos et les flancs
    DrawWoolPuff(x - dir * 6.2f, y - 3.6f, 4.9f, woolMain, woolShade, outlineCol);
    DrawWoolPuff(x - dir * 2.6f, y - 5.6f, 5.6f, woolLight, woolShade, outlineCol);
    DrawWoolPuff(x + dir * 2.2f, y - 5.4f, 5.5f, woolLight, woolShade, outlineCol);
    DrawWoolPuff(x + dir * 5.4f, y - 3.4f, 4.6f, woolMain, woolShade, outlineCol);
    DrawWoolPuff(x - dir * 1.2f, y - 2.2f, 4.8f, woolMain, woolShade, outlineCol);

    // Tete sombre expressive + petite oreille + museau
    const std::vector<Vector2> headPoly = {
        {  6.2f, -6.0f },
        { 12.4f, -5.4f },
        { 14.2f, -2.6f },
        { 11.4f, -0.2f },
        {  6.5f, -1.2f }
    };
    DrawOrganicSilhouette(x, y, dir, headPoly, faceDark, Color{ 28, 26, 24, 255 }, 1.25f, 5.0f, graze);

    // Petite oreille inclinee
    const float earX = x + dir * 7.6f;
    const float earY = y - 6.8f + graze;
    DrawEllipse(
        static_cast<int>(std::lround(earX)),
        static_cast<int>(std::lround(earY)),
        2.7f,
        1.45f,
        faceDark
    );
    DrawLineEx(
        { earX - dir * 1.4f, earY },
        { earX + dir * 1.6f, earY - 0.5f },
        1.0f,
        ShadeColor(faceDark, 1.35f)
    );

    // Narine discrete + oeil lumineux
    DrawCircle(
        static_cast<int>(std::lround(x + dir * 13.4f)),
        static_cast<int>(std::lround(y - 2.6f + graze)),
        0.6f,
        Color{ 24, 22, 21, 255 }
    );
    DrawEyeWithGlint(animal, time, x + dir * 10.6f, y - 3.7f + graze, 1.35f, RAYWHITE, BLACK, false);
}

void EnvironmentDrawAnimals::DrawPig(const AmbientAnimal& animal, float time) const {
    const float bob = ComputeWalkBob(animal, time, 6.8f, 1.5f);
    const float graze = ComputeGrazeDrop(animal, time, 1.8f) + ComputeHeadNod(animal, time, 0.5f);
    const float x = animal.position.x;
    const float y = animal.position.y - bob;
    const float dir = animal.direction;

    const Color pigPink = Color{ 252, 188, 198, 255 };
    const Color pigHighlight = Color{ 255, 210, 218, 255 };
    const Color pigDark = Color{ 220, 134, 148, 255 };
    const Color pigFar = Color{ 202, 120, 134, 255 };
    const Color outlineCol = Color{ 156, 84, 98, 215 };

    DrawGroundShadow(x, y + 6.0f, 10.8f, 3.6f, 62);
    DrawQuadLegs(animal, time, y + 1.0f, -5.0f, 3.0f, 4, pigDark, pigFar, nullptr);

    const float tailCurl = std::sin(time * 5.5f + animal.phase) * 1.8f;
    DrawLineEx({ x - dir * 9.0f, y - 4.0f }, { x - dir * 12.2f, y - 7.5f + tailCurl }, 2.2f, outlineCol);
    DrawLineEx({ x - dir * 12.2f, y - 7.5f + tailCurl }, { x - dir * 13.8f, y - 5.5f + tailCurl }, 1.8f, outlineCol);

    const std::vector<Vector2> pigPoly = {
        { -9.2f, -3.5f },
        { -6.5f, -7.8f },
        {  1.5f, -8.5f },
        {  7.2f, -6.2f },
        { 12.0f, -4.5f },
        { 12.4f, -1.0f },
        {  8.0f, -0.5f },
        {  5.5f,  2.2f },
        { -6.5f,  2.2f },
        { -9.2f, -0.5f }
    };
    DrawOrganicSilhouette(x, y, dir, pigPoly, pigPink, outlineCol, 1.3f, 6.5f, graze);

    DrawEllipse(
        static_cast<int>(std::lround(x - dir * 2.2f)),
        static_cast<int>(std::lround(y - 6.2f)),
        5.2f,
        1.5f,
        pigHighlight
    );
    DrawEllipse(
        static_cast<int>(std::lround(x + dir * 3.5f)),
        static_cast<int>(std::lround(y - 7.8f + graze * 0.35f)),
        2.5f,
        1.55f,
        pigDark
    );
    DrawCircle(
        static_cast<int>(std::lround(x + dir * 10.4f)),
        static_cast<int>(std::lround(y - 2.6f + graze)),
        2.85f,
        pigDark
    );
    DrawCircle(
        static_cast<int>(std::lround(x + dir * 11.2f)),
        static_cast<int>(std::lround(y - 3.1f + graze)),
        0.65f,
        Color{ 110, 50, 62, 255 }
    );
    DrawCircle(
        static_cast<int>(std::lround(x + dir * 11.2f)),
        static_cast<int>(std::lround(y - 2.0f + graze)),
        0.65f,
        Color{ 110, 50, 62, 255 }
    );
    DrawEyeWithGlint(animal, time, x + dir * 6.8f, y - 5.2f + graze * 0.5f, 1.25f, BLACK, outlineCol, false);
}

void EnvironmentDrawAnimals::DrawChicken(const AmbientAnimal& animal, float time) const {
    const float bob = ComputeWalkBob(animal, time, 10.8f, 1.85f);
    const float graze = ComputeGrazeDrop(animal, time, 1.9f) + ComputeHeadNod(animal, time, 0.85f);
    const float x = animal.position.x;
    const float y = animal.position.y - bob;
    const float dir = animal.direction;

    const Color legFoot = Color{ 238, 150, 38, 255 };
    const Color crestRed = Color{ 228, 46, 46, 255 };
    const Color bodyCream = Color{ 252, 250, 245, 255 };
    const Color wingShade = Color{ 218, 212, 202, 255 };
    const Color tailDark = Color{ 188, 182, 172, 255 };
    const Color outlineCol = Color{ 115, 110, 102, 215 };

    DrawGroundShadow(x, y + 4.5f, 7.2f, 2.7f, 56);
    DrawWalkLegs(animal, time, y + 1.0f, -2.0f, 1.0f, 3, legFoot, nullptr);

    // Queue en eventail de plumes animes
    const float tailBob = std::sin(time * 7.2f + animal.phase) * 1.25f;
    DrawLineEx({ x - dir * 4.4f, y - 3.4f }, { x - dir * 9.4f, y - 8.2f + tailBob }, 2.7f, tailDark);
    DrawLineEx({ x - dir * 4.4f, y - 2.4f }, { x - dir * 9.0f, y - 5.8f + tailBob }, 2.4f, wingShade);
    DrawLineEx({ x - dir * 4.2f, y - 1.5f }, { x - dir * 8.0f, y - 3.6f + tailBob }, 2.0f, tailDark);

    // Corps galbe avec poitrail avancé et cou relevé
    const std::vector<Vector2> henPoly = {
        { -5.4f, -3.6f },
        { -2.2f, -6.8f },
        {  1.8f, -9.2f },
        {  6.2f, -8.6f },
        {  7.6f, -5.0f },
        {  5.4f, -2.2f },
        {  2.6f,  1.6f },
        { -4.0f,  1.6f }
    };
    DrawOrganicSilhouette(x, y, dir, henPoly, bodyCream, outlineCol, 1.25f, 2.0f, graze);

    // Aile sculptee sur le flanc
    const int wingX = static_cast<int>(std::lround(x - dir * 0.8f));
    const int wingY = static_cast<int>(std::lround(y - 2.3f));
    DrawEllipse(wingX, wingY, 3.2f, 1.95f, wingShade);
    DrawCircleLines(wingX, wingY, 2.5f, outlineCol);

    // Crete rouge a 3 lobes + petit barbillon sous le bec
    DrawCircle(static_cast<int>(std::lround(x + dir * 2.8f)), static_cast<int>(std::lround(y - 9.6f + graze)), 1.45f, crestRed);
    DrawCircle(static_cast<int>(std::lround(x + dir * 4.3f)), static_cast<int>(std::lround(y - 10.2f + graze)), 1.6f, crestRed);
    DrawCircle(static_cast<int>(std::lround(x + dir * 5.8f)), static_cast<int>(std::lround(y - 9.7f + graze)), 1.4f, crestRed);
    DrawCircle(static_cast<int>(std::lround(x + dir * 6.8f)), static_cast<int>(std::lround(y - 3.6f + graze)), 1.3f, crestRed);

    // Bec dore + oeil
    DrawTriangle(
        { x + dir * 7.2f, y - 7.1f + graze },
        { x + dir * 7.2f, y - 4.7f + graze },
        { x + dir * 10.5f, y - 5.8f + graze },
        GOLD
    );
    DrawEyeWithGlint(animal, time, x + dir * 5.2f, y - 6.6f + graze, 1.0f, BLACK, outlineCol, false);
}

void EnvironmentDrawAnimals::DrawBird(const AmbientAnimal& animal, float time) const {
    const float glideFactor = 0.65f + 0.35f * std::sin(time * 1.7f + animal.phase);
    const float flap = std::sin(time * 9.5f + animal.phase) * 5.8f * glideFactor;
    const float pitchOffset = std::cos(animal.position.x * 0.015f + animal.phase) * 1.2f;
    const float x = animal.position.x;
    const float y = animal.position.y;
    const float dir = animal.direction;

    const Color wingCol = Color{ 46, 54, 68, 245 };
    const Color wingTipCol = Color{ 32, 38, 48, 245 };
    const Vector2 center = { x, y };
    const Vector2 leftMid = { x - 4.6f, y - flap * 0.55f + pitchOffset * 0.5f };
    const Vector2 rightMid = { x + 4.6f, y - flap * 0.55f + pitchOffset * 0.5f };
    const Vector2 leftTip = { x - 9.8f, y - flap + pitchOffset };
    const Vector2 rightTip = { x + 9.8f, y - flap + pitchOffset };

    DrawLineEx(center, leftMid, 2.5f, wingCol);
    DrawLineEx(leftMid, leftTip, 2.0f, wingTipCol);
    DrawLineEx(center, rightMid, 2.5f, wingCol);
    DrawLineEx(rightMid, rightTip, 2.0f, wingTipCol);

    DrawLineEx({ x - dir * 2.0f, y }, { x - dir * 6.0f, y - 1.3f }, 1.6f, wingTipCol);
    DrawLineEx({ x - dir * 2.0f, y }, { x - dir * 6.0f, y + 2.3f }, 1.6f, wingTipCol);

    DrawCircle(static_cast<int>(std::lround(x)), static_cast<int>(std::lround(y)), 2.4f, wingCol);
    DrawLineEx({ x + dir * 2.0f, y }, { x + dir * 5.4f, y + 0.8f }, 1.75f, GOLD);
}

void EnvironmentDrawAnimals::DrawBear(const AmbientAnimal& animal, float time) const {
    const float bob = ComputeWalkBob(animal, time, 4.5f, 1.9f);
    const float graze = ComputeGrazeDrop(animal, time, 2.2f) + ComputeHeadNod(animal, time, 0.5f);
    const float x = animal.position.x;
    const float y = animal.position.y - bob;
    const float dir = animal.direction;

    const Color furDark = Color{ 74, 42, 24, 255 };
    const Color furLight = Color{ 134, 90, 58, 255 };
    const Color furShade = Color{ 108, 70, 44, 255 };
    const Color furFar = Color{ 96, 62, 38, 255 };
    const Color snoutTan = Color{ 182, 138, 102, 255 };

    DrawGroundShadow(x, y + 9.5f, 17.0f, 5.1f, 70);
    DrawQuadLegs(animal, time, y + 2.0f, -9.0f, 5.0f, 8, furDark, furFar, nullptr);

    const std::vector<Vector2> bearPoly = {
        { -13.5f, -6.5f },
        { -10.5f, -10.5f },
        {  -1.0f, -12.6f },
        {   7.5f, -11.5f },
        {  11.5f, -10.2f },
        {  17.8f, -8.5f },
        {  18.8f, -3.5f },
        {  14.0f, -2.0f },
        {   9.5f,  3.5f },
        { -10.5f,  3.5f },
        { -13.5f, -0.5f }
    };
    DrawOrganicSilhouette(x, y, dir, bearPoly, furLight, furDark, 1.4f, 9.5f, graze);

    DrawEllipse(
        static_cast<int>(std::lround(x - dir * 1.0f)),
        static_cast<int>(std::lround(y + 1.8f)),
        10.5f,
        2.2f,
        furShade
    );

    const int earX = static_cast<int>(std::lround(x + dir * 10.5f));
    const int earY = static_cast<int>(std::lround(y - 11.2f + graze));
    DrawCircle(earX, earY, 2.45f, furLight);
    DrawCircleLines(earX, earY, 2.45f, furDark);

    DrawEllipse(
        static_cast<int>(std::lround(x + dir * 16.4f)),
        static_cast<int>(std::lround(y - 4.8f + graze)),
        3.2f,
        2.35f,
        snoutTan
    );
    DrawCircle(
        static_cast<int>(std::lround(x + dir * 17.8f)),
        static_cast<int>(std::lround(y - 5.2f + graze)),
        0.85f,
        furDark
    );
    DrawEyeWithGlint(animal, time, x + dir * 14.2f, y - 7.2f + graze, 1.45f, BLACK, furDark);
}

void EnvironmentDrawAnimals::DrawWolf(const AmbientAnimal& animal, float time) const {
    const float bob = ComputeWalkBob(animal, time, 8.2f, 1.8f);
    const float graze = ComputeGrazeDrop(animal, time, 1.6f) + ComputeHeadNod(animal, time, 0.6f);
    const float x = animal.position.x;
    const float y = animal.position.y - bob;
    const float dir = animal.direction;

    const Color wolfGrey = Color{ 132, 142, 156, 255 };
    const Color wolfLight = Color{ 164, 174, 188, 255 };
    const Color wolfDark = Color{ 68, 76, 88, 255 };
    const Color wolfFar = Color{ 90, 98, 112, 255 };

    DrawGroundShadow(x, y + 7.5f, 12.8f, 4.0f, 64);
    DrawQuadLegs(animal, time, y + 1.0f, -6.0f, 4.0f, 6, wolfDark, wolfFar, nullptr);

    const float tailWag = std::sin(time * 9.0f + animal.phase) * 2.5f;
    DrawLineEx({ x - dir * 10.2f, y - 5.2f }, { x - dir * 18.2f, y - 9.6f + tailWag }, 4.8f, wolfDark);
    DrawLineEx({ x - dir * 13.5f, y - 7.2f }, { x - dir * 18.2f, y - 9.6f + tailWag }, 2.3f, wolfLight);

    const std::vector<Vector2> wolfPoly = {
        { -10.5f, -5.8f },
        {  -3.5f, -7.8f },
        {   5.5f, -7.5f },
        {   9.5f, -9.5f },
        {  17.2f, -6.5f },
        {  17.6f, -3.5f },
        {  11.5f, -2.5f },
        {   7.5f,  1.8f },
        {  -8.5f,  1.8f },
        { -10.8f, -1.5f }
    };
    DrawOrganicSilhouette(x, y, dir, wolfPoly, wolfGrey, wolfDark, 1.35f, 7.5f, graze);

    DrawEllipse(
        static_cast<int>(std::lround(x + dir * 7.2f)),
        static_cast<int>(std::lround(y - 2.0f + graze * 0.4f)),
        2.8f,
        3.2f,
        wolfLight
    );
    DrawTriangle(
        { x + dir * 8.5f, y - 8.5f + graze },
        { x + dir * 11.5f, y - 8.2f + graze },
        { x + dir * 7.0f, y - 13.5f + graze },
        wolfDark
    );
    DrawCircle(
        static_cast<int>(std::lround(x + dir * 16.9f)),
        static_cast<int>(std::lround(y - 5.5f + graze)),
        0.9f,
        BLACK
    );
    DrawEyeWithGlint(animal, time, x + dir * 12.2f, y - 6.6f + graze, 1.35f, Color{ 255, 222, 78, 255 }, wolfDark, false);
}

void EnvironmentDrawAnimals::DrawIbex(const AmbientAnimal& animal, float time) const {
    const float bob = ComputeWalkBob(animal, time, 6.8f, 1.7f);
    const float graze = ComputeGrazeDrop(animal, time, 2.0f) + ComputeHeadNod(animal, time, 0.5f);
    const float x = animal.position.x;
    const float y = animal.position.y - bob;
    const float dir = animal.direction;

    const Color coatBrown = Color{ 162, 124, 86, 255 };
    const Color coatFar = Color{ 116, 86, 56, 255 };
    const Color bellyLight = Color{ 222, 208, 188, 255 };
    const Color hornColor = Color{ 66, 50, 38, 255 };
    const Color hoofCol = Color{ 34, 28, 24, 255 };

    DrawGroundShadow(x, y + 7.8f, 12.6f, 4.0f, 64);
    DrawQuadLegs(animal, time, y + 1.0f, -6.0f, 4.0f, 6, coatBrown, coatFar, &hoofCol);

    const std::vector<Vector2> ibexPoly = {
        { -10.5f, -6.2f },
        {  -2.5f, -8.2f },
        {   5.5f, -8.0f },
        {   9.5f, -10.2f },
        {  15.0f, -8.2f },
        {  15.4f, -4.5f },
        {  11.0f, -3.5f },
        {   7.5f,  1.8f },
        {  -8.5f,  1.8f },
        { -10.5f, -1.5f }
    };
    DrawOrganicSilhouette(x, y, dir, ibexPoly, coatBrown, hornColor, 1.35f, 7.5f, graze);

    DrawRectangle(
        static_cast<int>(std::lround(x + dir * 3.5f - (dir < 0.0f ? 5.0f : 0.0f))),
        static_cast<int>(std::lround(y - 2.5f)),
        5,
        4,
        bellyLight
    );
    DrawEyeWithGlint(animal, time, x + dir * 11.5f, y - 7.2f + graze, 1.35f, BLACK, hornColor);
    DrawLineEx({ x + dir * 13.0f, y - 3.2f + graze }, { x + dir * 11.8f, y - 0.2f + graze }, 1.7f, hornColor);

    const Vector2 h0 = { x + dir * 10.2f, y - 9.8f + graze };
    const Vector2 h1 = { x + dir * 6.2f, y - 16.6f + graze };
    const Vector2 h2 = { x + dir * 0.4f, y - 16.0f + graze };
    const Vector2 h3 = { x - dir * 3.4f, y - 11.2f + graze };
    DrawLineEx(h0, h1, 3.8f, hornColor);
    DrawLineEx(h1, h2, 3.1f, hornColor);
    DrawLineEx(h2, h3, 2.4f, hornColor);
    DrawLineEx({ x + dir * 8.6f, y - 11.8f + graze }, { x + dir * 7.8f, y - 14.0f + graze }, 1.25f, bellyLight);
    DrawLineEx({ x + dir * 6.0f, y - 16.3f + graze }, { x + dir * 5.6f, y - 14.3f + graze }, 1.25f, bellyLight);
    DrawLineEx({ x + dir * 3.0f, y - 16.3f + graze }, { x + dir * 2.7f, y - 14.3f + graze }, 1.25f, bellyLight);
}