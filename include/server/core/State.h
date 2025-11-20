//
// Created by 15201 on 11/18/2025.
//

#ifndef UNDEROCEAN_STATE_H
#define UNDEROCEAN_STATE_H
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>

#include "GameData.h"



//crtp no!
class State {
public:
    explicit State(sf::RenderWindow& contextWindow) :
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
#endif //UNDEROCEAN_STATE_H