#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "food.hpp"
void drawGame(
    sf::RenderWindow &window,
    const sf::RectangleShape &closeButton,
    const sf::RectangleShape &xLine1,
    const sf::RectangleShape &xLine2,
    const sf::RectangleShape &worldBorder,
    float gridSpacing,
    const sf::Color &gridColor,
    const sf::CircleShape &playerCell,
    const std::vector<Food> &foods);