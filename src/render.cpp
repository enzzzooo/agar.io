#include "render.hpp"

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
    // Vertical Grid Lines
    for (float x = 0.f; x < window.getSize().x; x += gridSpacing)
    {
        sf::Vertex line[] = {
            sf::Vertex(sf::Vector2f(x, 0.f), gridColor),
            sf::Vertex(sf::Vector2f(x, static_cast<float>(window.getSize().y)), gridColor)};
        window.draw(line, 2, sf::Lines);
    }
    // Horizontal grid lines
    for (float y = 0.f; y < window.getSize().y; y += gridSpacing)
    {
        sf::Vertex line[] = {
            sf::Vertex(sf::Vector2f(0.f, y), gridColor),
            sf::Vertex(sf::Vector2f(static_cast<float>(window.getSize().x), y), gridColor)};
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