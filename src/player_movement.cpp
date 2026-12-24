#include "player_movement.hpp"
#include <cmath>
#include <algorithm>

void movePlayerTowardMouse(sf::RenderWindow &window, sf::CircleShape &playerCell, sf::View &camera, sf::Vector2f &velocity, float cellSpeed, float deltaTime)
{
    const sf::Vector2i mousePixel = sf::Mouse::getPosition(window);
    const sf::Vector2f screenCenter(static_cast<float>(window.getSize().x) / 2.f, static_cast<float>(window.getSize().y) / 2.f);

    // mouse position
    const float dx = static_cast<float>(mousePixel.x) - screenCenter.x;
    // mouse position
    const float dy = static_cast<float>(mousePixel.y) - screenCenter.y;
    const float distance = std::sqrt(dx * dx + dy * dy);
    const float acceleration = 10000.f;

    // 5% from center of screen
    const float slowZoneRadius = static_cast<float>(window.getSize().x) * 0.05f;
    const float slowZoneY = static_cast<float>(window.getSize().y) * 0.05f;

    // 0 at center, 1 at edge of box
    const float xFactor = std::abs(dx) / slowZoneX;
    const float yFactor = std::abs(dy) / slowZoneY;

    //
    const float speedFactor = std::min(1.f, std::max(xFactor, yFactor));
    const float targetSpeed = cellSpeed * speedFactor;

    const sf::Vector2f targetVelocity = distance > 0.f ? sf::Vector2f(dx / distance * targetSpeed, dy / distance * targetSpeed) : sf::Vector2f(0.f, 0.f);

    // moves currentVelocity toward targetVelocity gradually
    const sf::Vector2f velocityDiff = targetVelocity - velocity;
    const float differenceLength = std::sqrt(velocityDiff.x * velocityDiff.x + velocityDiff.y * velocityDiff.y);
    const float maxVelocityChange = acceleration * deltaTime;
    if (differenceLength > maxVelocityChange && differenceLength > 0.f)
    {
        velocity += velocityDiff / differenceLength * maxVelocityChange;
    }
    else
    {
        velocity = targetVelocity;
    }
    playerCell.move(velocity.x * deltaTime, velocity.y * deltaTime);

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