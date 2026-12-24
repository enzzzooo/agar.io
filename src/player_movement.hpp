#pragma once
#include <SFML/Graphics.hpp>

void movePlayerTowardMouse(sf::RenderWindow &window, sf::CircleShape &playerCell, sf::View &camera, sf::Vector2f &velocity, float cellSpeed, float deltaTime);