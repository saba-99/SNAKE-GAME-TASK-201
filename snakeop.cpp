#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace sf;
using namespace std;

const int WIDTH = 30;
const int HEIGHT = 20;
const int CELL = 25;

class Snake
{
private:
    int x[600];
    int y[600];
    int length;
    int dx;
    int dy;

public:
    Snake()
    {
        length = 4;

        for (int i = 0; i < length; i++)
        {
            x[i] = 5 - i;
            y[i] = 5;
        }

        dx = 1;
        dy = 0;
    }

    void move()
    {
        for (int i = length; i > 0; i--)
        {
            x[i] = x[i - 1];
            y[i] = y[i - 1];
        }

        x[0] += dx;
        y[0] += dy;
    }

    void grow()
    {
        length++;
    }

    void setDirection(int ndx, int ndy)
    {
        dx = ndx;
        dy = ndy;
    }

    int getDX() { return dx; }
    int getDY() { return dy; }

    int getHeadX() { return x[0]; }
    int getHeadY() { return y[0]; }

    bool selfCollision()
    {
        for (int i = 1; i < length; i++)
        {
            if (x[0] == x[i] && y[0] == y[i])
                return true;
        }
        return false;
    }

    bool wallCollision()
    {
        return x[0] < 0 || x[0] >= WIDTH ||
            y[0] < 0 || y[0] >= HEIGHT;
    }

    void draw(RenderWindow& window)
    {
        RectangleShape block({ CELL - 1.f, CELL - 1.f });
        block.setFillColor(Color::Green);

        for (int i = 0; i < length; i++)
        {
            block.setPosition({
                static_cast<float>(x[i] * CELL),
                static_cast<float>(y[i] * CELL)
                });

            window.draw(block);
        }
    }
};

class Food
{
private:
    int x;
    int y;

public:
    Food()
    {
        generate();
    }

    void generate()
    {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
    }

    int getX() { return x; }
    int getY() { return y; }

    void draw(RenderWindow& window)
    {
        RectangleShape food({ CELL - 1.f, CELL - 1.f });
        food.setFillColor(Color::Red);

        food.setPosition({
            static_cast<float>(x * CELL),
            static_cast<float>(y * CELL)
            });

        window.draw(food);
    }
};

int main()
{
    srand(static_cast<unsigned>(time(nullptr)));

    RenderWindow window(
        VideoMode({ WIDTH * CELL, HEIGHT * CELL }),
        "Snake Game"
    );

    window.setFramerateLimit(60);

    Snake snake;
    Food food;

    int score = 0;
    bool gameOver = false;

    Font font;

    if (!font.openFromFile("arial.ttf"))
        return -1;

    Text scoreText(font);
    scoreText.setCharacterSize(24);
    scoreText.setFillColor(Color::White);
    scoreText.setPosition({ 10.f, 5.f });

    Text gameOverText(font);
    gameOverText.setCharacterSize(40);
    gameOverText.setFillColor(Color::Red);

    Clock clock;
    float timer = 0.f;
    float delay = 0.12f;

    while (window.isOpen())
    {
        float elapsed = clock.restart().asSeconds();
        timer += elapsed;

        while (auto event = window.pollEvent())
        {
            if (event->is<Event::Closed>())
            {
                window.close();
            }
        }

        if (!gameOver)
        {
            if (Keyboard::isKeyPressed(Keyboard::Key::Up) &&
                snake.getDY() != 1)
            {
                snake.setDirection(0, -1);
            }

            if (Keyboard::isKeyPressed(Keyboard::Key::Down) &&
                snake.getDY() != -1)
            {
                snake.setDirection(0, 1);
            }

            if (Keyboard::isKeyPressed(Keyboard::Key::Left) &&
                snake.getDX() != 1)
            {
                snake.setDirection(-1, 0);
            }

            if (Keyboard::isKeyPressed(Keyboard::Key::Right) &&
                snake.getDX() != -1)
            {
                snake.setDirection(1, 0);
            }

            if (timer >= delay)
            {
                timer = 0.f;

                snake.move();

                if (snake.getHeadX() == food.getX() &&
                    snake.getHeadY() == food.getY())
                {
                    snake.grow();
                    food.generate();
                    score += 10;
                }

                if (snake.selfCollision() ||
                    snake.wallCollision())
                {
                    gameOver = true;
                }
            }
        }

        scoreText.setString("Score: " + to_string(score));

        gameOverText.setString(
            "GAME OVER\nScore: " + to_string(score)
        );

        gameOverText.setPosition({
            180.f,
            200.f
            });

        window.clear(Color::Black);

        snake.draw(window);
        food.draw(window);

        window.draw(scoreText);

        if (gameOver)
            window.draw(gameOverText);

        window.display();
    }

    return 0;
}