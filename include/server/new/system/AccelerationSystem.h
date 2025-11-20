//
// Created by 15201 on 11/20/2025.
//

#ifndef UNDEROCEAN_ACCELERATIONSYSTEM_H
#define UNDEROCEAN_ACCELERATIONSYSTEM_H
#include "common/Types.h"
#include "server/new/Coordinator.h"
#include "server/new/component/Components.h"

class AccelerationSystem {
private:
    Signature signature;
public:
    AccelerationSystem() {
        auto& coord = Coordinator::getInstance();
        signature.set(Coordinator::getComponentTypeID<Velocity>(), true);
        signature.set(Coordinator::getComponentTypeID<Acceleration>(), true);
        coord.registerSystem(signature);
    }

    void update(float dt) {
        auto& coord = Coordinator::getInstance();
        const auto& entities = coord.getEntitiesWith(signature);
        for (Entity e : entities) {
            auto& vel = coord.getComponent<Velocity>(e);
            auto& acc = coord.getComponent<Acceleration>(e);
            vel.vx += acc.ax * dt;
            vel.vy += acc.ay * dt;
        }
    }
};
#endif //UNDEROCEAN_ACCELERATIONSYSTEM_H