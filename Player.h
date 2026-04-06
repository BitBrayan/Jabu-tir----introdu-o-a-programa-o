#ifndef PLAYER_H
#define PLAYER_H

#include <SFML/Graphics.hpp>

class Player
{
private:
    sf::RectangleShape shape;
    float speed;
    

public:
    Player();

    void keepInsideWindow(const sf::RenderWindow& window);
    void handleInput(float deltaTime, const sf::RenderWindow& window);
    void draw(sf::RenderWindow& window);
};

#endif