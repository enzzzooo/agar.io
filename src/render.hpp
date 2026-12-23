#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
void drawGame(
    sf::RenderWindow &window,
    const sf::CircleShape &playerCell,
    const std::vector<sf::CircleShape> foods,
    const sf::RectangleShape &closeButton,
    const sf::RectangleShape &xLine1,
    const sf::RectangleShape &xLine2,
    float gridSpacing,
    const sf::Color &gridColor);