#include "Particle.h"
#include <cmath>
#include <print>
#include <random>
#include "Matrices.h"
std::random_device rd;
std::mt19937 gen(rd());
std::uniform_int_distribution<int> dist(20, 80);
std::uniform_real_distribution<float> real_radian_distribution(0,M_PI);
std::uniform_real_distribution<float> real_velocity_distribution(0, 250);
std::uniform_real_distribution<float> real_angle_distribution(0,M_PI / 2);

const float PI = 3.14159265358979323846f;

sf::Color generateColor(float t,const sf::Vector3f &a, const sf::Vector3f &b, const sf::Vector3f &c, const sf::Vector3f &d)
{
    sf::Vector3f v = a + sf::Vector3f(b.x * std::cos(PI * 2 * (c.x * t + d.x)),
                                      b.y * std::cos(PI * 2 * (c.y * t + d.y)),
                                      b.z * std::cos(PI * 2 * (c.z * t + d.z)));
    // keeps the output range between 0-1
    auto clamp01 = [](float x) { return std::max(0.f, std::min(1.f, x)); };
    return {
        static_cast<uint8_t>(255.f * clamp01(v.x)),
        static_cast<uint8_t>(255.f * clamp01(v.y)),
        static_cast<uint8_t>(255.f * clamp01(v.z)),
        255
    };
}

Particle::Particle(RenderTarget &target, int numPoints, Vector2i mouseClickPosition, waveParameters _waveParms, float _bias, float scaleFactor) : m_A(2, numPoints), m_waveParams(_waveParms),bias(_bias),
    m_numPoints(numPoints), changeSliceIndicator(false), currentSlice(5), m_ttl(5), m_scaleFactor(scaleFactor)
{

    Color centerColor = sf::Color::White;
    m_lines.setPrimitiveType(PrimitiveType::TriangleFan);
    m_lines.resize(m_numPoints + 1);
    m_lines[0].color = centerColor;

    m_lines[0].texCoords = sf::Vector2f(0.5f,0.5f);

    m_radiansPerSec = real_radian_distribution(gen);
    //set the center point
    m_cartesianPlane.setCenter({0, 0});

    m_cartesianPlane.setSize({static_cast<float>(target.getSize().x), static_cast<float>(-1.0 * target.getSize().y)});
    //map the mouses click position to the cartesian plane
    m_centerCoordinate = target.mapPixelToCoords(mouseClickPosition, m_cartesianPlane);
    // generate random x and y velocity's
    m_vx = real_velocity_distribution(gen);
    //occasionally invert the x velocity
    static_cast<int>(m_vx) % 2 == 0 ? m_vx : m_vx *= -1;
    m_vy = real_velocity_distribution(gen);
    //static_cast<int>(m_vy) % 2 == 0 ? m_vy: m_vy *= -1;
    //float t = (float)rand() / (RAND_MAX) * 255;

    m_color1 = Color(0, 255, 0);
    //m_color1 = palette(t,offset,amp,freq,phase);
    //float t = (float)rand() / (RAND_MAX) * 125;
    m_color2 = Color(0, 255, 0);


    float theta = real_angle_distribution(gen);
    float dTheta = 2 * M_PI / (numPoints - 1); // TODO try with -1 later
    for (int j = 0; j < numPoints; ++j) {
        int r = dist(gen);
        const float dx = static_cast<float>(r) * cos(theta);
        const float dy = static_cast<float>(r) * sin(theta);
        // Assign the Cartesian coordinates of the newly generated vertex
        m_A(0, j) = m_centerCoordinate.x + dx;
        m_A(1, j) = m_centerCoordinate.y + dy;

        //Calculates texture Coords based on angle to map the texture onto the tryangle fans shape
        float u = 0.5f + 0.5f * cos(theta);
        float v = 0.5f + 0.5f * sin(theta);
        m_lines[j + 1].texCoords = sf::Vector2f(u,v); //j_1 because index 0 is center

        // Moves to the next location for the next loop iteration
        theta += dTheta;
    }


    for (int j = 1; j <= m_numPoints; ++j) {
        //const Vector2f = m_A(j -1);
        m_lines[j].color = sf::Color::White;
    }
}


void Particle::draw(RenderTarget &target, RenderStates states) const
{
    // THIS IS THE WRONG MAPPING
    // REMEMBER THIS
    // STUPID
    // FOR LEARNING PURPOSES
    // DO NOT USE mapPixelToCoords for corrdinate that is already a Coord.
    //Vector2f center = target.mapPixelToCoords(Vector2i(m_centerCoordinate), m_cartesianPlane);

    Vector2f center = static_cast<Vector2f>(target.mapCoordsToPixel(m_centerCoordinate,m_cartesianPlane));

    m_lines[0].position = center;

   // m_lines[0].color = generateColor(m_waveParams.Offset, m_waveParams.Amplitude, m_waveParams.frequency, m_waveParams.phase);
    //float combinedColor = center.x * center.y * 20;

    for (int j = 1; j <= m_numPoints; ++j) {
        //const Vector2f = m_A(j -1);
        m_lines[j].position = sf::Vector2f(
            target.mapCoordsToPixel({static_cast<float>(m_A(0, j - 1)), static_cast<float>(m_A(1, j - 1))},
                                    m_cartesianPlane));
    }
    // if (changeSliceIndicator) {
    //     for (int j = 0; j < m_numPoints; ++j) {
    //         if (j % 2 == 1) { m_lines[j].color = Color::Magenta; } else { m_lines[j].color = rColors2.at(7); }
    //
    //     }
    // }
    target.draw(m_lines, states);
}


void Particle::update(float dt)
{
    m_ttl -= dt;
    if (abs(currentSlice - m_ttl) > 8.0) { changeSliceIndicator = true; }

    rotate(dt * m_radiansPerSec);
    scale(m_scaleFactor);


    float dx = m_vx * dt;
    //m_vy -= (G * dt) / 2;
    float dy = m_vy * dt;
    translate(dx, dy);
}

///rotate Particle by theta radians counter-clockwise
///construct a RotationMatrix R, left multiply it to m_A
void Particle::rotate(double theta)
{
    Vector2f temp = m_centerCoordinate;

    translate(-m_centerCoordinate.x, -m_centerCoordinate.y);
    RotationMatrix R(theta);
    m_A = R * m_A;
    //TODO try reversing these Not commutative? " due to the fact that it multiplies the lvalue's rows into the rvalue's columns."
    translate(temp.x, temp.y);
}

///Scale the size of the Particle by factor c
///construct a ScalingMatrix S, left multiply it to m_A
void Particle::scale(double c)
{
    Vector2f temp = m_centerCoordinate;
    translate(-m_centerCoordinate.x, -m_centerCoordinate.y);
    Matrices::ScalingMatrix S(c);
    m_A = S * m_A;
    translate(temp.x, temp.y);
}

///shift the Particle by (xShift, yShift) coordinates
///construct a TranslationMatrix T, add it to m_A
void Particle::translate(double xShift, double yShift)
{
    const int COLS = m_A.getCols();
    TranslationMatrix T(xShift, yShift, COLS);
    m_A = m_A + T; //TODO try reversing these
    m_centerCoordinate.x += (float) xShift;
    m_centerCoordinate.y += (float) yShift;
}


bool Particle::almostEqual(double a, double b, double eps) { return fabs(a - b) < eps; }


void Particle::unitTests()
{
    int score = 0;

    cout << "Testing RotationMatrix constructor...";
    double theta = M_PI / 4.0;
    try {
        RotationMatrix r(M_PI / 4);

        std::print("r[Rows]: {}\nr[Cols]: {}\n", r.getRows(), r.getCols());

        std::print("r(0,0): {}\nr(0,1): {}\nr(1,0): {}\nr(1,1): {}\n", r(0, 0), r(0, 1), r(1, 0), r(1, 1));

        if (r.getRows() == 2 && r.getCols() == 2 && almostEqual(r(0, 0), cos(theta))
            && almostEqual(r(0, 1), -sin(theta))
            && almostEqual(r(1, 0), sin(theta))
            && almostEqual(r(1, 1), cos(theta))) {
            cout << "Passed.  +1" << endl;
            score++;
        } else { cout << "Failed." << endl; }
    } catch (std::out_of_range &e) {
        cout << "Caught out of range from RotationMatrix Constructor" << e.what() << "\n";
    }

    cout << "Testing ScalingMatrix constructor...";
    ScalingMatrix s(1.5);
    if (s.getRows() == 2 && s.getCols() == 2
        && almostEqual(s(0, 0), 1.5)
        && almostEqual(s(0, 1), 0)
        && almostEqual(s(1, 0), 0)
        && almostEqual(s(1, 1), 1.5)) {
        cout << "Passed.  +1" << endl;
        score++;
    } else { cout << "Failed." << endl; }

    cout << "Testing TranslationMatrix constructor...";
    TranslationMatrix t(5, -5, 3);
    if (t.getRows() == 2 && t.getCols() == 3
        && almostEqual(t(0, 0), 5)
        && almostEqual(t(1, 0), -5)
        && almostEqual(t(0, 1), 5)
        && almostEqual(t(1, 1), -5)
        && almostEqual(t(0, 2), 5)
        && almostEqual(t(1, 2), -5)) {
        cout << "Passed.  +1" << endl;
        score++;
    } else { cout << "Failed." << endl; }


    cout << "Testing Particles..." << endl;
    cout << "Testing Particle mapping to Cartesian origin..." << endl;
    if (m_centerCoordinate.x != 0 || m_centerCoordinate.y != 0) {
        cout << "Failed.  Expected (0,0).  Received: (" << m_centerCoordinate.x << "," << m_centerCoordinate.y << ")" <<
                endl;
    } else {
        cout << "Passed.  +1" << endl;
        score++;
    }

    cout << "Applying one rotation of 90 degrees about the origin..." << endl;

    Matrix initialCoords(m_A);
    rotate(M_PI / 2.0);
    bool rotationPassed = true;
    for (int j = 0; j < initialCoords.getCols(); j++) {
        if (!almostEqual(m_A(0, j), -initialCoords(1, j)) || !almostEqual(m_A(1, j), initialCoords(0, j))) {
            cout << "Failed mapping: ";
            cout << "(" << initialCoords(0, j) << ", " << initialCoords(1, j) << ") ==> (" << m_A(0, j) << ", " <<
                    m_A(1, j) << ")" << endl;
            rotationPassed = false;
        }
    }
    if (rotationPassed) {
        cout << "Passed.  +1" << endl;
        score++;
    } else { cout << "Failed." << endl; }

    cout << "Applying a scale of 0.5..." << endl;
    initialCoords = m_A;
    scale(0.5);
    bool scalePassed = true;
    for (int j = 0; j < initialCoords.getCols(); j++) {
        if (!almostEqual(m_A(0, j), 0.5 * initialCoords(0, j)) || !almostEqual(m_A(1, j), 0.5 * initialCoords(1, j))) {
            cout << "Failed mapping: ";
            cout << "(" << initialCoords(0, j) << ", " << initialCoords(1, j) << ") ==> (" << m_A(0, j) << ", " <<
                    m_A(1, j) << ")" << endl;
            scalePassed = false;
        }
    }
    if (scalePassed) {
        cout << "Passed.  +1" << endl;
        score++;
    } else { cout << "Failed." << endl; }

    cout << "Applying a translation of (10, 5)..." << endl;
    initialCoords = m_A;
    translate(10, 5);
    bool translatePassed = true;
    for (int j = 0; j < initialCoords.getCols(); j++) {
        if (!almostEqual(m_A(0, j), 10 + initialCoords(0, j)) || !almostEqual(m_A(1, j), 5 + initialCoords(1, j))) {
            cout << "Failed mapping: ";
            cout << "(" << initialCoords(0, j) << ", " << initialCoords(1, j) << ") ==> (" << m_A(0, j) << ", " <<
                    m_A(1, j) << ")" << endl;
            translatePassed = false;
        }
    }
    if (translatePassed) {
        cout << "Passed.  +1" << endl;
        score++;
    } else { cout << "Failed." << endl; }

    cout << "Score: " << score << " / 7" << endl;
}
