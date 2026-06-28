#pragma once

#include <SFML/Graphics.hpp>
#include <optional>

class Game
{
public:
    Game();
    void run();

private:
    sf::RenderWindow window;
};