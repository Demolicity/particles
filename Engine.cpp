#include "Engine.h"
#include "Particle.h"
#include <print>
#include <random>
#include "sfml-gui/widgets/button.hpp"
#include "sfml-gui/widgets/label.hpp"
#include "sfml-gui/widgets/listbox.hpp"
#include "sfml-gui/widgets/slider.hpp"
#include "sfml-gui/widgets/slider2.hpp"
#include "sfml-gui/widgets/slider3.hpp"
#include "sfml-gui/widgets/inputbox.hpp"
//
// Created by Jack Collins on 12/2/25.
//

//controls how quickly particles shrink
float scaleFactor = 0.999;
//default time before particle dissipation
float timeToLive = 5.0;

// helper to interface between sfml window.handleEvents() and sfml-gui's  gui.pollEvents(sfml window)
struct GuiAdapter
{
    SFGUI::SFMLGUI &gui;
    // template catches all event types
    template<typename T>
    void operator()(const T &eventSubtype)
    {
        sf::Event genericEvent = eventSubtype;
        gui.pollEvents(genericEvent);
    }
};

// creates the window and sets render state to true (meaning render particles when click events occur)
Engine::Engine() : m_renderParticles(true), m_palettePreview(
        sf::Vector2f(1200.f, 400.f),        // top left corner
        sf::Vector2f(650.f, 500.f), // width, height
         &m_waveParms)      //m_waveParms is a waveParameters structure which stores the RGB waveform parameters as Vector3f's
{
    m_Window.create(VideoMode::getDesktopMode(), "Particle Window");
    auto winSize = m_Window.getSize();
    float margin = 300.f;
    float w = 400.f;
    float h = 200.f;
    m_palettePreview.setPosition({
        static_cast<float>(winSize.x) - w - margin,
        static_cast<float>(winSize.y) - h - (margin - 200)
    });
    // Load the shader
    if (!m_shader.loadFromFile("particle.frag", sf::Shader::Type::Fragment)) {
        std::cerr << "Failed to load particle shader\n";
    }
}

// renders and manages the window
void Engine::run()
{
    Clock c;
    c.start();
    //Controls the offset, Amplitude, frequency, and Phase of the color palette
    float pointNumber = 20;

    waveParameters& enginesWaveParms = m_waveParms;

    //controls the actual color chosen from within the pallet
    float bias = 0;
    auto onKeyPress = [this](const Event::KeyPressed &key_pressed)
    {
        if (key_pressed.code == Keyboard::Key::Escape) { m_Window.close(); };
    };
    //closes the window when the time comes
    auto onClose = [this](const sf::Event::Closed &) { m_Window.close(); };
    //handles mouse click events
    const auto onMousePressed = [this,&bias,&pointNumber](const sf::Event::MouseButtonPressed &mousePressed)
    {
        std::default_random_engine ps{random_device{}()};
        uniform_int_distribution dist{25, 50};
        if (mousePressed.button == sf::Mouse::Button::Left) {
            const auto mouseX = static_cast<float>(mousePressed.position.x);
            const auto mouseY = static_cast<float>(mousePressed.position.y);
            auto button = mousePressed.button;
            std::cout << "Left mouse button pressed" << std::endl;
            std::cout << "mouse x: " << mouseX << std::endl;
            std::cout << "mouse y: " << mouseY << std::endl;
            for (int i = 0; i < 5; ++i) {

                std::print("Constructing a particle: {}, x:{} y:{}\n", pointNumber, mousePressed.position.x,
                           mousePressed.position.y);
                Particle particle(m_Window, pointNumber, mousePressed.position, this->m_waveParms, bias,scaleFactor);

                addParticle(particle);
            }
        }
    };

    cout << "Starting Particle unit tests..." << endl;
    Particle p(this->m_Window, 4, {
                   static_cast<int>(m_Window.getSize().x) / 2, static_cast<int>(m_Window.getSize().y) / 2
               }, this->m_waveParms, bias,scaleFactor);

    //runs unit tests
    p.unitTests();
    cout << "Unit tests complete.  Starting engine..." << endl;

    //Configures gui
    SFGUI::SFMLGUI gui(m_Window, "SFML-GUI Example");
    SFGUI::Button button("Pause particles");
    SFGUI::Label label("Color Parms");


    float rotation = 0;

    SFGUI::Slider<float> slider(&rotation, "Rotation", 0, 360);

    SFGUI::Slider<float> timeTolive(&timeToLive, "", 0.0, 20);
    SFGUI::Label scaleLabel("Particle shrinking speed");
    SFGUI::Slider<float> scale(&scaleFactor, "", 0, 1);
    //sf::Vector3f pos = sf::Vector3f(650, 340);
    SFGUI::Label colorBiasLabel("Color Bias");
    SFGUI::Slider<float> ColorBias(&bias, "", 0.0, 1.0);
    SFGUI::Label pointNumberLabel("Number of particle verts");

    SFGUI::Slider<float> PointNumber(&pointNumber, "", 0.0, 500);

    SFGUI::Label offsetLabel("Offset");
    SFGUI::Slider3<float> offset(&enginesWaveParms.Offset, "");

    SFGUI::Label amplitudeLabel("Amplitude");
    SFGUI::Slider3<float> amplitude(&enginesWaveParms.Amplitude, "");

    SFGUI::Label frequencyLabel("Frequency");
    SFGUI::Slider3<float> frequency(&enginesWaveParms.frequency, "");

    SFGUI::Label phaseLabel("Phase");
    SFGUI::Slider3<float> phase(&enginesWaveParms.phase, "");

    int currentItem = 1;
    //std::string items[] = {"Rectangle", "Circle", "Triangle", "Hexagon", "Octogon"};
    //SFGUI::Listbox("Items List", &currentItem, items, 5);

    gui.Add(button);

    gui.Add(label);
    gui.Add(scaleLabel);
    gui.Add(scale);

    gui.Add(pointNumberLabel);
    gui.Add(PointNumber);

    gui.Add(colorBiasLabel);
    gui.Add(ColorBias);

    gui.Add(offsetLabel);
    gui.Add(offset);

    gui.Add(amplitudeLabel);
    gui.Add(amplitude);

    gui.Add(frequencyLabel);
    gui.Add(frequency);

    gui.Add(phaseLabel);
    gui.Add(phase);
   // gui.Add(listbox);
    //needed so gui doesn't steal events from MouseButtonPressed
    auto onMousePressedWrapped = [&](const sf::Event::MouseButtonPressed &e)
    {
        sf::Event generic = e;
        gui.pollEvents(generic);

        onMousePressed(e);
    };

    //window event loop
    while (m_Window.isOpen()) {
        float dt = c.restart().asSeconds();
        m_Window.handleEvents(onClose, onKeyPress, onMousePressed);

        gui.Update();
        m_palettePreview.update();
        //logic to control if particle rendering is paused
        if (button.isClicked()) {
            if (m_renderParticles) {
                cout << "Particles turned off\n";
                m_renderParticles = false;
            } else {
                cout << "Particles turned on\n";
                m_renderParticles = true;
            }
        }
        update(dt);
        draw(m_Window, gui, enginesWaveParms);
    }
}

// pushes new particles onto the particle vector
void Engine::addParticle(const Particle &p) { m_particles.push_back(p); }

//manages how long particles last after the point of creation default time to live is 5 seconds
void Engine::update(float dtAsSeconds)
{
    //iterates through all particles and updates time to live
    for (auto it = m_particles.begin(); it != m_particles.end();) {
        if (it->getTTL() > 0.0) {
            it->update(dtAsSeconds);
            ++it;
        } else { it = m_particles.erase(it); }
    }
}

//tells the sfml window to draw the gui and particles
void Engine::draw(RenderWindow &r, SFGUI::SFMLGUI &_gui, waveParameters& parms)
{

    r.clear();
    // if particle rendering is not paused
    if (m_renderParticles) {
        // Update shader Uniforms

        m_shader.setUniform("u_resolution", sf::Vector2f(r.getSize()));
        // pass the time
        m_shader.setUniform("u_time", m_shaderClock.getElapsedTime().asSeconds());
        // pass the
        m_shader.setUniform("u_offset", parms.Offset);
        m_shader.setUniform("u_amplitude", parms.Amplitude);
        m_shader.setUniform("u_frequency", parms.frequency);
        m_shader.setUniform("u_phase", parms.phase);
        // Map mouse to window coordinates
        sf::Vector2i mousePos = sf::Mouse::getPosition(r);
        m_shader.setUniform("u_mouse", sf::Vector2f(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)));
        sf::RenderStates states;
        states.shader = &m_shader;
        //states.blendMode = sf::BlendAdd;


        for (auto &particle: m_particles){
            r.draw(particle,states);
        }
    }
    r.draw(m_palettePreview);
    _gui.Draw();
    r.display();
}
