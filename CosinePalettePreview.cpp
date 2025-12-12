//
// Created by Jack Collins on 12/7/25.
//
#include "CosinePalettePreview.h"
sf::Vector3f evalPalette(float t, const sf::Vector3f& a, const sf::Vector3f& b, const sf::Vector3f& c, const sf::Vector3f& d)
{
    const float PI2 = 6.283185307179586f;
    sf::Vector3f v;
    v.x = a.x + b.x * std::cos(PI2 * (c.x * t + d.x));
    v.y = a.y + b.y * std::cos(PI2 * (c.y * t + d.y));
    v.z = a.z + b.z * std::cos(PI2 * (c.z * t + d.z));
    auto clamp01 = [](float x)
    {
        return std::max(0.f,std::min(1.f,x));
    };
    v.x = clamp01(v.x);
    v.y = clamp01(v.y);
    v.z = clamp01(v.z);
    return v;
}
CosinePalettePreview::CosinePalettePreview(const sf::Vector2f& position, const sf::Vector2f& size, waveParameters* params) : m_position(position), m_size(size), m_params(params), m_gradient(sf::PrimitiveType::TriangleStrip), m_r(sf::PrimitiveType::LineStrip), m_g(sf::PrimitiveType::LineStrip), m_b(sf::PrimitiveType::LineStrip)
{
    rebuildGeometry();
}

void CosinePalettePreview::update()
{
    rebuildGeometry();
}

void CosinePalettePreview::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    states.transform.translate(m_position);
    target.draw(m_gradient, states);
    target.draw(m_r, states);
    target.draw(m_g,states);
    target.draw(m_b, states);
}
void CosinePalettePreview::rebuildGeometry()
{
    const int NUMBER = 256;
    m_gradient.resize(NUMBER * 2);
    m_r.resize(NUMBER);
    m_g.resize(NUMBER);
    m_b.resize(NUMBER);

    float w = m_size.x;
    float h = m_size.y;
    for (int i = 0; i < NUMBER; ++i) {
        float t = static_cast<float>(i) / (NUMBER - 1);
        float x = t * w;
        sf::Vector3f v = evalPalette(t,m_params->Offset, m_params->Amplitude,
            m_params->frequency,
            m_params->phase);

        // Gradient bar: two vertices per x (top + bottom)
        sf::Color col(
            static_cast<uint8_t>(v.x * 255.f),
            static_cast<uint8_t>(v.y * 255.f),
            static_cast<uint8_t>(v.z * 255.f)
        );
        m_gradient[2 * i + 0].position = {x, 0.f};
        m_gradient[2 * i + 0].color    = col;
        m_gradient[2 * i + 1].position = {x, h * 0.5f};
        m_gradient[2 * i + 1].color    = col;
        // graph in the lower half of the widget:
        float graphY0 = h * 0.5f;
        float graphH  = h * 0.5f;
        auto mapY = [&](float value)
        {
            // 1 at top, 0 at bottom of graph area;
            return graphY0 + (0.f - value) * graphH;
        };
        m_r[i].position = {x, mapY(v.x)};
        m_r[i].color    = sf::Color::Red;

        m_g[i].position = {x, mapY(v.y)};
        m_g[i].color    = sf::Color::Green;

        m_b[i].position = {x, mapY(v.z)};
        m_b[i].color    = sf::Color::Blue;

    }
}
