//
// Created by Jack Collins on 12/7/25.
//

#ifndef PARTICLES_COSINEPALETTEPREVIEW_H
#define PARTICLES_COSINEPALETTEPREVIEW_H
#include "Particle.h"
#include "SFML/Graphics.hpp"
#include "SFML/Graphics/Drawable.hpp"
#include "SFML/System/Vector2.hpp"

class CosinePalettePreview : public sf::Drawable
{
public:
    CosinePalettePreview(const sf::Vector2f& position, const sf::Vector2f& size, waveParameters* params);
    void update();
    void setPosition(const sf::Vector2f& pos) {
        m_position = pos;
    }
private:
    sf::Vector2f m_position;
    sf::Vector2f m_size;
    waveParameters* m_params;

    sf::VertexArray m_gradient;
    sf::VertexArray m_r, m_g, m_b;
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    void rebuildGeometry();

};


#endif //PARTICLES_COSINEPALETTEPREVIEW_H