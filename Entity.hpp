#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <array>
#include "CollisionBox.hpp"

enum class EntityType {
    FISH,
    PLAYER,
    OBJECT,
    ENEMY,
    NEUTRAL
};
enum class ExAggLevel {
    KIND,
    NEUTRAL,
    DANGEROUS
};
class Entity {
public:
    sf::Vector2f position;
    sf::Vector2f velocity;
    float rotation;
    float size;    //approximate radius
    sf::Sprite sprite;
    sf::Clock animationClock;
    int currentFrame = 0;
    sf::IntRect textureRect;
    std::vector<CollisionBox> boxes;
    ExAggLevel aggLevel = ExAggLevel::NEUTRAL;
    int cachedRow = -1;
    int cachedCol = -1;
    int cachedROWS = -1;
    int cachedCOLS = 1;
    bool deleted = 0;    //remove if eaten of out of border
    float maxVelocity = -1.f;
    Entity(sf::Vector2f pos, float size, sf::Vector2f velocity = {}, float rotation = 0.0f, float ROWS = -1, float COLS = -1)
        : position(pos), size(size), velocity(velocity), rotation(rotation), cachedROWS(ROWS), cachedCOLS(COLS){}
    virtual ~Entity() = default;
    virtual void update(const std::vector<std::vector<std::vector<Entity*>>>& grid, float dt) = 0;  //if true then remove
    virtual void updateAsPlayer(float dt, sf::RenderWindow& window) = 0;
    virtual void draw(sf::RenderWindow& window) = 0;
};