#pragma once
#include <SFML/Graphics.hpp>
#include "Object.h"
#include "GameData.h"
#include "StateManager.h"

class Game {
public:
    Game();
    void run();

private:
    sf::RenderWindow window;
    StateManager stateManager;
    void processEvents() {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }
    }

    void update() {

    }
    void render() {
        window.clear(sf::Color::Blue);
        window.display();
    }
};