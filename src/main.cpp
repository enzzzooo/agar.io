#include <cmath>
#include <random>
#include <SFML/Graphics.hpp>
#include "render.hpp"
#include "player_movement.hpp"
#include "food.hpp"
#include <vector>
#include <algorithm>
int main()
{
    // SETUP

    // app window
    sf::RenderWindow window(
        sf::VideoMode::getDesktopMode(), "Agar.io", sf::Style::Default);

    window.setFramerateLimit(60);
    sf::Clock clock;

    // zoom
    // starts zooming out at this cell radius value
    constexpr float zoomStartRadius = 35.f;
    constexpr float zoomSmoothing = 4.f;
    // make the player view the same on all screen sizes
    constexpr float refWidth = 1920.f;
    constexpr float refHeight = 1080.f;
    // unzoomed width and height for the cameras starting size
    // after zoom is applied (gaining cells), the camera gets a different size
    sf::Vector2f baseViewSize(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
    // ui
    // close button
    float xButton = static_cast<float>(window.getSize().x - 60.f);

    sf::RectangleShape closeButton(sf::Vector2f(44.f, 44.f));
    closeButton.setPosition(xButton, 16.f);
    closeButton.setFillColor(sf::Color(180, 45, 45));

    sf::RectangleShape xLine1(sf::Vector2f(3.f, 22.f));
    xLine1.setOrigin(1.5f, 11.f);
    xLine1.setPosition(xButton + 22.f, 38.f);
    xLine1.setFillColor(sf::Color::White);
    xLine1.setRotation(45.f);

    sf::RectangleShape xLine2(sf::Vector2f(3.f, 22.f));
    xLine2.setOrigin(1.5f, 11.f);
    xLine2.setPosition(xButton + 22.f, 38.f);
    xLine2.setFillColor(sf::Color::White);
    xLine2.setRotation(-45.f);

    // world setup

    const sf::Vector2f worldSize(4000.f, 3000.f);
    sf::RectangleShape worldBorder(worldSize);
    worldBorder.setPosition(0.f, 0.f);
    worldBorder.setFillColor(sf::Color::Transparent);

    // grid
    const float gridSpacing = 50.f;
    const sf::Color gridColor(220, 220, 220);

    // player's cell
    constexpr float initialPlayerRadius = 24.f;
    constexpr float playerGrowthSmoothing = 8.f;
    sf::CircleShape playerCell(initialPlayerRadius);
    playerCell.setOrigin(initialPlayerRadius, initialPlayerRadius);
    playerCell.setPosition(worldSize.x / 2.f, worldSize.y / 2.f);
    playerCell.setFillColor(sf::Color(75, 190, 90));
    // starts as same but diverges after player eats food
    // radius player should reach after eating a cell
    float targetPlayerRadius = initialPlayerRadius;
    // increase score by pellet's scale
    float score = 0.f;
    // camera
    // camera view size = app window size × cell-based zoom scale
    sf::View camera(sf::FloatRect(
        0.f,
        0.f,
        baseViewSize.x,
        baseViewSize.y));
    camera.setCenter(playerCell.getPosition());
    window.setView(camera);

    // food
    // size of each food pellet
    constexpr float foodRadius = 15.f;
    constexpr float minFoodRadius = foodRadius * 0.5f;
    constexpr float maxFoodRadius = foodRadius * 2.f;
    constexpr int foodCount = 750;
    // list to hold all pellets
    std::vector<Food> foods;
    // reserve space for 100
    foods.reserve(foodCount);

    // choose random color from the color palette
    const std::vector<sf::Color> foodColors = {
        sf::Color(240, 80, 80),
        sf::Color(80, 200, 100),
        sf::Color(80, 140, 240),
        sf::Color(240, 190, 60)};
    // uses distribution object
    std::uniform_int_distribution<int> randomColor(0, static_cast<int>(foodColors.size()) - 1);

    // random positions
    std::random_device seed;
    std::mt19937 randomEngine(seed());

    // object which returns a pellet radius between 0.5 and 2
    std::uniform_real_distribution<float> foodRadiusScale(0.5, 2);

    // Create and position each pellet
    for (int i = 0; i < foodCount; i++)
    {
        // uses that random 0.5 and 2 function
        const float score = foodRadiusScale(randomEngine);
        // radius is grown or sharnk based on the score of this pellet
        const float radius = foodRadius * score;
        // choose random x and y positions inside the window
        // closest the pellet can be is touching the border: worldSize.x - radius, the center can be at closest, border - radius
        std::uniform_real_distribution<float> foodX(radius, worldSize.x - radius);
        std::uniform_real_distribution<float> foodY(radius, worldSize.y - radius);
        // allows for the construction of a new sf::CircleShape object in place at the end of the vector,
        // using a constant reference to a float as an argument. This method enhances performance by avoiding unnecessary copies when adding new elements to the vector.
        foods.push_back({sf::CircleShape(radius), score});
        // foods.back() is the last food in the Foods array
        foods.back().shape.setOrigin(radius, radius);
        foods.back().shape.setFillColor(foodColors[randomColor(randomEngine)]);
        // pick random spot for this pellet
        foods.back().shape.setPosition(foodX(randomEngine), foodY(randomEngine));
    }

    sf::Vector2f velocity(0.f, 0.f);

    float currentViewScale = 1.f;

    // GAME LOOP
    // keep game running until the user closes the window
    while (window.isOpen())
    {
        sf::Event event;
        // checks for clicking close button
        while (window.pollEvent(event))
        {

            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
            else if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
            {
                window.close();
            }
            else if (event.type == sf::Event::Resized)
            {
                const float width = static_cast<float>(event.size.width);
                const float height = static_cast<float>(event.size.height);

                baseViewSize = sf::Vector2f(width, height);
                camera.setCenter(playerCell.getPosition());
                window.setView(camera);
                xButton = width - 60.f;
                closeButton.setPosition(xButton, 16.f);
                xLine1.setPosition(xButton + 22.f, 38.f);
                xLine2.setPosition(xButton + 22.f, 38.f);
            }
            else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left && closeButton.getGlobalBounds().contains(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y)))
            {
                window.close();
            }
        }
        // 60 fps, each frame is 1/60 second, cell moves 3.7 pixels
        const float deltaTime = clock.restart().asSeconds();

        const float growthBlend = 1.f - std::exp(-playerGrowthSmoothing * deltaTime);
        const float displayedRadius = playerCell.getRadius() + (targetPlayerRadius - playerCell.getRadius()) * growthBlend;
        playerCell.setRadius(displayedRadius);
        playerCell.setOrigin(displayedRadius, displayedRadius);

        // speed of players cell
        const float playerSpeed = 400.f;

        const float resScale = std::max(baseViewSize.x / refWidth, baseViewSize.y / refHeight);

        // how much the cell has grown past zoomStartRadius
        const float cellGrowth = std::max(1.f, targetPlayerRadius / zoomStartRadius);
        const float viewScale = std::pow(cellGrowth, 0.4f);

        // * deltaTime, speed to zoom every second, not per frame, so same speed at diff frame rates;
        // faster frame rates would make the zoom faster without this
        const float blend = 1.f - std::exp(-zoomSmoothing * deltaTime);
        currentViewScale += (viewScale - currentViewScale) * blend;
        camera.setSize(baseViewSize.x * currentViewScale / resScale, baseViewSize.y * currentViewScale / resScale);

        movePlayerTowardMouse(window, worldSize, playerCell, camera, velocity, playerSpeed, deltaTime);

        // player eating food
        // foodIterator: vecotr<Food> which is a std::vector<sf::CircleShape>::iterator
        for (auto foodIt = foods.begin(); foodIt != foods.end();)
        {

            const sf::Vector2f foodPosition = foodIt->shape.getPosition();
            const sf::Vector2f cellPosition = playerCell.getPosition();

            const float dxToFood = foodPosition.x - cellPosition.x;
            const float dyToFood = foodPosition.y - cellPosition.y;

            const float distanceToFood = std::sqrt(dxToFood * dxToFood + dyToFood * dyToFood);

            if (distanceToFood <= playerCell.getRadius())
            {
                score += foodIt->score;
                // add food's area to cell's area
                const float oldRadius = targetPlayerRadius;
                const float foodRadius = foodIt->shape.getRadius();

                // updates the radius the player now has, currently the player smoothly increasess so this frame it might not be at the actual radius yet but it will be soon
                targetPlayerRadius = std::sqrt(oldRadius * oldRadius + foodRadius * foodRadius);
                // changes the pellet to another place on the map (keeps 100 pellets)
                const float radius = foodRadius * foodRadiusScale(randomEngine);
                std::uniform_real_distribution<float> foodX(radius, worldSize.x - radius);
                std::uniform_real_distribution<float> foodY(radius, worldSize.y - radius);
                foodIt->shape.setPosition(foodX(randomEngine), foodY(randomEngine));
                foodIt->shape.setFillColor(foodColors[randomColor(randomEngine)]);
                ++foodIt;
            }
            else
            {
                ++foodIt;
            }
        }
        drawGame(window, closeButton, xLine1, xLine2, worldBorder, gridSpacing, gridColor, playerCell, foods);
    }
    // Game Loop End
}