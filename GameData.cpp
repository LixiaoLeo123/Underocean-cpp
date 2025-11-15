#include "GameData.hpp"
#include <fstream>
#include <iostream>
#include "Physics.hpp"

template<typename Stream, typename Op>
void GameData::processSettings(Stream& stream, Op op) {
    op(stream, COLLIDER_TYPE);
    op(stream, TPS);
    op(stream, FPS);
    op(stream, TARGET_AREA);
    op(stream, SIMULATING_DIST);
    op(stream, FREEMODE_MAX_FISH);
}
void GameData::resetSettings() {   //no file change
    COLLIDER_TYPE = OBB;
    TPS = 60;
    FPS = 60;
    TARGET_AREA = 100 * 200;
    SIMULATING_DIST = 5;
    PERCEPTION_DIST = 1;
    FREEMODE_MAX_FISH = 100;
}
void GameData::loadSettings() {    //if file not exist then create a new
    std::ifstream file("settings.cfg", std::ios::binary);
    if (!file) {
        saveSettings();
        return;
    }
    processSettings(file, [](auto& s, auto& var) {
        s.read(reinterpret_cast<char*>(&var), sizeof(var));
        });
}
void GameData::applySettings() {
    switch (COLLIDER_TYPE) {
    case OBB:
        Physics::checkCollision = Physics::checkCollisionByOBB;
        break;
    case CIRCLE:
        Physics::checkCollision = Physics::checkCollisionByCircle;
        break;
    }
}
void GameData::saveSettings() {
    std::ofstream file("settings.cfg", std::ios::binary | std::ios::trunc);
    if (!file) {
        std::cerr << "Failed to open settings.cfg for writing\n";
        return;
    }
    processSettings(file, [](auto& s, auto& var) {
        s.write(reinterpret_cast<char*>(&var), sizeof(var));
        });
}