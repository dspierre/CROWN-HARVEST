// NexusElfiqueApp.hpp - SFML 2.6, C++17 (Déclaration de la classe)
#pragma once

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <array>
#include <random>
#include <string>
#include <vector>

class NexusElfiqueApp {
public:
    using V = sf::Vector2f;
    using C = sf::Color;
    static constexpr float PI_VAL = 3.14159265f;
    static constexpr int NB_SORTS = 11;

    enum class FamilleSon { Nexus, Eau, Vent, Foudre, Carillon };
    enum class Motif { Voile, Lucioles, Cascade, Ramure, Galop, Rayons, Gouttes, Onde, Tourbillon, Foudre, Eveil };

    struct Sort {
        const char* nom;
        Motif motif;
        FamilleSon familleSon;
        C c1, c2;
        float duree;
        float intensiteFlash;
        float intensiteSecousse;
    };

    struct Particule {
        V pos, vel;
        float rayon, angle, orbite, age, vie;
        C col;
    };

    NexusElfiqueApp();
    void pasDeFrame();
    bool estOuverte() const;
    void executer();

private:
    static constexpr unsigned SAMPLE_RATE = 44100;
    static const std::array<Sort, NB_SORTS> SORTS;

    mutable std::mt19937 rng_{std::random_device{}()};

    sf::RenderWindow fenetre_;
    sf::Font font_;
    bool policeOk_ = false;
    sf::RenderTexture fondDecor_;
    sf::RenderTexture calqueMonture_;
    std::vector<V> etoiles_;

    std::array<sf::SoundBuffer, 5> buffersSons_;
    std::array<sf::Sound, 5> sons_;

    bool nexusConstruit_ = false;
    bool sorcierApparu_ = false;
    float progNexus_ = 0.f;
    float apparitionMonture_ = 0.f;
    bool uiVisible_ = false;
    int selectionSort_ = -1;
    float glisseUi_ = 0.f;

    std::vector<Particule> particules_;
    std::vector<std::vector<V>> eclairs_;
    int sortActif_ = -1;
    float tempsSort_ = 0.f;
    float regenEclair_ = 0.f;
    V centreSortActif_{640.f, 350.f};

    float flash_ = 0.f;
    C couleurFlash_{220, 240, 255};
    float secousse_ = 0.f;
    float phaseSecousse_ = 0.f;

    const V posNexus_{235.f, 500.f};
    const V centreScene_{640.f, 350.f};
    const sf::FloatRect boutonEveil_{450.f, 610.f, 300.f, 58.f};
    float tempsGlobal_ = 0.f;
    sf::Clock horloge_;
    bool barreSortsOuverte_ = false;

    float alea(float a, float b) const;
    static float borne(float x);
    static C alpha(C c, float a);
    static C melange(C a, C b, float t);
    static V polaire(float angle, float r);
    static V bezier(V p0, V p1, V p2, V p3, float u);

    static void halo(sf::RenderTarget& t, V c, float rx, float ry, C col, float a);
    static void halo(sf::RenderTarget& t, V c, float r, C col, float a);
    static void disque(sf::RenderTarget& t, V c, float r, C col);
    static void poly(sf::RenderTarget& t, const std::vector<V>& pts, C haut, C bas);
    static void fuseau(sf::RenderTarget& t, V a, V b, float ra, float rb, C col);
    static void ruban(sf::RenderTarget& t, V p0, V p1, V p2, V p3, float largeur, C col, float a,
                      float debut = 0.f, float fin = 1.f);
    static void anneau(sf::RenderTarget& t, V c, float rx, float ry, float ep, C col, float a);
    static void rectArrondi(sf::RenderTarget& t, sf::FloatRect r, float ray, C fond, C bord, float ep);
    static void pin(sf::RenderTarget& t, V base, float h, C col);
    static void patte(sf::RenderTarget& t, V hanche, V genou, V sabot, C col);
    static void boisCerf(sf::RenderTarget& t, V base, float miroir);

    V pointBois() const;

    template <typename Gen>
    void remplirTampon(sf::SoundBuffer& buf, float duree, Gen&& generateur);

    void initialiserAudio();
    void initialiserPolice();
    void initialiserDecor();

    void jouerSon(FamilleSon famille, float volume = 56.f, float pitch = 1.f);
    void declencherCamera(C couleur, float intensiteFlash, float intensiteSecousse);
    void ajouterParticule(V pos, V vel, float rayon, float vie, C col, float angle = 0.f, float orbite = 0.f);
    void genererEclairs(V cible);
    void construireNexus();
    void declencherSort(int i, bool avecCamera = true);

    sf::FloatRect zoneSorcier() const;
    sf::FloatRect zoneBouton(int i) const;
    bool clicSurSorcier(V souris) const;
    int boutonSous(V souris) const;

    void traiterEvenements();
    void mettreAJourEtat(float dt);
    void ecrire(const std::string& s, V centre, unsigned taille, C col);
    void dessinerDecorAnime();
    void dessinerNexus();
    void dessinerCerfEtSorciere();
    void dessinerMonture();
    void dessinerMagie();
    void dessinerIcone(Motif m, V c, C c1, C c2);
    void dessinerInterface(V souris);
};