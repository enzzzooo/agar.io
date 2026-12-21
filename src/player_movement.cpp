#include "player_movement.hpp"
#include <cmath>

void movePlayerTowardMouse(sf::RenderWindow &window, sf::CircleShape &playerCell, sf::View &camera, float cellSpeed, float deltaTime)
{
    const sf::Vector2i mousePixel = sf::Mouse::getPosition(window);
    const sf::Vector2f mousePosition = window.mapPixelToCoords(mousePixel);
    const sf::Vector2f playerPosition = playerCell.getPosition();

    const float dx = mousePosition.x - playerPosition.x;
    const float dy = mousePosition.y - playerPosition.y;
    const float distance = std::sqrt(dx * dx + dy * dy);
    const float step = cellSpeed * deltaTime;

    if (distance > step && distance > 0.f)
    {
        playerCell.move(dx / distance * step, dy / distance * step);
    }
    else
    {
        playerCell.setPosition(mousePosition);
    }

    camera.setCenter(playerCell.getPosition());
    window.setView(camera);
}