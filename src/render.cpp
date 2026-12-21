#include "render.hpp"
#include <cmath>

void drawGame(
    sf::RenderWindow &window,
    const sf::CircleShape &playerCell,
    const sf::CircleShape &food,
    const sf::RectangleShape &closeButton,
    const sf::RectangleShape &xLine1,
    const sf::RectangleShape &xLine2,
    float gridSpacing,
    const sf::Color &gridColor)
{

    // clear old frame
    window.clear(sf::Color::White);
    // DRAWING SECTION
    // things in frame
    // & is pass by reference not by copy
    const sf::View &view = window.getView();
    const sf::Vector2f center = view.getCenter();
    const sf::Vector2f size = view.getSize();

    const float left = center.x - size.x / 2.f;
    const float right = center.x + size.x / 2.f;
    const float top = center.y - size.y / 2.f;
    const float bottom = center.y + size.y / 2.f;

    const float firstX = std::floor(left / gridSpacing) * gridSpacing;
    const float firstY = std::floor(top / gridSpacing) * gridSpacing;

    for (float x = firstX; x <= right; x += gridSpacing)
    {
        sf::Vertex line[] = {sf::Vertex(sf::Vector2f(x, top), gridColor),
                             sf::Vertex(sf::Vector2f(x, bottom), gridColor)};
        window.draw(line, 2, sf::Lines);
    }

    for (float y = firstY; y <= bottom; y += gridSpacing)
    {
        sf::Vertex line[] = {sf::Vertex(sf::Vector2f(left, y), gridColor),
                             sf::Vertex(sf::Vector2f(right, y), gridColor)};
        window.draw(line, 2, sf::Lines);
    }

    window.draw(playerCell);
    window.draw(food);
    window.draw(closeButton);
    window.draw(xLine1);
    window.draw(xLine2);

    // last line, redraws frame
    window.display();
}