#pragma once
#include <SFML/Graphics.hpp>
#include "GameData.hpp"
//crtp no!
class State {
public:
    State(sf::RenderWindow& contextWindow) :
        window(contextWindow) {}
    virtual ~State() = default;
    virtual void handleInput(const sf::Event& event) {
        if (event.type == sf::Event::Resized) {
            float windowWidth = static_cast<float>(event.size.width);
            float windowHeight = static_cast<float>(event.size.height);
            float aspect = windowWidth / windowHeight;
            float viewWidth = std::sqrt(GameData::TARGET_AREA * aspect);
            float viewHeight = viewWidth / aspect;
            view.setSize(viewWidth, viewHeight);
        }
    }
    virtual void update(float dt) = 0;
    virtual void draw() = 0;
    void resizeView(const sf::RenderWindow& window) {
        float windowWidth = static_cast<float>(window.getSize().x);
        float windowHeight = static_cast<float>(window.getSize().y);
        float aspect = windowWidth / windowHeight;
        float viewWidth = std::sqrt(GameData::TARGET_AREA * aspect);
        float viewHeight = viewWidth / aspect;
        view.setSize(viewWidth, viewHeight);
    }
protected:
    sf::RenderWindow& window;
    sf::View view;    //center is 0,0
};