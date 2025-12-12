//
// Created by Jack Collins on 12/2/25.
//

#ifndef PARTICLES_PARTICLE_H
#define PARTICLES_PARTICLE_H


#pragma once
#include "Matrices.h"
#include <SFML/Graphics.hpp>
//#define M_PI 3.1415926535897932384626433
const float G = 1000; //Gravity
const float TTL = 5.0; //Time To Live

using namespace Matrices;
using namespace sf;
struct waveParameters {
    Vector3f Offset = {0.821f, 0.328f, 0.242f};
    Vector3f Amplitude = {0.659f, 0.481f, 0.896f};
    Vector3f frequency = {0.612f, 0.340f, 0.296f};
    Vector3f phase = {2.820f, 3.026f, -0.273f};};
class Particle : public Drawable
{
public:
    Particle(RenderTarget &target, int numPoints, Vector2i mouseClickPosition, waveParameters _waveParms, float _bias, float _scaleFactor);

    void draw(RenderTarget& target, RenderStates states) const override;
    void update(float dt);
    float getTTL() { return m_ttl; }
    //Functions for unit testing
    bool almostEqual(double a, double b, double eps = 0.0001);
    void unitTests();
    waveParameters m_waveParams;
    float bias;

private:
    float m_ttl;
    float m_scaleFactor = 0.999;
    int m_numPoints;
    Vector2f m_centerCoordinate;
    float m_radiansPerSec;
    float m_vx;
    float m_vy;
    View m_cartesianPlane;
    Color m_color1;
    Color m_color2;
    Matrix m_A;
    bool changeSliceIndicator;
    float currentSlice;
    mutable VertexArray m_lines;
    sf::Vector3f offset;
    sf::Vector3f amp;
    sf::Vector3f freq;
    sf::Vector3f phase;


    ///rotate Particle by theta radians counter-clockwise
    ///construct a RotationMatrix R, left mulitply it to m_A
    void rotate(double theta);
    ///Scale the size of the Particle by factor c
    ///construct a ScalingMatrix S, left multiply it to m_A
    void scale(double c);
    ///shift the Particle by (xShift, yShift) coordinates
    ///construct a TranslationMatrix T, add it to m_A
    void translate(double xShift, double yShift);
};



#endif //PARTICLES_PARTICLE_H