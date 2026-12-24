#include "player_movement.hpp"
#include <cmath>
#include <algorithm>

void movePlayerTowardMouse(sf::RenderWindow &window, const sf::Vector2f &worldSize, sf::CircleShape &playerCell, sf::View &camera, sf::Vector2f &velocity, float cellSpeed, float deltaTime)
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
    const float slowZoneRadius = std::min(static_cast<float>(window.getSize().x) * 0.05f, static_cast<float>(window.getSize().y) * 0.05f);

    // 0 at center, 1 at edge of box
    const float speedFactor = std::min(1.f, distance / slowZoneRadius);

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

    // keep player inside game bounds
    sf::Vector2f position = playerCell.getPosition();
    const float radius = playerCell.getRadius();

    position.x = std::clamp(position.x, radius, worldSize.x - radius);
    position.y = std::clamp(position.y, radius, worldSize.y - radius);
    playerCell.setPosition(position);

    // Follow the cell only when it leaves the center area
    // Cell distance from center
    const sf::Vector2f playerCellOffset = playerCell.getPosition() - camera.getCenter();
    const float offsetDistance = std::sqrt(playerCellOffset.x * playerCellOffset.x + playerCellOffset.y * playerCellOffset.y);

    const float deadZoneRadius = std::min(static_cast<float>(window.getSize().x) * 0.005f, static_cast<float>(window.getSize().y) * 0.005f);
    if (offsetDistance > deadZoneRadius)
    {
        const float distanceBeyondZone = offsetDistance - deadZoneRadius;
        camera.move(playerCellOffset.x / offsetDistance * distanceBeyondZone, playerCellOffset.y / offsetDistance * distanceBeyondZone);
    }
    // keeps camera always centered on cell, even at border wall
    camera.setCenter(playerCell.getPosition());
    window.setView(camera);
}