#pragma once
#include <SFML/Graphics.hpp>

void movePlayerTowardMouse(sf::RenderWindow &window, const sf::Vector2f &worldSize, sf::CircleShape &playerCell, sf::View &camera, sf::Vector2f &velocity, float cellSpeed, float deltaTime);