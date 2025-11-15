#include "Game.hpp"
#include "FreeMode.hpp"
#include <iostream>
Game::Game()
    : window(sf::VideoMode(1920, 1080), "Underocean", sf::Style::Default), stateManager(window){
    //GameData::loadSettings();
    //GameData::applySettings();
    stateManager.setState<FreeMode>(window);
    window.setFramerateLimit(GameData::FPS);
}
void Game::run() {
    sf::Clock clock;
    float MAX_FRAME_TIME = 4.0f / GameData::TPS;
    float TIME_STEP = 1.0f / GameData::TPS;
    while (window.isOpen()){
        float currentTime = clock.getElapsedTime().asSeconds();
        static float accumulator = 0.0f;
        static float lastTime = currentTime;
        sf::Event event;
        while (window.pollEvent(event)){
            if (event.type == sf::Event::Closed)
                window.close();
            else
                stateManager.handleInput(event);
        }
        float frameTime = currentTime - lastTime;
        lastTime = currentTime;
        if (frameTime > MAX_FRAME_TIME)
            frameTime = MAX_FRAME_TIME;
        accumulator += frameTime;
        while (accumulator >= TIME_STEP){
            stateManager.update(TIME_STEP);
            accumulator -= TIME_STEP;
        }
        window.clear();
        stateManager.draw();
        window.display();
    }
}