#include "Floor.h"

Floor::Floor(int tileSize) : tileSize(tileSize) {}

bool Floor::loadTexture(const std::string& filename)
{
    if (!floorTexture.loadFromFile(filename))
    {
        std::cerr << "Failed to load floor texture: " << filename << std::endl;
        return false;
    }
    return true;
}

void Floor::setupTiles(int windowWidth, int windowHeight)
{
    floorTiles.clear();
    for (int y = 0; y < windowHeight; y += tileSize)
    {
        for (int x = 0; x < windowWidth; x += tileSize)
        {
            sf::Sprite tile(floorTexture);
            tile.setPosition(x, y);
            floorTiles.push_back(tile);
        }
    }
}

void Floor::draw(sf::RenderWindow& window)
{
    for (auto& tile : floorTiles)
    {
        window.draw(tile);
    }
}
