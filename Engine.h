//
// Created by Jack Collins on 12/2/25.
//

#pragma once
#include <SFML/Graphics.hpp>

#include "CosinePalettePreview.h"
#include "Particle.h"
#include "sfml-gui/gui.hpp"


using namespace sf;
using namespace std;
class Engine
{

private:
    //vector for Particles
    vector<Particle> m_particles;
    // Private functions for internal use only
    void input();
    void update(float dtAsSeconds);
    void draw(RenderWindow &r, SFGUI::SFMLGUI& _gui, waveParameters &parms);
    void addParticle(const Particle& p);

    sf::Shader m_shader;
    sf::Clock m_shaderClock;
    waveParameters m_waveParms;
    CosinePalettePreview m_palettePreview;
public:
    // The Engine constructor
    Engine();
    bool m_renderParticles;
    RenderWindow m_Window;
    // Run will call all the private functions
    void run();
};
