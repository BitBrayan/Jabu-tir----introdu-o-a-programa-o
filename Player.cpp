#include <iostream>
#include "Player.h"

Player::Player(){
    
    shape.setSize(sf::Vector2f(40, 40));
    shape.setFillColor(sf::Color::Red);
    shape.setPosition(380, 500);

    speed = 200.0f;
}

void Player::handleInput(float deltaTime, const sf::RenderWindow& window)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
        shape.move(-speed * deltaTime, 0);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
        shape.move(speed * deltaTime, 0);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
        shape.move(0, -speed * deltaTime);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
        shape.move(0, speed * deltaTime);

    keepInsideWindow(window);
}

void Player::draw(sf::RenderWindow& window)
{
    window.draw(shape);
}

void Player::keepInsideWindow(const sf::RenderWindow& window)
{
    sf::Vector2u winSize = window.getSize();

    sf::Vector2f position = shape.getPosition();
    sf::Vector2f size = shape.getSize();

    // esquerda
    if (position.x < 0)
        position.x = 0;

    // direita
    if (position.x + size.x > winSize.x)
        position.x = winSize.x - size.x;

    // topo
    if (position.y < 0)
        position.y = 0;

    // baixo
    if (position.y + size.y > winSize.y)
        position.y = winSize.y - size.y;

    shape.setPosition(position);
}