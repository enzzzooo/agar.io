cmake_minimum_required(VERSION 3.16)
project(agar_io LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

add_executable(agar src/main.cpp src/render.cpp
    src/player_movement.cpp
    src/food.hpp)
target_link_libraries(agar PRIVATE sfml-graphics sfml-window sfml-system)
