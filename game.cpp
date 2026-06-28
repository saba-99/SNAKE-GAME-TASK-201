#include "Game.h"

Game::Game()
{
    // Create the game window
    window.create(sf::VideoMode({ 800, 600 }), "Snake Game");

    // Limit the game to 60 FPS
    window.setFramerateLimit(60);
}

void Game::run()
{
    while (window.isOpen())
    {
        // Check for events
        while (const std::optional event = window.pollEvent())
        {
            // Close window when X button is clicked
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }

        // Clear the window with black color
        window.clear(sf::Color::Black);

        // Display everything
        window.display();
    }
}