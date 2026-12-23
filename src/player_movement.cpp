#include "player_movement.hpp"
#include <cmath>
#include <algorithm>

void movePlayerTowardMouse(sf::RenderWindow &window, sf::CircleShape &playerCell, sf::View &camera, float &currentSpeed, float cellSpeed, float deltaTime)
{
    const sf::Vector2i mousePixel = sf::Mouse::getPosition(window);
    const sf::Vector2f screenCenter(static_cast<float>(window.getSize().x) / 2.f, static_cast<float>(window.getSize().y) / 2.f);

    const float dx = static_cast<float>(mousePixel.x) - screenCenter.x;
    const float dy = static_cast<float>(mousePixel.y) - screenCenter.y;
    const float distance = std::sqrt(dx * dx + dy * dy);
    const float acceleration = 800.f;
    const float targetSpeed = distance > 0.f ? cellSpeed : 0.f;

    // moves currentSpeed toward targetSpeed gradually
    if (currentSpeed < targetSpeed)
    {

        currentSpeed = std::min(currentSpeed + acceleration * deltaTime, targetSpeed);
    }
    else if (currentSpeed > targetSpeed)
    {
        currentSpeed = std::max(currentSpeed - acceleration * deltaTime, targetSpeed);
    }
    if (distance > 0.f)
    {
        const float step = cellSpeed * deltaTime;
        // move cell
        playerCell.move(dx / distance * step, dy / distance * step);
    }
    // Follow the cell only when it leaves the center area
    // Cell distance from center
    const sf::Vector2f playerCellOffset = playerCell.getPosition() - camera.getCenter();

    const float deadZoneX = static_cast<float>(window.getSize().x) * 0.005f;
    const float deadZoneY = static_cast<float>(window.getSize().y) * 0.005f;
    float cameraMoveX = 0.f;
    float cameraMoveY = 0.f;

    //
    if (playerCellOffset.x > deadZoneX)
    {
        cameraMoveX = playerCellOffset.x - deadZoneX;
    }
    else if (playerCellOffset.x < -deadZoneX)
    {
        cameraMoveX = playerCellOffset.x + deadZoneX;
    }
    if (playerCellOffset.y > deadZoneY)
    {
        cameraMoveY = playerCellOffset.y - deadZoneY;
    }
    else if (playerCellOffset.y < -deadZoneY)
    {
        cameraMoveY = playerCellOffset.y + deadZoneY;
    }

    camera.move(cameraMoveX, cameraMoveY);
    window.setView(camera);
}