#pragma once
#include "Fish.h"

class Shark : public Fish {
public:
    Shark(sf::Vector2f pos)
        : Fish(pos, 1.5f, "fish_sheets/shark_sheet.png") {
        frameCount = 4;
        velocity = sf::Vector2f(0.5f, 0.5f);
    }

    void updateSchoolBehavior(sf::Vector2f center, const std::vector<Fish*>& school) override {
        // 优先追逐小鱼
        Fish* target = findTarget(school);
        if (target) {
            sf::Vector2f toTarget = target->position - position;
            velocity += toTarget * 0.05f;
        }

        // 基础聚群行为
        Fish::updateSchoolBehavior(center, school);
    }

private:
    Fish* findTarget(const std::vector<Fish*>& school) {
        Fish* closest = nullptr;
        float minDist = 1000.0f;

        for (auto& fish : school) {
            if (fish->size < 1.0f && fish->size > 0.5f) {
                float dist = (fish->position - position).length();
                if (dist < minDist) {
                    minDist = dist;
                    closest = fish;
                }
            }
        }
        return closest;
    }
};