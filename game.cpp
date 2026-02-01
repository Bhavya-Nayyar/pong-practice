#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <stdlib.h>
#include <time.h>
#include <string>

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 800}), "Pong");
    window.setFramerateLimit(60);

    bool isGameStarted = false;
    bool isGameOver = false;
    int winningScore = 5;
    int player1 = 0;
    int player2 = 0;

    sf::CircleShape shape(35.f);
    shape.setFillColor(sf::Color(250, 250, 250));
    shape.setPosition({370.f, 350.f});

    sf::RectangleShape leftLine({150.f, 10.f});
    leftLine.rotate(sf::degrees(90));
    leftLine.setFillColor(sf::Color(250, 250, 250));
    leftLine.setPosition({780.f, 300.f});

    sf::RectangleShape rightLine({150.f, 10.f});
    rightLine.rotate(sf::degrees(90));
    rightLine.setFillColor(sf::Color(250, 250, 250));
    rightLine.setPosition({20.f, 300.f});

    std::srand(std::time(nullptr));
    sf::Vector2f ballVelocity{(float)(rand() % 6 + 3), (float)(rand() % 6 + 3)};

    sf::Font font("Arial.ttf");
    sf::Text textMain(font, "PONG", 50);
    textMain.setFillColor(sf::Color::White);
    textMain.setPosition({330.f, 330.f});

    sf::Text textStart(font, "Press Enter to start", 25);
    textStart.setFillColor(sf::Color::White);
    textStart.setPosition({300.f, 440.f});

    sf::Text score1(font, "Player 1 Score: ", 25);
    score1.setFillColor(sf::Color::White);
    score1.setPosition({20.f, 15.f});

    sf::Text score1Blank(font, "0", 25);
    score1Blank.setFillColor(sf::Color::White);
    score1Blank.setPosition({200.f, 15.f});

    sf::Text score2(font, "Player 2 Score: ", 25);
    score2.setFillColor(sf::Color::White);
    score2.setPosition({570.f, 15.f});

    sf::Text score2Blank(font, "0", 25);
    score2Blank.setFillColor(sf::Color::White);
    score2Blank.setPosition({750.f, 15.f});

    sf::Text winText(font, "", 50);
    winText.setFillColor(sf::Color::White);
    winText.setPosition({250.f, 300.f});

    sf::Text restartText(font, "Press R to restart", 25);
    restartText.setFillColor(sf::Color::White);
    restartText.setPosition({300.f, 400.f});

    sf::SoundBuffer buffer1, buffer2, buffer3;

    if (!buffer1.loadFromFile("sound.wav") ||
        !buffer2.loadFromFile("game-start.wav") ||
        !buffer3.loadFromFile("game-finish.wav"))
    {
        return -1;
    }

    sf::Sound hitSound(buffer1);
    sf::Sound startSound(buffer2);
    sf::Sound finishSound(buffer3);
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        if (!isGameStarted)
        {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter))
            {
                isGameStarted = true;

                startSound.play();
            }
        }
        else if (!isGameOver)
        {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) && leftLine.getPosition().y > 0)
                leftLine.move({0.f, -7.f});

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down) && leftLine.getPosition().y < 800 - 150)
                leftLine.move({0.f, 7.f});

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) && rightLine.getPosition().y > 0)
                rightLine.move({0.f, -7.f});

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) && rightLine.getPosition().y < 800 - 150)
                rightLine.move({0.f, 7.f});

            shape.move(ballVelocity);
            sf::FloatRect ballBox = shape.getGlobalBounds();

            if (ballBox.position.y <= 0 || ballBox.position.y >= 730)
                ballVelocity.y = -ballVelocity.y;

            if (ballBox.findIntersection(leftLine.getGlobalBounds()) || ballBox.findIntersection(rightLine.getGlobalBounds()))
            {
                ballVelocity.x = -ballVelocity.x;
                hitSound.play();
            }

            if (ballBox.position.x <= 0)
            {
                player2 += 1;
                score2Blank.setString(std::to_string(player2));
                if (player2 >= winningScore)
                {
                    isGameOver = true;
                    finishSound.play();
                    winText.setString("Player 2 Wins!");
                }
                else
                {
                    shape.setPosition({370.f, 350.f});
                    ballVelocity = {(float)(rand() % 6 + 3), (float)(rand() % 6 + 3)};
                }
            }
            else if (ballBox.position.x >= 800 - ballBox.size.x)
            {
                player1 += 1;
                score1Blank.setString(std::to_string(player1));
                if (player1 >= winningScore)
                {
                    isGameOver = true;
                    finishSound.play();
                    winText.setString("Player 1 Wins!");
                }
                else
                {
                    shape.setPosition({370.f, 350.f});
                    ballVelocity = {(float)-(rand() % 6 + 3), (float)(rand() % 6 + 3)};
                }
            }
        }
        else
        {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R))
            {
                player1 = 0;
                player2 = 0;
                score1Blank.setString("0");
                score2Blank.setString("0");
                isGameOver = false;
                isGameStarted = false;
                shape.setPosition({370.f, 350.f});
                ballVelocity = {(float)(rand() % 6 + 3), (float)(rand() % 6 + 3)};
            }
        }

        window.clear(sf::Color::Black);

        if (!isGameStarted)
        {
            window.draw(textMain);
            window.draw(textStart);
        }
        else if (isGameOver)
        {
            window.draw(winText);
            window.draw(restartText);
        }
        else
        {
            window.draw(score1);
            window.draw(score2);
            window.draw(score1Blank);
            window.draw(score2Blank);
            window.draw(shape);
            window.draw(leftLine);
            window.draw(rightLine);
        }

        window.display();
    }

    return 0;
}