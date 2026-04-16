#ifndef PLAYER_H
#define PLAYER_H

#include <SFML/Graphics.hpp>
#include <string>

class Player
{
private:
    sf::RectangleShape shape;
    sf::Texture texture;
    sf::Sprite sprite;
    bool useSprite;
    float speed;
    int gridSize;
    float moveTimer;
    float moveInterval;

public:
    Player();
    bool loadTexture(const std::string& filename);

    void keepInsideWindow(const sf::RenderWindow& window);
    void handleInput(float deltaTime, const sf::RenderWindow& window);
    void draw(sf::RenderWindow& window);
};

#endif