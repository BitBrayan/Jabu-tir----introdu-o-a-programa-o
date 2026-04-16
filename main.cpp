#include <SFML/Graphics.hpp>
#include "Player.h"

int main(){

    // Criar a janela do jogo
    sf::ContextSettings settings;
    settings.antialiasingLevel = 8;
    bool isFullscreen = true;
    sf::RenderWindow window(sf::VideoMode::getDesktopMode(), "Jabu-tir", sf::Style::Fullscreen, settings);
    sf::View view(sf::FloatRect(0, 0, 1024, 768));
    window.setView(view);

    Player player;
    player.loadTexture("player.png");

    sf::Clock clock;

    while (window.isOpen())
    {
        float deltaTime = clock.restart().asSeconds();

        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::F && event.key.control)
            {
                isFullscreen = !isFullscreen;
                if (isFullscreen)
                {
                    window.create(sf::VideoMode::getDesktopMode(), "Jabut-ir", sf::Style::Fullscreen, settings);
                    window.setView(view);
                }
                else
                {
                    window.create(sf::VideoMode(1024, 768), "Jabut-ir", sf::Style::Close, settings);
                    window.setView(view);
                    window.setPosition(sf::Vector2i((sf::VideoMode::getDesktopMode().width - 1024) / 2, (sf::VideoMode::getDesktopMode().height - 768) / 2));
                }
            }
        }

        player.handleInput(deltaTime, window);

        window.clear(sf::Color::Black);
        player.draw(window);
        window.display();
    }

    return 0;
}