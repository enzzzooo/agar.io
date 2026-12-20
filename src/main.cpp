#include <cmath>
#include <random>
#include <SFML/Graphics.hpp>
int main()
{
    // SETUP

    // game window
    sf::RenderWindow window(
        sf::VideoMode::getDesktopMode(), "Agar.io - first cell", sf::Style::Default);

    window.setFramerateLimit(60);
    sf::Clock clock;

    // player's cell
    sf::CircleShape playerCell(24.f);
    playerCell.setOrigin(24.f, 24.f);
    playerCell.setPosition(window.getSize().x / 2.f, window.getSize().y / 2.f);
    playerCell.setFillColor(sf::Color(75, 190, 90));

    // camera
    sf::View camera(sf::FloatRect(
        0.f,
        0.f,
        static_cast<float>(window.getSize().x),
        static_cast<float>(window.getSize().y)));
    camera.setCenter(playerCell.getPosition());
    window.setView(camera);

    // food
    sf::CircleShape food(8.f);
    food.setOrigin(8.f, 8.f);
    food.setPosition(200.f, 150.f);
    food.setFillColor(sf::Color::Yellow);

    // random positions
    std::random_device seed;
    std::mt19937 randomEngine(seed());

    // foodX(min,max)
    std::uniform_real_distribution<float> foodX(food.getRadius(), static_cast<float>(window.getSize().x - food.getRadius()));
    std::uniform_real_distribution<float> foodY(food.getRadius(), static_cast<float>(window.getSize().y - food.getRadius()));

    food.setPosition(foodX(randomEngine), foodY(randomEngine));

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

    const float gridSpacing = 50.f;
    const sf::Color gridColor(220, 220, 220);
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

                camera.setSize(width, height);
                camera.setCenter(playerCell.getPosition());
                window.setView(camera);
                xButton = width - 60.f;
                closeButton.setPosition(xButton, 16.f);
                xLine1.setPosition(xButton + 22.f, 38.f);
                xLine2.setPosition(xButton + 22.f, 38.f);

                foodX = std::uniform_real_distribution<float>(food.getRadius(), width - food.getRadius());
                foodY = std::uniform_real_distribution<float>(food.getRadius(), height - food.getRadius());
            }
            else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left && closeButton.getGlobalBounds().contains(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y)))
            {
                window.close();
            }
        }
        // 60 fps, each frame is 1/60 second, cell moves 3.7 pixels
        const float deltaTime = clock.restart().asSeconds();
        // speed of players cell
        const float cellSpeed = 400.f;

        // move player toward mouse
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

        // player eating food
        const sf::Vector2f foodPosition = food.getPosition();
        const sf::Vector2f cellPosition = playerCell.getPosition();

        const float dxToFood = foodPosition.x - cellPosition.x;
        const float dyToFood = foodPosition.y - cellPosition.y;

        const float distanceToFood = std::sqrt(dxToFood * dxToFood + dyToFood * dyToFood);

        if (distanceToFood <= playerCell.getRadius() + food.getRadius())
        {
            // add food's area to cell's area
            const float oldRadius = playerCell.getRadius();
            const float foodRadius = food.getRadius();
            const float newRadius = std::sqrt(oldRadius * oldRadius + foodRadius * foodRadius);

            playerCell.setRadius(newRadius);
            playerCell.setOrigin(newRadius, newRadius);

            // move food offscreen (fix later w list)
            food.setPosition(foodX(randomEngine), foodY(randomEngine));
        }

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
}