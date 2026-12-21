#pragma once
#include <SFML/Graphics.hpp>

void drawGame(
    sf::RenderWindow &window,
    const sf::CircleShape &playerCell,
    const sf::CircleShape &food,
    const sf::RectangleShape &closeButton,
    const sf::RectangleShape &xLine1,
    const sf::RectangleShape &xLine2,
    float gridSpacing,
    const sf::Color &gridColor);