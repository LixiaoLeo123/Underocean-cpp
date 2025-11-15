#pragma once
#include "State.hpp"
#include "ResourceManager.hpp"
#include "Entity.hpp"
#include "FishFactory.hpp"
#include "SmallFish.hpp"
#include "GameData.hpp"
#include <memory>
class FreeMode : public State {
public:
    FreeMode(sf::RenderWindow& contextWindow);
    virtual ~FreeMode() = default;
    void handleInput(const sf::Event& event) override {
        State::handleInput(event);  //resize view
    }
    void update(float dt) override;
    void draw() override{
        window.setView(view);
        window.draw(background);
        for (const auto& entity : pEntities)
            entity->draw(window);
    }
private:
    static constexpr int ROWS = 6;    //6, 30
    static constexpr int COLS = 30;
    static constexpr int WIDTH = 1728;
    static constexpr int HEIGHT = 324;
    sf::Sprite background;
    std::vector<std::unique_ptr<Entity>> pEntities;  //the zero one is player   the only ownership
    std::vector<std::vector<std::vector<Entity*>>> grid;
    FishFactory fishFactory;
    void generateFishFactory();
    void correctViewRange();   //in WIDTH * HEIGHT area
};
inline void FreeMode::correctViewRange() {
    if (view.getCenter().x < view.getSize().x / 2)
        view.setCenter(view.getSize().x / 2, view.getCenter().y);
    else if (view.getCenter().x > WIDTH - view.getSize().x / 2)
        view.setCenter(WIDTH - view.getSize().x / 2, view.getCenter().y);
    if (view.getCenter().y < view.getSize().y / 2)
        view.setCenter(view.getCenter().x, view.getSize().y / 2);
    else if (view.getCenter().y > HEIGHT - view.getSize().y / 2)
        view.setCenter(view.getCenter().x, HEIGHT - view.getSize().y / 2);
}