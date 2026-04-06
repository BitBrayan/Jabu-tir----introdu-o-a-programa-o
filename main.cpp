#include <SFML/Graphics.hpp>
#include "Player.h"

int main(){

    sf::RenderWindow window(sf::VideoMode::getDesktopMode(), "Jabut-ir");

    Player player;

    sf::Clock clock;

    while (window.isOpen())
    {
        float deltaTime = clock.restart().asSeconds();

        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        player.handleInput(deltaTime, window);

        window.clear(sf::Color::Black);
        player.draw(window);
        window.display();
    }

    return 0;
}