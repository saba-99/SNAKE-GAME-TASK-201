#pragma once

#include <SFML/Graphics.hpp>

class Snake
{
public:
    Snake();

    void move();
    void draw(sf::RenderWindow& window);

    void moveUp();
    void moveDown();
    void moveLeft();
    void moveRight();

private:
    sf::RectangleShape body;

    int x;
    int y;

    int speed;

    char direction;
};