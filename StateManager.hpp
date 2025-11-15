#pragma once
#include "State.hpp"
#include <memory>
class StateManager {
private:
    std::unique_ptr<State> currentState;
    sf::RenderWindow& window;
public:
    StateManager(sf::RenderWindow& contextWindow) :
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