cmake_minimum_required(VERSION 4.0)
project(particles)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include(FetchContent)
FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.2
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
        SYSTEM)
FetchContent_MakeAvailable(SFML)

add_executable(particles main.cpp
        Engine.h
        particle.h
        Matrices.h
        particle.cpp
        Engine.cpp
        Matrices.cpp
        sfml-gui/sf_widget.cpp
        sfml-gui/gui.cpp
        CosinePalettePreview.cpp
        CosinePalettePreview.h)



target_link_libraries(particles PRIVATE SFML::Graphics)