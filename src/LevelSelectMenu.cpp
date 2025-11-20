#include "client/scenes/LevelSelectMenu/LevelSelectMenu.h"

#include "client/common/ResourceManager.h"
#include "server/core/GameData.h"
#define LEVEL_BUTTON_SIZE sf::Vector2f(WIDTH * 0.3f,HEIGHT * 0.35f)
LevelSelectMenu::LevelSelectMenu(const std::shared_ptr<SmoothTextLabel>& title)
    :title_(title), LazyPanelScene(WIDTH, HEIGHT),
    levelButtons_{{
        std::make_shared<ImageButton>(ResourceManager::getTexture("images/icons/glevel1.png"),ResourceManager::getTexture("images/icons/level1.png"),sf::Vector2f(WIDTH * 0.02f,HEIGHT * 0.21f), LEVEL_BUTTON_SIZE),
        std::make_shared<ImageButton>(ResourceManager::getTexture("images/icons/glevel2.png"),ResourceManager::getTexture("images/icons/level2.png"),sf::Vector2f(WIDTH * 0.35f,HEIGHT * 0.21f), LEVEL_BUTTON_SIZE),
        std::make_shared<ImageButton>(ResourceManager::getTexture("images/icons/glevel3.png"),ResourceManager::getTexture("images/icons/level3.png"),sf::Vector2f(WIDTH * 0.68f,HEIGHT * 0.21f), LEVEL_BUTTON_SIZE),
        std::make_shared<ImageButton>(ResourceManager::getTexture("images/icons/glevel4.png"),ResourceManager::getTexture("images/icons/level4.png"),sf::Vector2f(WIDTH * 0.02f,HEIGHT * 0.62f), LEVEL_BUTTON_SIZE),
        std::make_shared<ImageButton>(ResourceManager::getTexture("images/icons/glevel5.png"),ResourceManager::getTexture("images/icons/level5.png"),sf::Vector2f(WIDTH * 0.35f,HEIGHT * 0.62f), LEVEL_BUTTON_SIZE),
        std::make_shared<ImageButton>(ResourceManager::getTexture("images/icons/glevel6.png"),ResourceManager::getTexture("images/icons/level6.png"),sf::Vector2f(WIDTH * 0.68f,HEIGHT * 0.62f), LEVEL_BUTTON_SIZE)
        }},
    obj0_(ResourceManager::getTexture("images/backgrounds/bg3/stars.png"), HEIGHT, -0.2f, 0.f, 10.f, 0.06f),
    obj1_(ResourceManager::getTexture("images/backgrounds/bg3/ball.png"), HEIGHT, 0.1f, 1.f, 10.f, 0.06f){
    if (GameData::currentLevel < 4) {
        background_.setTexture(ResourceManager::getTexture("images/backgrounds/bg2/bg2.png"));
        obj0_ = FloatingObj(ResourceManager::getTexture("images/backgrounds/bg2/cloud.png"), HEIGHT, -0.06f, 0.f, 10.f, 0.02f);
        obj1_ = FloatingObj(ResourceManager::getTexture("images/backgrounds/bg2/sea.png"), HEIGHT, 0.06f, 1.f, 10.f, 0.04f);
    }else {
        background_.setTexture(ResourceManager::getTexture("images/backgrounds/bg3/bg3.png"));
        advanced = true;
    }
    for (int i = GameData::currentLevel; i < 6; ++i) {  //grey for locked
        levelButtons_[i]->setTexture(ResourceManager::getTexture("images/icons/glevel" + std::to_string(i + 1) + ".png"),ResourceManager::getTexture("images/icons/glevel" + std::to_string(i + 1) + ".png"));
    }
    for (int i = 0; i < 6; ++i) add(levelButtons_[i]);
}

void LevelSelectMenu::update(float dt) {
    obj0_.update(dt);
    obj1_.update(dt);
    title_->updateTotal(dt);
}

void LevelSelectMenu::render(sf::RenderWindow &window) {
    if (advanced) {
        window.draw(background_);
        obj0_.render(window);
        obj1_.render(window);
    }else {
        obj0_.render(window);
        window.draw(background_);
        obj1_.render(window);
    }
    LazyPanelScene::render(window);
    getPanel().render(window);
    title_->render(window);
}

void LevelSelectMenu::handleEvent(const sf::Event &event) {
    LazyPanelScene::handleEvent(event);
    getPanel().handleEvent(event);
    // if (event.type == sf::Event::Resized) {
    //     unsigned int winWidth = event.size.width;
    //     unsigned int winHeight = event.size.height;
    //     resetViewArea(winWidth, winHeight);
    //     selectPanel_.setBounds(view_.getCenter() - view_.getSize() / 2.f, view_.getSize());
    // }
    // selectPanel_.handleEvent(event);
}
