//
// Created by 15201 on 11/18/2025.
//

#ifndef UNDEROCEAN_STATEMANAGER_H
#define UNDEROCEAN_STATEMANAGER_H

#include <memory>

#include "State.h"

namespace sf {
    class Event;
    class RenderWindow;
}


class StateManager {    //one state at a time
private:
    std::unique_ptr<State> currentState;
    sf::RenderWindow& window;
public:
    explicit StateManager(sf::RenderWindow& contextWindow) :
        window(contextWindow) {}
    StateManager(const StateManager&) = delete;
    StateManager& operator=(const StateManager&) = delete;
    template<typename T, typename... Args>
    void setState(Args&&... args) {
        currentState = std::make_unique<T>(std::forward<Args>(args)...);
    }
    void handleInput(const sf::Event& event) {   //no safety check!
        currentState->handleInput(event);
    }
    void update(float dt) {
        currentState->update(dt);
    }
    void draw() {
        currentState->draw();
    }
};
#endif //UNDEROCEAN_STATEMANAGER_H