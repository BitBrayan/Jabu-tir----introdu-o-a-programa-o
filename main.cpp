#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include "Player.h"
#include "Floor.h"

// Função para resolver o caminho do arquivo, verificando o diretório atual e o diretório pai
static std::string resolveAssetPath(const std::string& filename)
{
    std::ifstream file(filename);
    if (file.good())
        return filename;

    std::string parentPath = "../" + filename;
    std::ifstream parentFile(parentPath);
    if (parentFile.good())
        return parentPath;

    return filename;
}

int main(){

    // Criar a janela do jogo
    sf::ContextSettings settings;
    settings.antialiasingLevel = 8;
    bool isFullscreen = true;
    sf::RenderWindow window(sf::VideoMode::getDesktopMode(), "Jabu-tir", sf::Style::Fullscreen, settings);
    sf::View view(sf::FloatRect(0, 0, 1024, 768));
    window.setView(view);

    // Configurar o chão
    Floor floor(64);  // tiles de 64x64 pixels
    std::string floorPath = resolveAssetPath("floor.png");
    if (floor.loadTexture(floorPath))
    {
        std::cout << "Floor texture loaded successfully: " << floorPath << std::endl;
    }
    else
    {
        std::cout << "Failed to load floor texture: " << floorPath << std::endl;
    }
    floor.setupTiles(1024, 768);

 // Configurar o jogador

    Player player;
    std::string playerPath = resolveAssetPath("player.png");
    if (!player.loadTexture(playerPath))
    {
        std::cout << "Failed to load player texture: " << playerPath << std::endl;
    }

    // Relógio para controlar o tempo entre os movimentos do jogador

    sf::Clock clock;

    // Loop principal do jogo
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
        floor.draw(window);
        player.draw(window);
        window.display();
    }

    return 0;
}