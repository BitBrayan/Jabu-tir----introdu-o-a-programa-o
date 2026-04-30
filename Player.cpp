#include <iostream>
#include "Player.h"

// Construtor do jogador
Player::Player(){
    shape.setSize(sf::Vector2f(40, 40));
    shape.setFillColor(sf::Color::Red);
    shape.setPosition(492, 364);

    sprite.setOrigin(0.f, 0.f);
    sprite.setPosition(492, 364);
    useSprite = false;

    speed = 200.0f;
    gridSize = 40;
    moveTimer = 0.0f;
    moveInterval = 0.20f; // 
}

bool Player::loadTexture(const std::string& filename)
{
    if (!texture.loadFromFile(filename))
    {
        std::cerr << "Falha ao carregar textura: " << filename << std::endl;
        useSprite = false;
        return false;
    }

    sprite.setTexture(texture);
    sprite.setOrigin(0.f, 0.f);
    sprite.setPosition(shape.getPosition());

    sf::Vector2u textureSize = texture.getSize();
    if (textureSize.x > 0 && textureSize.y > 0)
    {
        float scaleX = static_cast<float>(gridSize) / textureSize.x;
        float scaleY = static_cast<float>(gridSize) / textureSize.y;
        sprite.setScale(scaleX, scaleY);
    }

    useSprite = true;
    return true;
}

// Lógica de movimento do jogador
void Player::handleInput(float deltaTime, const sf::RenderWindow& window)
{
    moveTimer += deltaTime;

    if (moveTimer >= moveInterval)
    {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
        {
            if (useSprite)
                sprite.move(-gridSize, 0);
            else
                shape.move(-gridSize, 0);
            moveTimer = 0.0f;
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
        {
            if (useSprite)
                sprite.move(gridSize, 0);
            else
                shape.move(gridSize, 0);
            moveTimer = 0.0f;
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
        {
            if (useSprite)
                sprite.move(0, -gridSize);
            else
                shape.move(0, -gridSize);
            moveTimer = 0.0f;
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
        {
            if (useSprite)
                sprite.move(0, gridSize);
            else
                shape.move(0, gridSize);
            moveTimer = 0.0f;
        }
    }

    keepInsideWindow(window);
}

// Desenhar o jogador na janela
void Player::draw(sf::RenderWindow& window)
{
    if (useSprite)
        window.draw(sprite);
    else
        window.draw(shape);
}

// Manter o jogador dentro dos limites da janela
void Player::keepInsideWindow(const sf::RenderWindow& window)
{
    sf::Vector2u winSize = window.getSize();

    sf::FloatRect bounds = useSprite ? sprite.getGlobalBounds() : shape.getGlobalBounds();
    sf::Vector2f position = useSprite ? sprite.getPosition() : shape.getPosition();

    if (position.x < 0)
        position.x = 0;

    if (position.x + bounds.width > winSize.x)
        position.x = winSize.x - bounds.width;

    if (position.y < 0)
        position.y = 0;

    if (position.y + bounds.height > winSize.y)
        position.y = winSize.y - bounds.height;

    if (useSprite)
        sprite.setPosition(position);
    else
        shape.setPosition(position);
}

