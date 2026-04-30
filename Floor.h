#ifndef FLOOR_H
#define FLOOR_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <iostream>

class Floor
{
private:
    sf::Texture floorTexture;
    std::vector<sf::Sprite> floorTiles;
    int tileSize;

public:
    Floor(int tileSize = 64);
    bool loadTexture(const std::string& filename);
    void setupTiles(int windowWidth, int windowHeight);
    void draw(sf::RenderWindow& window);
};

#endif
