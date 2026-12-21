cmake_minimum_required(VERSION 3.15)
project(TouhouKursach LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(raylib CONFIG REQUIRED)

add_library(game_core STATIC
    src/Game.cpp
    src/FallingObject.cpp
    src/characters/Character.cpp
    src/projectiles/projectile.cpp
    src/figures/Figure.cpp
    src/figures/Clock.cpp
)

target_include_directories(game_core PUBLIC
    src
    src/figures
)
target_link_libraries(game_core PUBLIC raylib)

add_executable(game src/main.cpp)
target_link_libraries(game PRIVATE game_core)
