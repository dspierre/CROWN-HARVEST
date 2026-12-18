#include "NexusElfiqueApp.h"
#include <algorithm>
#include <cmath>
using V = NexusElfiqueApp::V;
using C = NexusElfiqueApp::C;
const std::array<NexusElfiqueApp::Sort, NexusElfiqueApp::NB_SORTS> NexusElfiqueApp::SORTS{{
    {"Voile de Brume Argentée", Motif::Voile, FamilleSon::Vent, C(170, 195, 255), C(240, 245, 255), 2.6f, 0.10f, 0.f},
    {"Essaim de Lucioles Féeriques", Motif::Lucioles, FamilleSon::Carillon, C(255, 205, 90), C(190, 255, 140), 3.2f, 0.14f, 0.f},
    {"Cascade de Rosée Céleste", Motif::Cascade, FamilleSon::Eau, C(90, 190, 255), C(200, 240, 255), 2.8f, 0.12f, 1.5f},
    {"Ramure d'Argent", Motif::Ramure, FamilleSon::Carillon, C(200, 220, 255), C(140, 160, 255), 2.4f, 0.18f, 2.0f},
    {"Galop des Cascades", Motif::Galop, FamilleSon::Vent, C(90, 225, 235), C(255, 245, 210), 2.0f, 0.12f, 3.5f},
    {"Éclat des Cimes", Motif::Rayons, FamilleSon::Carillon, C(255, 220, 130), C(255, 250, 220), 2.8f, 0.22f, 0.f},
    {"Larmes de la Source", Motif::Gouttes, FamilleSon::Eau, C(100, 170, 255), C(190, 230, 255), 2.8f, 0.10f, 0.f},
    {"Écho de la Tour Elfique", Motif::Onde, FamilleSon::Vent, C(160, 200, 255), C(255, 220, 150), 2.6f, 0.14f, 2.5f},
    {"Tourbillon de Poussière d'Or", Motif::Tourbillon, FamilleSon::Foudre, C(255, 180, 50), C(255, 240, 180), 3.0f, 0.20f, 2.5f},
    {"Foudre de Brume Sylvestre", Motif::Foudre, FamilleSon::Foudre, C(120, 200, 255), C(255, 255, 255), 1.4f, 0.62f, 11.f},
    {"Éveil de la Forêt Ancestrale", Motif::Eveil, FamilleSon::Carillon, C(90, 240, 150), C(255, 215, 110), 3.5f, 0.52f, 9.f},
}};
float NexusElfiqueApp::alea(float a, float b) const {
    return std::uniform_real_distribution<float>(a, b)(rng_);
}
float NexusElfiqueApp::borne(float x) {
    return std::clamp(x, 0.f, 1.f);
}
C NexusElfiqueApp::alpha(C c, float a) {
    c.a = static_cast<sf::Uint8>(borne(a) * 255.f);
    return c;
}

C NexusElfiqueApp::melange(C a, C b, float t) {
    auto m = [t](int x, int y) { return static_cast<sf::Uint8>(x + (y - x) * t); };
    return C(m(a.r, b.r), m(a.g, b.g), m(a.b, b.b), m(a.a, b.a));
}
V NexusElfiqueApp::polaire(float angle, float r) {
    return {std::cos(angle) * r, std::sin(angle) * r};
}
V NexusElfiqueApp::bezier(V p0, V p1, V p2, V p3, float u) {
    float m = 1.f - u;
    return p0 * (m * m * m) + p1 * (3 * m * m * u) + p2 * (3 * m * u * u) + p3 * (u * u * u);
}
void NexusElfiqueApp::halo(sf::RenderTarget& t, V c, float rx, float ry, C col, float a) {
    sf::VertexArray v(sf::TriangleFan);
    v.append({c, alpha(col, a)});
    for (int i = 0; i <= 40; ++i) {
        float g = i * 2.f * PI_VAL / 40.f;
        v.append({c + V(std::cos(g) * rx, std::sin(g) * ry), alpha(col, 0.f)});
    }
    t.draw(v, sf::BlendAdd);
}
void NexusElfiqueApp::halo(sf::RenderTarget& t, V c, float r, C col, float a) {
    halo(t, c, r, r, col, a);
}
void NexusElfiqueApp::disque(sf::RenderTarget& t, V c, float r, C col) {
    sf::CircleShape s(r, 40);
    s.setOrigin(r, r);
    s.setPosition(c);
    s.setFillColor(col);
    t.draw(s);
}

void NexusElfiqueApp::poly(sf::RenderTarget& t, const std::vector<V>& pts, C haut, C bas) {
    float y0 = pts[0].y, y1 = pts[0].y;
    for (auto& p : pts) { y0 = std::min(y0, p.y); y1 = std::max(y1, p.y); }
    sf::VertexArray v(sf::TriangleFan);
    for (auto& p : pts) v.append({p, melange(haut, bas, (p.y - y0) / std::max(1.f, y1 - y0))});
    t.draw(v);
}

void NexusElfiqueApp::fuseau(sf::RenderTarget& t, V a, V b, float ra, float rb, C col) {
    V d = b - a;
    float l = std::max(0.001f, std::hypot(d.x, d.y));
    V n(-d.y / l, d.x / l);
    poly(t, {a + n * ra, b + n * rb, b - n * rb, a - n * ra}, col, col);
    disque(t, a, ra, col);
    disque(t, b, rb, col);
}

void NexusElfiqueApp::ruban(sf::RenderTarget& t, V p0, V p1, V p2, V p3, float largeur, C col, float a,
                             float debut, float fin) {
    sf::VertexArray v(sf::TriangleStrip);
    for (int i = 0; i <= 48; ++i) {
        float k = i / 48.f;
        float u = debut + (fin - debut) * k;
        V p = bezier(p0, p1, p2, p3, u);
        V d = bezier(p0, p1, p2, p3, std::min(1.f, u + 0.01f)) - bezier(p0, p1, p2, p3, std::max(0.f, u - 0.01f));
        float l = std::max(0.001f, std::hypot(d.x, d.y));
        V n(-d.y / l, d.x / l);
        float e = std::sin(k * PI_VAL);
        v.append({p + n * (largeur * e), alpha(col, a * e)});
        v.append({p - n * (largeur * e), alpha(col, 0.f)});
    }
    t.draw(v, sf::BlendAdd);
}

void NexusElfiqueApp::anneau(sf::RenderTarget& t, V c, float rx, float ry, float ep, C col, float a) {
    sf::VertexArray v(sf::TriangleStrip);
    for (int i = 0; i <= 72; ++i) {
        float g = i * 2.f * PI_VAL / 72.f;
        V d(std::cos(g), std::sin(g));
        v.append({c + V(d.x * rx, d.y * ry), alpha(col, a)});
        v.append({c + V(d.x * (rx + ep), d.y * (ry + ep * ry / std::max(1.f, rx))), alpha(col, 0.f)});
    }
    t.draw(v, sf::BlendAdd);
}

void NexusElfiqueApp::rectArrondi(sf::RenderTarget& t, sf::FloatRect r, float ray, C fond, C bord, float ep) {
    sf::ConvexShape s(32);
    const V coins[4] = {{r.left + r.width - ray, r.top + ray}, {r.left + r.width - ray, r.top + r.height - ray},
                        {r.left + ray, r.top + r.height - ray}, {r.left + ray, r.top + ray}};
    for (int i = 0; i < 32; ++i) {
        int q = i / 8;
        s.setPoint(i, coins[q] + polaire(-PI_VAL / 2 + q * PI_VAL / 2 + (i % 8) / 7.f * PI_VAL / 2, ray));
    }
    s.setFillColor(fond);
    s.setOutlineColor(bord);
    s.setOutlineThickness(ep);
    t.draw(s);
}

void NexusElfiqueApp::pin(sf::RenderTarget& t, V base, float h, C col) {
    fuseau(t, base, base - V(0, h * 0.5f), h * 0.022f, h * 0.012f, col);
    for (int i = 0; i < 7; ++i) {
        float y = base.y - h * 0.18f - i * h * 0.12f, w = h * 0.22f * (1 - i / 8.5f);
        poly(t, {{base.x, y - h * 0.2f}, {base.x + w, y + h * 0.02f}, {base.x, y - h * 0.035f},
                 {base.x - w, y + h * 0.02f}}, col, col);
    }
}

void NexusElfiqueApp::patte(sf::RenderTarget& t, V hanche, V genou, V sabot, C col) {
    fuseau(t, hanche, genou, 13, 5.5f, col);
    fuseau(t, genou, sabot, 5.5f, 3.5f, col);
    fuseau(t, sabot, sabot + V(5, 6), 4.5f, 5, C(92, 100, 122));
}

void NexusElfiqueApp::boisCerf(sf::RenderTarget& t, V base, float miroir) {
    const C col = miroir > 0 ? C(255, 232, 178) : C(196, 176, 142);
    auto P = [&](float x, float y) { return base + V(x * miroir, y); };
    V a = P(16, -34), b = P(30, -70), c = P(24, -106);
    fuseau(t, base, a, 5.5f, 4.5f, col);
    fuseau(t, a, b, 4.5f, 3.5f, col);
    fuseau(t, b, c, 3.5f, 1, col);
    fuseau(t, a, P(48, -46), 3.5f, 1, col);
    fuseau(t, P(48, -46), P(58, -70), 2.5f, 0.8f, col);
    fuseau(t, b, P(60, -86), 3, 0.8f, col);
    fuseau(t, P(27, -88), P(6, -112), 2.5f, 0.8f, col);
    fuseau(t, P(6, -16), P(32, -12), 3, 0.8f, col);
}

V NexusElfiqueApp::pointBois() const {
    float souffle = std::sin(tempsGlobal_ * 1.8f) * 1.5f;
    return {744.f, 184.f + souffle};
}

template <typename Gen>
void NexusElfiqueApp::remplirTampon(sf::SoundBuffer& buf, float duree, Gen&& generateur) {
    const std::size_t nb = static_cast<std::size_t>(duree * SAMPLE_RATE);
    std::vector<sf::Int16> samples(nb, 0);
    for (std::size_t i = 0; i < nb; ++i) {
        float t = static_cast<float>(i) / SAMPLE_RATE;
        float env = borne(std::min(t * 14.f, (duree - t) * 3.5f));
        float val = std::clamp(generateur(t, duree) * env, -0.95f, 0.95f);
        samples[i] = static_cast<sf::Int16>(val * 32767.f);
    }
    buf.loadFromSamples(samples.data(), samples.size(), 1, SAMPLE_RATE);
}

void NexusElfiqueApp::initialiserAudio() {
    remplirTampon(buffersSons_[static_cast<int>(FamilleSon::Nexus)], 1.6f, [](float t, float) {
        return 0.25f * std::sin(2.f * PI_VAL * 110.f * t)
             + 0.22f * std::sin(2.f * PI_VAL * (220.f + t * 140.f) * t)
             + 0.18f * std::sin(2.f * PI_VAL * (440.f + t * 220.f) * t)
             + 0.12f * std::sin(2.f * PI_VAL * (659.25f + t * 260.f) * t);
    });
    remplirTampon(buffersSons_[static_cast<int>(FamilleSon::Eau)], 1.3f, [this](float t, float) {
        static float lp = 0.f;
        float blanc = alea(-1.f, 1.f);
        lp += (0.08f + 0.04f * std::sin(2.f * PI_VAL * 2.2f * t)) * (blanc - lp);
        float goutte = std::sin(2.f * PI_VAL * (680.f + 180.f * std::sin(17.f * t)) * t)
                     * std::max(0.f, std::sin(2.f * PI_VAL * 5.5f * t));
        return lp * 1.4f + goutte * 0.12f;
    });
    remplirTampon(buffersSons_[static_cast<int>(FamilleSon::Vent)], 1.4f, [this](float t, float) {
        static float lpVent = 0.f;
        float souffle = alea(-1.f, 1.f);
        lpVent += (0.025f + 0.015f * std::sin(2.f * PI_VAL * 1.4f * t)) * (souffle - lpVent);
        return lpVent * 2.1f + 0.08f * std::sin(2.f * PI_VAL * (196.f + 24.f * std::sin(3.f * t)) * t);
    });
    remplirTampon(buffersSons_[static_cast<int>(FamilleSon::Foudre)], 0.75f, [this](float t, float) {
        float claquement = std::exp(-t * 14.f) * alea(-1.f, 1.f);
        float arc = std::exp(-t * 7.f) * (0.4f * std::sin(2.f * PI_VAL * 145.f * t)
                                        + 0.25f * std::sin(2.f * PI_VAL * 523.f * t));
        float etincelles = (alea(0.f, 1.f) > 0.965f) ? alea(-0.5f, 0.5f) : 0.f;
        return claquement * 0.7f + arc + etincelles;
    });
    remplirTampon(buffersSons_[static_cast<int>(FamilleSon::Carillon)], 1.35f, [](float t, float) {
        const std::array<float, 5> notes{587.33f, 783.99f, 880.0f, 1174.66f, 1567.98f};
        float s = 0.f;
        for (std::size_t n = 0; n < notes.size(); ++n) {
            float debut = n * 0.14f;
            if (t >= debut) {
                float dtNote = t - debut;
                float envNote = std::exp(-dtNote * 4.2f) * borne(dtNote * 80.f);
                s += envNote * (0.22f * std::sin(2.f * PI_VAL * notes[n] * dtNote)
                               + 0.07f * std::sin(2.f * PI_VAL * notes[n] * 2.f * dtNote));
            }
        }
        return s;
    });

    for (std::size_t i = 0; i < buffersSons_.size(); ++i) {
        sons_[i].setBuffer(buffersSons_[i]);
    }
}

void NexusElfiqueApp::initialiserPolice() {
    for (const char* chemin : {"police.ttf",
                               "C:/Windows/Fonts/georgia.ttf",
                               "/System/Library/Fonts/Supplemental/Georgia.ttf",
                               "/usr/share/fonts/truetype/dejavu/DejaVuSerif.ttf",
                               "/usr/share/fonts/TTF/DejaVuSerif.ttf"}) {
        if (font_.loadFromFile(chemin)) { policeOk_ = true; break; }
    }
}

void NexusElfiqueApp::initialiserDecor() {
    sf::ContextSettings reglages;
    reglages.antialiasingLevel = std::min(8u, sf::RenderTexture::getMaximumAntialiasingLevel());
    fondDecor_.create(1200, 720, reglages);
    calqueMonture_.create(1200, 720, reglages);
    fondDecor_.clear();

    poly(fondDecor_, {{0, 0}, {1200, 0}, {1200, 500}, {0, 500}}, C(8, 12, 36), C(36, 82, 100));
    for (int i = 0; i < 170; ++i) etoiles_.push_back({alea(0, 1200), alea(0, 300)});

    halo(fondDecor_, {905, 105}, 210, C(120, 160, 220), 0.45f);
    disque(fondDecor_, {905, 105}, 46, C(236, 242, 255));
    disque(fondDecor_, {893, 94}, 9, C(214, 224, 246));
    disque(fondDecor_, {920, 118}, 13, C(218, 228, 248));
    disque(fondDecor_, {912, 86}, 5, C(214, 224, 246));

    auto crete = [&](float base, float amp, float phase, C col) {
        for (float x = 0; x < 1200; x += 12) {
            auto y = [&](float u) {
                return base - amp * std::abs(std::sin(u * 0.0052f + phase)) - amp * 0.3f * std::sin(u * 0.019f + phase * 3);
            };
            poly(fondDecor_, {{x, y(x)}, {x + 12, y(x + 12)}, {x + 12, 505}, {x, 505}}, col, col);
        }
    };
    crete(360, 130, 0.6f, C(31, 58, 92));
    crete(415, 90, 2.4f, C(25, 52, 76));
    halo(fondDecor_, {600, 440}, 760, 110, C(90, 160, 170), 0.28f);
    for (int i = 0; i < 55; ++i) pin(fondDecor_, {i * 23.f + alea(-9, 9), 488}, alea(80, 175), C(18, 44, 58));
    halo(fondDecor_, {600, 485}, 760, 70, C(90, 160, 170), 0.24f);
    for (int i = 0; i < 9; ++i) {
        pin(fondDecor_, {i * 28.f - 20 + alea(-10, 10), 510}, alea(170, 340) * (1 - i * 0.06f), C(7, 22, 31));
        pin(fondDecor_, {1220 - i * 25.f + alea(-10, 10), 510}, alea(190, 420) * (1 - i * 0.07f), C(7, 22, 31));
    }

    poly(fondDecor_, {{975, 260}, {1035, 225}, {1120, 245}, {1150, 500}, {950, 500}}, C(30, 50, 68), C(14, 28, 40));
    poly(fondDecor_, {{0, 495}, {1200, 495}, {1200, 720}, {0, 720}}, C(24, 62, 56), C(4, 14, 18));
    halo(fondDecor_, {640, 512}, 420, 55, C(120, 200, 190), 0.3f);
    for (int i = 0; i < 900; ++i) {
        V p(alea(0, 1200), alea(497, 560));
        fuseau(fondDecor_, p, p + V(alea(-4, 4), -alea(4, 13)), 1.2f, 0.2f,
               melange(C(20, 60, 52), C(62, 128, 100), alea(0, 1)));
    }
    for (int i = 0; i < 70; ++i) {
        V p(alea(0, 1200), alea(502, 548));
        C col = i % 2 ? C(150, 210, 255) : C(255, 220, 160);
        halo(fondDecor_, p, 9, col, 0.5f);
        disque(fondDecor_, p, 1.6f, col);
    }
    fondDecor_.display();
}

void NexusElfiqueApp::jouerSon(FamilleSon famille, float volume, float pitch) {
    auto& snd = sons_[static_cast<int>(famille)];
    snd.stop();
    snd.setVolume(std::clamp(volume, 0.f, 100.f));
    snd.setPitch(std::clamp(pitch, 0.5f, 2.f));
    snd.play();
}

void NexusElfiqueApp::declencherCamera(C couleur, float intensiteFlash, float intensiteSecousse) {
    couleurFlash_ = couleur;
    flash_ = std::max(flash_, borne(intensiteFlash));
    secousse_ = std::max(secousse_, std::max(0.f, intensiteSecousse));
}

void NexusElfiqueApp::ajouterParticule(V pos, V vel, float rayon, float vie, C col, float angle, float orbite) {
    particules_.push_back({pos, vel, rayon, angle, orbite, 0.f, vie, col});
}

void NexusElfiqueApp::genererEclairs(V cible) {
    eclairs_.clear();
    for (int e = 0; e < 4; ++e) {
        V depart(cible.x + alea(-260.f, 260.f), -10.f);
        V fin = e == 0 ? cible : V(cible.x + alea(-220.f, 220.f), alea(380.f, 500.f));
        std::vector<V> pts;
        for (int i = 0; i <= 12; ++i) {
            float u = i / 12.f;
            float j = (i == 0 || i == 12) ? 0.f : alea(-26.f, 26.f);
            pts.push_back(depart + (fin - depart) * u + V(j, 0.f));
        }
        eclairs_.push_back(pts);
    }
}

void NexusElfiqueApp::construireNexus() {
    if (nexusConstruit_) return;
    nexusConstruit_ = true;
    jouerSon(FamilleSon::Nexus, 62.f, 1.f);
    declencherCamera(C(170, 225, 255), 0.28f, 4.5f);
}

void NexusElfiqueApp::declencherSort(int i, bool avecCamera) {
    if (i < 0 || i >= NB_SORTS) return;
    selectionSort_ = i;
    sortActif_ = i;
    tempsSort_ = regenEclair_ = 0.f;
    centreSortActif_ = centreScene_;
    particules_.clear();

    const Sort& s = SORTS[i];
    V bois = pointBois();
    jouerSon(s.familleSon, 56.f, alea(0.95f, 1.06f));
    if (avecCamera) declencherCamera(s.c2, s.intensiteFlash, s.intensiteSecousse);

    auto teinte = [&](int k) { return k % 2 ? s.c1 : s.c2; };
    switch (s.motif) {
        case Motif::Voile:
            for (int k = 0; k < 90; ++k)
                ajouterParticule(centreScene_ + V(alea(-300, 300), alea(-100, 100)), {alea(10, 45), alea(-12, 8)},
                                 alea(1, 2.5f), s.duree, teinte(k));
            break;
        case Motif::Lucioles:
            for (int k = 0; k < 130; ++k)
                ajouterParticule(centreScene_ + V(alea(-270, 270), alea(-160, 120)), {alea(-18, 18), alea(-24, 8)},
                                 alea(1.8f, 3.8f), s.duree, teinte(k), alea(0, 2 * PI_VAL));
            break;
        case Motif::Cascade:
            for (int k = 0; k < 280; ++k)
                ajouterParticule({centreScene_.x + alea(-190, 190), alea(-500, 40)}, {alea(-8, 8), alea(260, 400)},
                                 alea(1.2f, 3), s.duree, teinte(k));
            break;
        case Motif::Ramure:
            for (int k = 0; k < 90; ++k) {
                float a = alea(-PI_VAL, 0);
                ajouterParticule(bois + polaire(a, alea(15, 70)), polaire(a, alea(15, 60)),
                                 alea(1, 3), s.duree, teinte(k));
            }
            break;
        case Motif::Galop:
            for (int k = 0; k < 150; ++k)
                ajouterParticule({centreScene_.x + alea(-420, 60), alea(380, 500)}, {alea(120, 380), alea(-70, -5)},
                                 alea(1, 3), alea(0.8f, s.duree), teinte(k));
            break;
        case Motif::Rayons:
            for (int k = 0; k < 90; ++k)
                ajouterParticule({centreScene_.x + alea(-330, 330), alea(40, 480)}, {alea(2, 14), alea(8, 30)},
                                 alea(1, 2.8f), s.duree, teinte(k), alea(0, 2 * PI_VAL));
            break;
        case Motif::Gouttes:
            for (int k = 0; k < 130; ++k)
                ajouterParticule({centreScene_.x + alea(-320, 320), alea(-320, 260)}, {0, alea(150, 260)},
                                 alea(1.8f, 3.6f), s.duree, teinte(k));
            break;
        case Motif::Onde:
            for (int k = 0; k < 70; ++k) {
                float a = alea(0, 2 * PI_VAL);
                ajouterParticule(centreScene_, polaire(a, alea(60, 190)), alea(1, 2.5f), s.duree, teinte(k));
            }
            break;
        case Motif::Tourbillon:
            for (int k = 0; k < 320; ++k) {
                float a = alea(0, 2 * PI_VAL);
                float r = alea(45, 225);
                ajouterParticule(centreScene_ + V(std::cos(a) * r, std::sin(a) * r * 0.34f + 40.f),
                                 {0, -alea(10, 28)}, alea(1.2f, 3), s.duree, teinte(k), a, r);
            }
            break;
        case Motif::Foudre:
            genererEclairs(bois);
            for (int k = 0; k < 80; ++k)
                ajouterParticule(bois, polaire(alea(0, 2 * PI_VAL), alea(50, 280)), alea(1, 2.5f),
                                 alea(0.4f, 1.3f), teinte(k));
            break;
        case Motif::Eveil:
            for (int k = 0; k < 260; ++k) {
                float a = alea(0, 2 * PI_VAL);
                ajouterParticule(bois, polaire(a, alea(30, 260)), alea(1.2f, 4), alea(1.8f, s.duree),
                                 k % 3 ? teinte(k) : C(130, 255, 160));
            }
            break;
    }
}

sf::FloatRect NexusElfiqueApp::zoneSorcier() const {
    return {490.f, 220.f, 290.f, 285.f};
}
bool NexusElfiqueApp::clicSurSorcier(V souris) const {
    return sorcierApparu_ && zoneSorcier().contains(souris);
}
sf::FloatRect NexusElfiqueApp::zoneBouton(int i) const {
    return {52.f + i * 100.f, 612.f, 96.f, 88.f};
}

int NexusElfiqueApp::boutonSous(V souris) const {
    if (!uiVisible_ || glisseUi_ < 1.f) return -1;
    for (int i = 0; i < NB_SORTS; ++i)
        if (zoneBouton(i).contains(souris)) return i;
    return -1;
}

void NexusElfiqueApp::traiterEvenements() {
    sf::Event ev;
    while (fenetre_.pollEvent(ev)) {
        if (ev.type == sf::Event::Closed) fenetre_.close();
        if (ev.type == sf::Event::MouseButtonPressed && ev.mouseButton.button == sf::Mouse::Left) {
            V clic = fenetre_.mapPixelToCoords({ev.mouseButton.x, ev.mouseButton.y});
            if (!nexusConstruit_ && boutonEveil_.contains(clic)) {
                construireNexus();
            } else if (clicSurSorcier(clic)) {
                barreSortsOuverte_ = true;
                uiVisible_ = true;
                declencherCamera(C(255, 232, 165), 0.22f, 2.5f);
            } else if (int i = boutonSous(clic); i >= 0) {
                declencherSort(i);
            }
        }
        if (ev.type == sf::Event::KeyPressed) {
            auto k = ev.key.code;
            if (k == sf::Keyboard::N) construireNexus();
            if (uiVisible_) {
                if (k >= sf::Keyboard::Num1 && k <= sf::Keyboard::Num9) declencherSort(k - sf::Keyboard::Num1);
                else if (k == sf::Keyboard::Num0) declencherSort(9);
                else if (k == sf::Keyboard::Enter || k == sf::Keyboard::Space) declencherSort(10);
            }
        }
    }
}

void NexusElfiqueApp::mettreAJourEtat(float dt) {
    tempsGlobal_ += dt;
    if (nexusConstruit_ && !sorcierApparu_) {
        progNexus_ = std::min(1.f, progNexus_ + dt * 0.8f);
        if (progNexus_ >= 1.f) {
            sorcierApparu_ = true;
            uiVisible_ = barreSortsOuverte_;
            declencherCamera(C(255, 232, 165), 0.35f, 5.f);
        }
    }
    if (sorcierApparu_) apparitionMonture_ = std::min(1.f, apparitionMonture_ + dt * 1.1f);
    if (uiVisible_) glisseUi_ = std::min(1.f, glisseUi_ + dt * 2.5f);
    phaseSecousse_ += dt * 42.f;
    flash_ = std::max(0.f, flash_ - dt * 2.8f);
    secousse_ *= std::pow(0.015f, dt);
    if (secousse_ < 0.05f) secousse_ = 0.f;
    if (sortActif_ >= 0) {
        const Sort& s = SORTS[sortActif_];
        tempsSort_ += dt;
        if (tempsSort_ >= s.duree) {
            sortActif_ = -1;
            particules_.clear();
        } else {
            if (s.motif == Motif::Foudre && (regenEclair_ += dt) > 0.09f) {
                declencherCamera(s.c2, 0.25f, 5.5f);
            }
            for (auto& p : particules_) {
                p.age += dt;
                if (s.motif == Motif::Tourbillon) {
                    p.angle += (360.f / std::max(25.f, p.orbite)) * dt;
                    p.pos = centreSortActif_ + V(std::cos(p.angle) * p.orbite,
                                              std::sin(p.angle) * p.orbite * 0.34f + 40.f + p.vel.y * p.age);
                } else {
                    p.pos += p.vel * dt;
                    if (s.motif == Motif::Lucioles) {
                        p.angle += 2.6f * dt;
                        p.pos += V(std::cos(p.angle) * 42.f, std::sin(p.angle * 1.3f) * 32.f) * dt;
                    }
                    if (s.motif == Motif::Eveil) p.vel = p.vel * std::pow(0.35f, dt) + V(0.f, -18.f * dt);
                }
            }
            if (s.motif == Motif::Foudre && regenEclair_ > 0.09f) {
                regenEclair_ = 0.f;
                genererEclairs(eclairs_[0].back());
            }
        }
    }
}

void NexusElfiqueApp::ecrire(const std::string& s, V centre, unsigned taille, C col) {
    if (!policeOk_) return;
    sf::Text txt(sf::String::fromUtf8(s.begin(), s.end()), font_, taille);
    auto b = txt.getLocalBounds();
    txt.setOrigin(std::round(b.left + b.width / 2), std::round(b.top + b.height / 2));
    txt.setPosition(std::round(centre.x), std::round(centre.y));
    txt.setFillColor(C(0, 0, 0, static_cast<sf::Uint8>(col.a * 0.7f)));
    txt.move(1.f, 2.f);
    fenetre_.draw(txt);
    txt.move(-1.f, -2.f);
    txt.setFillColor(col);
    fenetre_.draw(txt);
}

void NexusElfiqueApp::dessinerDecorAnime() {
    fenetre_.draw(sf::Sprite(fondDecor_.getTexture()));
    for (size_t i = 0; i < etoiles_.size(); ++i) {
        V e = etoiles_[i];
        if (std::hypot(e.x - 905, e.y - 105) < 56) continue;
        float a = 0.35f + 0.35f * std::sin(tempsGlobal_ * 1.7f + i);
        disque(fenetre_, e, i % 9 == 0 ? 1.7f : 0.9f, alpha(C(225, 235, 255), a));
    }
    for (int c = 0; c < 3; ++c) {
        float x = 995.f + c * 42, y = 250.f + c * 14, w = 15.f - c * 3;
        ruban(fenetre_, {x, y - 30}, {x - 4, y + 80}, {x - 10, 420}, {x - 14, 540}, w * 1.5f, C(140, 200, 240), 0.55f);
        for (int g = 0; g < 26; ++g) {
            float u = std::fmod(tempsGlobal_ * 0.55f + g / 26.f + c * 0.31f, 1.f);
            V p(x - 12 * u + std::sin(g * 7.f) * w * 0.5f, y + u * u * (495 - y));
            fuseau(fenetre_, p, p + V(0, 5 + u * 14), 0.9f, 0.3f, alpha(C(210, 240, 255), 0.65f));
        }
    }
    halo(fenetre_, {1020, 498}, 110, 30, C(170, 220, 240), 0.5f);
    for (int i = 0; i < 6; ++i)
        halo(fenetre_, {std::fmod(i * 260.f + tempsGlobal_ * (7 + i), 1500.f) - 150, 470.f + (i % 3) * 18},
             220, 28, C(140, 190, 210), 0.11f);
    for (int i = 0; i < 40; ++i) {
        V p(std::fmod(i * 97.f + std::sin(tempsGlobal_ * 0.4f + i) * 40 + 1200, 1200.f),
            480 - std::fmod(tempsGlobal_ * (6 + i % 5 * 2) + i * 61.f, 360.f));
        halo(fenetre_, p, 7, C(200, 255, 190), 0.3f + 0.25f * std::sin(tempsGlobal_ * 2 + i));
    }
}

void NexusElfiqueApp::dessinerNexus() {
    if (!nexusConstruit_) return;
    float e = progNexus_ * progNexus_ * (3 - 2 * progNexus_);
    auto P = [&](float x, float h) { return V(posNexus_.x + x, posNexus_.y - h * e); };
    const C clair(232, 240, 250), ombre(128, 156, 188), or_(232, 200, 120);

    halo(fenetre_, P(0, 190), 170, 250, C(110, 170, 255), 0.22f * e);
    halo(fenetre_, posNexus_, 150, 28, C(150, 220, 255), 0.55f * e);
    for (int i = 0; i < 3; ++i) {
        float w = 92.f - i * 14, h = i * 11.f;
        poly(fenetre_, {P(-w, h), P(-w + 6, h + 11), P(w - 6, h + 11), P(w, h)}, C(150, 175, 198), C(70, 96, 120));
    }
    for (float s : {-1.f, 1.f}) {
        poly(fenetre_, {P(s * 66, 33), P(s * 58, 130), P(s * 40, 130), P(s * 36, 33)}, clair, ombre);
        poly(fenetre_, {P(s * 68, 126), P(s * 49, 205), P(s * 30, 126)}, C(120, 190, 200), C(45, 92, 122));
        fuseau(fenetre_, P(s * 69, 127), P(s * 29, 127), 2.5f, 2.5f, or_);
        disque(fenetre_, P(s * 49, 207), 4, or_);
    }
    poly(fenetre_, {P(-34, 33), P(-22, 215), P(0, 215), P(0, 33)}, C(246, 250, 255), C(160, 186, 212));
    poly(fenetre_, {P(0, 33), P(0, 215), P(22, 215), P(34, 33)}, C(188, 208, 232), C(108, 134, 168));
    fuseau(fenetre_, P(-33, 110), P(33, 110), 3, 3, or_);
    fuseau(fenetre_, P(-25, 213), P(25, 213), 3.5f, 3.5f, or_);
    poly(fenetre_, {P(-30, 215), P(0, 318), P(0, 215)}, C(140, 215, 215), C(60, 120, 150));
    poly(fenetre_, {P(0, 215), P(0, 318), P(30, 215)}, C(90, 160, 180), C(36, 76, 108));
    float pulse = 0.75f + 0.25f * std::sin(tempsGlobal_ * 2.5f);
    auto arche = [&](float h, float l, float haut) {
        halo(fenetre_, P(0, h + haut * 0.5f), l * 3, haut, C(255, 205, 110), 0.55f * pulse * e);
        poly(fenetre_, {P(-l, h), P(-l, h + haut * 0.65f), P(0, h + haut), P(l, h + haut * 0.65f), P(l, h)},
             C(255, 244, 190), C(245, 180, 85));
    };
    arche(33, 12, 42);
    arche(130, 7, 30);
    arche(174, 5, 22);
    V c = P(0, 362 + std::sin(tempsGlobal_ * 2.2f) * 6);
    halo(fenetre_, c, 90, C(255, 215, 120), 0.65f * pulse * e);
    anneau(fenetre_, c, 38 * e, (9 + std::sin(tempsGlobal_) * 3) * e, 4, C(150, 220, 255), 0.9f);
    poly(fenetre_, {c + V(0, -30 * e), c + V(14 * e, 0), c + V(0, 0)}, C(255, 252, 225), C(255, 225, 135));
    poly(fenetre_, {c + V(0, -30 * e), c, c + V(-14 * e, 0)}, C(255, 236, 170), C(245, 190, 90));
    poly(fenetre_, {c, c + V(14 * e, 0), c + V(0, 30 * e)}, C(245, 196, 95), C(200, 135, 70));
    poly(fenetre_, {c, c + V(0, 30 * e), c + V(-14 * e, 0)}, C(235, 175, 80), C(170, 110, 65));
    for (int i = 0; i < 6; ++i) {
        float a = tempsGlobal_ * 1.3f + i * PI_VAL / 3;
        halo(fenetre_, c + V(std::cos(a) * 38, std::sin(a) * 10), 7, C(200, 240, 255), 0.9f * e);
    }
    if (progNexus_ < 1.f)
        for (int i = 0; i < 40; ++i)
            halo(fenetre_, P(alea(-70, 70), alea(0, 320)), alea(4, 11), C(180, 225, 255), 0.9f);
}

void NexusElfiqueApp::dessinerCerfEtSorciere() {
    const C blanc(234, 240, 250), dos(178, 192, 220), lumiere(252, 253, 255);
    float souffle = std::sin(tempsGlobal_ * 1.8f) * 1.5f;
    auto B = [&](float x, float y) { return V(x, y + souffle); };

    patte(calqueMonture_, B(565, 405), {548, 448}, {558, 492}, dos);
    patte(calqueMonture_, B(672, 405), {690, 446}, {684, 492}, dos);
    boisCerf(calqueMonture_, B(722, 292), -0.85f);
    fuseau(calqueMonture_, B(548, 385), B(538, 368), 14, 3, blanc);
    fuseau(calqueMonture_, B(575, 397), B(622, 402), 36, 33, blanc);
    fuseau(calqueMonture_, B(622, 402), B(672, 392), 33, 42, blanc);
    fuseau(calqueMonture_, B(590, 381), B(660, 379), 18, 20, lumiere);
    fuseau(calqueMonture_, B(672, 385), B(716, 316), 30, 15, blanc);
    fuseau(calqueMonture_, B(690, 392), B(722, 326), 13, 8, lumiere);
    patte(calqueMonture_, B(578, 408), {590, 450}, {578, 496}, blanc);
    patte(calqueMonture_, B(662, 408), {658, 452}, {668, 496}, blanc);
    fuseau(calqueMonture_, B(716, 312), B(732, 305), 18, 15, blanc);
    fuseau(calqueMonture_, B(732, 308), B(761, 324), 12, 6.5f, blanc);
    disque(calqueMonture_, B(765, 325), 4.5f, C(110, 116, 142));
    fuseau(calqueMonture_, B(708, 302), B(687, 286), 7, 1, blanc);
    fuseau(calqueMonture_, B(705, 301), B(692, 290), 3, 0.5f, C(214, 180, 200));
    halo(calqueMonture_, B(735, 306), 11, C(120, 220, 255), 0.9f);
    disque(calqueMonture_, B(735, 306), 2.8f, C(40, 90, 140));
    boisCerf(calqueMonture_, B(720, 290), 1.f);
    poly(calqueMonture_, {B(590, 368), B(652, 366), B(662, 410), B(622, 424), B(584, 408)}, C(54, 130, 122), C(28, 74, 90));
    fuseau(calqueMonture_, B(584, 408), B(622, 424), 2, 2, C(236, 204, 122));
    fuseau(calqueMonture_, B(622, 424), B(662, 410), 2, 2, C(236, 204, 122));

    float v = std::sin(tempsGlobal_ * 2.6f);
    sf::VertexArray cape(sf::TriangleStrip);
    for (int i = 0; i <= 24; ++i) {
        float u = i / 24.f;
        cape.append({bezier(B(622, 312), B(580, 312 + v * 12), B(545, 355 - v * 10), B(496, 350 + v * 18), u),
                     melange(C(70, 170, 150), C(30, 80, 120, 200), u)});
        cape.append({bezier(B(626, 352), B(600, 386), B(562, 384 + v * 14), B(496, 354 + v * 18), u),
                     melange(C(26, 84, 92), C(24, 60, 100, 180), u)});
    }
    calqueMonture_.draw(cape);
    poly(calqueMonture_, {B(620, 312), B(637, 312), B(642, 348), B(664, 390), B(644, 402), B(612, 372), B(614, 342)},
         C(250, 252, 255), C(150, 190, 225));
    fuseau(calqueMonture_, B(614, 349), B(642, 347), 2.5f, 2.5f, C(236, 204, 122));
    V tete = B(630, 292);
    fuseau(calqueMonture_, B(629, 300), B(629, 313), 4.5f, 5, C(246, 222, 206));
    disque(calqueMonture_, tete, 13, C(250, 228, 212));
    for (int i = 0; i < 7; ++i) {
        V d = tete + V(2.f - i * 2.5f, -10.f + i * 2.f);
        V fin = tete + V(-52.f - i * 6 + (i % 2) * 14, 8.f + i * 9 + std::sin(tempsGlobal_ * 2.8f + i) * 9);
        V prec = d;
        for (int k = 1; k <= 14; ++k) {
            float u = k / 14.f;
            V p = bezier(d, d + V(-26, -10), fin + V(26, -20), fin, u);
            fuseau(calqueMonture_, prec, p, 4.2f * (1.07f - u), 4.2f * (1.0f - u) + 0.3f,
                   i % 2 ? C(255, 228, 160) : C(240, 202, 128));
            prec = p;
        }
    }
    poly(calqueMonture_, {tete + V(-3, -1), tete + V(-18, -13), tete + V(0, 6)}, C(250, 228, 212), C(236, 206, 196));
    fuseau(calqueMonture_, tete + V(-4, -11), tete + V(12, -7), 1.3f, 1.3f, C(236, 204, 122));
    halo(calqueMonture_, tete + V(9, -10), 9, C(130, 230, 255), 1.f);
    disque(calqueMonture_, tete + V(9, -9), 2.6f, C(180, 240, 255));
    disque(calqueMonture_, tete + V(7, -1), 1.7f, C(50, 100, 120));
    V bas(668, 372), haut(650, 248);
    fuseau(calqueMonture_, B(bas.x, bas.y), B(haut.x, haut.y), 2.8f, 2.8f, C(150, 112, 80));
    fuseau(calqueMonture_, B(631, 318), B(648, 338), 6.5f, 4.5f, C(226, 238, 252));
    fuseau(calqueMonture_, B(648, 338), B(662, 328), 4.5f, 3, C(226, 238, 252));
    disque(calqueMonture_, B(662, 328), 4, C(250, 228, 212));
    V orbe = B(649, 239);
    halo(calqueMonture_, orbe, 38, C(120, 230, 255), 0.75f + 0.25f * std::sin(tempsGlobal_ * 4));
    disque(calqueMonture_, orbe, 7, C(215, 250, 255));
    anneau(calqueMonture_, orbe, 11, 11, 3, C(160, 230, 255), 0.8f);
}

void NexusElfiqueApp::dessinerMonture() {
    if (!sorcierApparu_) return;
    calqueMonture_.clear(C(234, 240, 250, 0));
    dessinerCerfEtSorciere();
    calqueMonture_.display();
    halo(fenetre_, {640, 370}, 210, 190, C(130, 190, 255), 0.2f * apparitionMonture_);
    halo(fenetre_, {640, 504}, 190, 24, C(170, 230, 255), 0.45f * apparitionMonture_);
    sf::Sprite s(calqueMonture_.getTexture());
    s.setColor(alpha(C::White, apparitionMonture_));
    fenetre_.draw(s);
    if (apparitionMonture_ < 1.f)
        halo(fenetre_, {640, 350}, 120, 420, C(210, 240, 255), 1.f - apparitionMonture_);
}

void NexusElfiqueApp::dessinerMagie() {
    if (sortActif_ < 0) return;
    const Sort& s = SORTS[sortActif_];
    V bois = pointBois();
    float prog = borne(tempsSort_ / s.duree);
    float f = borne(std::min(tempsSort_ * 5.f, (1.f - prog) * 2.5f));

    halo(fenetre_, centreScene_, 330, 230, s.c1, 0.09f * f);

    switch (s.motif) {
        case Motif::Voile:
            for (int i = 0; i < 9; ++i) {
                float y = centreScene_.y - 130 + i * 30, w = std::sin(tempsSort_ * 2.3f + i * 0.8f) * 55;
                ruban(fenetre_, {centreScene_.x - 340, y + 30}, {centreScene_.x - 120, y - 70 + w},
                      {centreScene_.x + 120, y + 80 - w}, {centreScene_.x + 340, y - 30}, 15, i % 2 ? s.c1 : s.c2, 0.34f * f);
            }
            break;
        case Motif::Cascade:
            for (int i = -3; i <= 3; ++i) {
                float x = centreScene_.x + i * 55 + std::sin(tempsSort_ * 3 + i) * 8;
                ruban(fenetre_, {x, -40}, {x + 14, 150}, {x - 14, 330}, {x, 530}, 18, s.c1, 0.3f * f);
            }
            for (int i = 0; i < 3; ++i) {
                float u = std::fmod(tempsSort_ * 0.8f + i / 3.f, 1.f);
                anneau(fenetre_, {centreScene_.x, 500}, 40 + u * 240, 8 + u * 38, 10, s.c2, (1 - u) * f);
            }
            break;
        case Motif::Ramure:
            halo(fenetre_, bois, 130, s.c1, 0.5f * f);
            for (int i = 0; i < 16; ++i) {
                float a = -PI_VAL - 0.3f + i * (PI_VAL + 0.6f) / 15.f;
                float l = (110 + std::sin(tempsSort_ * 7 + i * 2) * 35) * borne(tempsSort_ * 2);
                ruban(fenetre_, bois, bois + polaire(a - 0.25f, l * 0.45f), bois + polaire(a + 0.25f, l * 0.75f),
                      bois + polaire(a, l), 4, i % 2 ? s.c1 : s.c2, f);
            }
            anneau(fenetre_, bois, 60 + prog * 60, 60 + prog * 60, 8, s.c2, 0.7f * f);
            break;
        case Motif::Galop:
            for (int i = 0; i < 10; ++i) {
                float y = 310 + i * 21, d = std::fmod(tempsSort_ * 1.1f + i * 0.137f, 1.f);
                float x = centreScene_.x - 520 + d * 640;
                ruban(fenetre_, {x, y}, {x + 70, y - 12}, {x + 150, y + 6}, {x + 240, y - 4}, 4,
                      i % 2 ? s.c1 : s.c2, std::sin(d * PI_VAL) * f);
            }
            break;
        case Motif::Rayons:
            for (int i = 0; i < 7; ++i) {
                float x = centreScene_.x - 330 + i * 100 + std::sin(tempsSort_ * 1.2f + i) * 20;
                float a = (0.10f + 0.07f * std::sin(tempsSort_ * 3 + i * 1.7f)) * f;
                sf::VertexArray v(sf::Quads);
                v.append({{x, -10}, alpha(s.c1, a * 2)});
                v.append({{x + 30, -10}, alpha(s.c1, a * 2)});
                v.append({{x + 190, 510}, alpha(s.c1, 0)});
                v.append({{x + 60, 510}, alpha(s.c1, 0)});
                fenetre_.draw(v, sf::BlendAdd);
            }
            halo(fenetre_, {centreScene_.x - 120, 0}, 260, s.c2, 0.5f * f);
            break;
        case Motif::Gouttes:
            for (const auto& p : particules_) {
                if (p.pos.y < 500)
                    ruban(fenetre_, p.pos - V(0, 24), p.pos - V(0, 16), p.pos - V(0, 8), p.pos, 2.5f, p.col, f);
                else {
                    float u = borne((p.pos.y - 500) / 90.f);
                    anneau(fenetre_, {p.pos.x, 500 + std::fmod(p.rayon * 13, 36.f)}, 4 + u * 26, 1.5f + u * 7,
                           3, p.col, (1 - u) * f);
                }
            }
            break;
        case Motif::Onde:
            for (int i = 0; i < 5; ++i) {
                float u = std::fmod(tempsSort_ * 0.7f + i * 0.2f, 1.f);
                anneau(fenetre_, centreScene_, 20 + u * 390, 20 + u * 270, 16, i % 2 ? s.c1 : s.c2, (1 - u) * f);
            }
            break;
        case Motif::Tourbillon:
            halo(fenetre_, {centreScene_.x, 490}, 260, 50, s.c1, 0.28f * f);
            for (int i = 0; i < 4; ++i)
                anneau(fenetre_, {centreScene_.x, centreScene_.y + 110 - i * 58 + std::sin(tempsSort_ * 4 + i) * 8},
                       90 + i * 36.f, 22 + i * 9.f, 6, s.c1, 0.45f * f);
            break;
        case Motif::Foudre:
            halo(fenetre_, bois, 190, s.c1, 0.8f * f);
            for (const auto& pts : eclairs_)
                for (size_t i = 1; i < pts.size(); ++i) {
                    V a = pts[i - 1], b = pts[i], d = b - a;
                    ruban(fenetre_, a - d * 0.2f, a + d * 0.2f, a + d * 0.8f, b + d * 0.2f, 12, s.c1, 0.8f * f);
                    ruban(fenetre_, a - d * 0.2f, a + d * 0.2f, a + d * 0.8f, b + d * 0.2f, 3, s.c2, f);
                }
            break;
        case Motif::Eveil:
            halo(fenetre_, bois, 80 + prog * 420, s.c2, 0.55f * (1 - prog));
            anneau(fenetre_, {centreScene_.x, 495}, 50 + prog * 520, 10 + prog * 80, 24, s.c1, f);
            for (int i = 0; i < 18; ++i) {
                float x = centreScene_.x + (i - 8.5f) * 46, h = 90 + (i * 53 % 130);
                float w = std::sin(tempsSort_ * 2 + i) * 30;
                ruban(fenetre_, {x, 510}, {x - 30 + w, 510 - h * 0.4f}, {x + 30 - w, 510 - h * 0.7f},
                      {x + w, 510 - h}, 5, s.c1, f, 0.f, borne(tempsSort_ * 0.9f));
            }
            break;
        default:
            break;
    }

    for (const auto& p : particules_) {
        float a = borne(1.f - p.age / p.vie) * borne(p.age * 6.f + 0.2f) * f * 1.15f;
        if (s.motif == Motif::Lucioles) a *= 0.65f + 0.35f * std::sin(p.angle * 4);
        halo(fenetre_, p.pos, p.rayon * 4.5f, p.col, a * (s.motif == Motif::Tourbillon ? 0.3f : 0.55f));
        disque(fenetre_, p.pos, p.rayon * 0.6f, alpha(melange(p.col, C::White, 0.5f), a));
    }
}

void NexusElfiqueApp::dessinerIcone(Motif m, V c, C c1, C c2) {
    auto L = [&](float x, float y, float x2, float y2, float r, C col) {
        fuseau(fenetre_, c + V(x, y), c + V(x2, y2), r, r * 0.55f, col);
    };
    auto D = [&](float x, float y, float r, C col) { disque(fenetre_, c + V(x, y), r, col); };
    switch (m) {
        case Motif::Voile:
            for (int i = -1; i <= 1; ++i)
                ruban(fenetre_, c + V(-20, i * 10.f + 4), c + V(-6, i * 10.f - 12), c + V(6, i * 10.f + 12),
                      c + V(20, i * 10.f - 4), 5, c2, 1.f);
            break;
        case Motif::Lucioles:
            for (V p : {V(-11, -7), V(8, -11), V(2, 4), V(-7, 12), V(13, 9)}) {
                halo(fenetre_, c + p, 10, c1, 0.9f);
                D(p.x, p.y, 2.5f, c2);
            }
            break;
        case Motif::Cascade:
            for (int i = -1; i <= 1; ++i) L(i * 9.f, -17 + std::abs(i) * 5.f, i * 9.f, 8, 3, i ? c1 : c2);
            anneau(fenetre_, c + V(0, 14), 16, 4, 3, c2, 1.f);
            break;
        case Motif::Ramure:
            for (float s : {-1.f, 1.f}) {
                L(s * 3, 16, s * 11, -2, 3, c2);
                L(s * 11, -2, s * 12, -17, 2.4f, c2);
                L(s * 11, -2, s * 20, -10, 2, c2);
                L(s * 7, 6, s * 2, -8, 2, c2);
            }
            break;
        case Motif::Galop:
            for (int i = -1; i <= 1; ++i) L(16.f - std::abs(i) * 4, i * 10.f, -18, i * 10.f, 3.5f, i ? c1 : c2);
            break;
        case Motif::Rayons:
            D(-8, -10, 8, c2);
            for (int i = 0; i < 3; ++i) L(-4 + i * 4.f, -6 + i * 1.f, 2 + i * 9.f, 18 - i * 6.f, 2, c1);
            break;
        case Motif::Gouttes:
            for (V p : {V(-9, 4), V(9, -2), V(0, 13)}) {
                D(p.x, p.y, 4.5f, c1);
                fuseau(fenetre_, c + p, c + p + V(0, -13), 3.5f, 0.3f, c2);
            }
            break;
        case Motif::Onde:
            for (float r : {6.f, 12.f, 18.f}) anneau(fenetre_, c, r, r, 3, r == 12 ? c2 : c1, 1.f);
            D(0, 0, 3, c2);
            break;
        case Motif::Tourbillon:
            for (int i = 0; i < 34; ++i) {
                V p = polaire(i * 0.42f, 2 + i * 0.5f);
                D(p.x, p.y, 1.2f + i * 0.04f, i % 3 ? c1 : c2);
            }
            break;
        case Motif::Foudre:
            L(5, -18, -8, 2, 3.5f, c2);
            L(-8, 2, 5, -1, 3, c1);
            L(5, -1, -5, 19, 3.5f, c2);
            break;
        case Motif::Eveil:
            L(0, 18, 0, -2, 3.5f, C(150, 112, 80));
            for (int i = 0; i < 7; ++i) {
                V p = polaire(PI_VAL + i * PI_VAL / 6, 13);
                D(p.x, p.y - 1, 5.5f, i % 2 ? c1 : C(60, 180, 120));
            }
            D(0, -5, 6, c2);
            break;
        default:
            break;
    }
}

void NexusElfiqueApp::dessinerInterface(V souris) {
    if (!uiVisible_) return;
    const C or_(226, 196, 122);
    int survol = boutonSous(souris);
    sf::View ancienne = fenetre_.getView(), vue = ancienne;
    vue.move(0.f, -std::pow(1.f - glisseUi_, 3.f) * 180.f);
    fenetre_.setView(vue);

    rectArrondi(fenetre_, {34, 556, 1132, 156}, 18, C(8, 20, 30, 230), or_, 1.5f);
    rectArrondi(fenetre_, {40, 562, 1120, 144}, 14, C::Transparent, C(226, 196, 122, 70), 1.f);
    int montre = survol >= 0 ? survol : selectionSort_;
    ecrire(montre >= 0 ? SORTS[montre].nom : "Grimoire de la Sorcière Sylvaine", {600, 586}, 22,
           montre >= 0 ? melange(SORTS[montre].c1, C::White, 0.55f) : C(245, 226, 170));
    for (float s : {-1.f, 1.f}) {
        ruban(fenetre_, {600 + s * 200, 586}, {600 + s * 270, 586}, {600 + s * 360, 586}, {600 + s * 500, 586}, 2.5f, or_, 1.f);
        disque(fenetre_, {600 + s * 200, 586}, 3, or_);
    }

    for (int i = 0; i < NB_SORTS; ++i) {
        const Sort& s = SORTS[i];
        sf::FloatRect r = zoneBouton(i);
        bool actif = i == selectionSort_, sur = i == survol;
        if (sur) r.top -= 4.f;
        V c(r.left + r.width / 2, r.top + 40);
        rectArrondi(fenetre_, r, 12, melange(C(14, 32, 44), s.c1, actif ? 0.28f : sur ? 0.17f : 0.04f),
                    actif ? C(255, 230, 150) : alpha(s.c1, sur ? 1.f : 0.45f), actif ? 2.5f : 1.3f);
        halo(fenetre_, c, 42, s.c1, actif ? 0.6f + 0.2f * std::sin(tempsGlobal_ * 5) : sur ? 0.5f : 0.22f);
        dessinerIcone(s.motif, c, s.c1, s.c2);
        const char* touche = i < 9 ? nullptr : (i == 9 ? "0" : "Entrée");
        ecrire(touche ? touche : std::to_string(i + 1), {c.x, r.top + 76}, 12, C(196, 212, 224));
    }
    fenetre_.setView(ancienne);
}

NexusElfiqueApp::NexusElfiqueApp() {
    sf::ContextSettings reglages;
    reglages.antialiasingLevel = 8;
    fenetre_.create(sf::VideoMode(1200, 720), L"Nexus Elfique", sf::Style::Titlebar | sf::Style::Close, reglages);
    fenetre_.setFramerateLimit(60);

    initialiserPolice();
    initialiserAudio();
    initialiserDecor();
}

void NexusElfiqueApp::pasDeFrame() {
    float dt = std::min(0.05f, horloge_.restart().asSeconds());
    V souris = fenetre_.mapPixelToCoords(sf::Mouse::getPosition(fenetre_));

    traiterEvenements();
    mettreAJourEtat(dt);

    fenetre_.clear();
    sf::View vueBase = fenetre_.getDefaultView();
    sf::View vueScene = vueBase;
    if (secousse_ > 0.f) {
        vueScene.move({std::sin(phaseSecousse_ * 1.13f) * secousse_,
                       std::cos(phaseSecousse_ * 1.47f) * secousse_ * 0.75f});
    }
    fenetre_.setView(vueScene);

    dessinerDecorAnime();
    dessinerNexus();
    dessinerMonture();
    dessinerMagie();

    if (flash_ > 0.005f) {
        sf::RectangleShape voile({1200.f, 720.f});
        voile.setFillColor(alpha(couleurFlash_, flash_ * flash_));
        fenetre_.draw(voile, sf::BlendAdd);
    }

    fenetre_.setView(vueBase);
    if (!nexusConstruit_) {
        bool sur = boutonEveil_.contains(souris);
        V c(600.f, 639.f);
        halo(fenetre_, c, 260, 80, C(255, 205, 110), sur ? 0.4f : 0.18f + 0.08f * std::sin(tempsGlobal_ * 3));
        rectArrondi(fenetre_, boutonEveil_, 29, sur ? C(40, 82, 90, 245) : C(12, 36, 48, 235), C(236, 204, 122), 2.f);
        ecrire("Éveiller le Nexus  (N)", c, 21, C(255, 238, 190));
        ecrire("NEXUS ELFIQUE", {600, 150}, 52, C(236, 244, 255));
        ecrire("La forêt attend son appel", {600, 200}, 19, C(180, 215, 225));
    }
    if (sorcierApparu_ && !uiVisible_ && zoneSorcier().contains(souris)) {
        halo(fenetre_, {635.f, 340.f}, 120.f, 130.f, C(255, 235, 160), 0.28f);
        ecrire("Cliquer sur la sorcière pour ouvrir les sorts", {635.f, 215.f}, 16, C(255, 242, 195));
    }
    dessinerInterface(souris);
    fenetre_.display();
}

bool NexusElfiqueApp::estOuverte() const {
    return fenetre_.isOpen();
}

void NexusElfiqueApp::executer() {
    while (estOuverte()) {
        pasDeFrame();
    }
}