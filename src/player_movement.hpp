#pragma once
#include <SFML/Graphics.hpp>

void movePlayerTowardMouse(sf::RenderWindow &window, sf::CircleShape &playerCell, sf::View &camera, float cellSpeed, float deltaTime);