#include "render.hpp"
#include <cmath>
#include <vector>
void drawGame(
    sf::RenderWindow &window,
    const sf::RectangleShape &closeButton,
    const sf::RectangleShape &xLine1,
    const sf::RectangleShape &xLine2,
    const sf::RectangleShape &worldBorder,
    float gridSpacing,
    const sf::Color &gridColor,
    const sf::CircleShape &playerCell,
    const std::vector<Food> &foods)
{

    // clear old frame
    window.clear(sf::Color::White);
    // DRAWING SECTION
    // things in frame
    // & is pass by reference not by copy
    const sf::View worldView = window.getView();
    const sf::Vector2f center = worldView.getCenter();
    const sf::Vector2f size = worldView.getSize();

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
    window.draw(worldBorder);
    // draw can only draw one object at a time, so foods or anything has to be broken down into one object for drawing
    for (const Food &food : foods)
    {
        window.draw(food.shape);
    }
    // draw player on top (after) pellets
    window.draw(playerCell);

    const sf::View uiView(sf::FloatRect(
        0.f, 0.f,
        static_cast<float>(window.getSize().x),
        static_cast<float>(window.getSize().y)));
    window.setView(uiView);
    window.draw(closeButton);
    window.draw(xLine1);
    window.draw(xLine2);

    window.setView(worldView);
    // last line, redraws frame
    window.display();
}