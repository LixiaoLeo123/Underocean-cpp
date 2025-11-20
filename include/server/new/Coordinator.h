#ifndef UNDEROCEAN_COORDINATOR_H
#define UNDEROCEAN_COORDINATOR_H
#include <array>
#include <cassert>
#include <ostream>
#include <queue>
#include <stdexcept>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include "common/Types.h"
#include "component/ComponentArray.h"
#include "component/IComponentArray.h"

class Coordinator {
private:
    Coordinator();
    std::array<Signature, MAX_ENTITIES> signatures{};
    std::queue<Entity> availableIds;  //from destroyed entities
    Entity nextId = 0;  //fully new id
    std::vector<std::unique_ptr<IComponentArray>> componentArrays;
    std::unordered_map<Signature, std::vector<Entity>> entitiesBySignature;  //system
    static ComponentType getUniqueComponentTypeID() {
        static ComponentType lastID = 0;
        return lastID++;
    }
    template<typename T>
    ComponentArray<T>* getComponentArray() {
        ComponentType type = getComponentTypeID<T>();
        assert(!(type >= componentArrays.size() || !componentArrays[type]) && "Component not registered!");
        return static_cast<ComponentArray<T>*>(componentArrays[type].get());
    }
    template<typename T>
    void registerComponent() {
        ComponentType type = getComponentTypeID<T>();
        if (type >= componentArrays.size()) {
            componentArrays.resize(type + 1);
        }
        if (!componentArrays[type]) {
            componentArrays[type] = std::make_unique<ComponentArray<T>>();
        }
    }

public:
    Coordinator(const Coordinator&) = delete;
    Coordinator& operator=(const Coordinator&) = delete;
    Coordinator(const Coordinator&&) = delete;
    Coordinator& operator=(const Coordinator&&) = delete;
    static Coordinator& getInstance() {
        static Coordinator instance;
        return instance;
    }
    template<typename Component>
    static ComponentType getComponentTypeID() {
        static ComponentType typeID = getUniqueComponentTypeID();
        return typeID;
    }
    Entity createEntity() {
        Entity id;
        if (!availableIds.empty()) {
            id = availableIds.front();
            availableIds.pop();
        } else {
            if (nextId >= MAX_ENTITIES) {
                throw std::runtime_error("Too many entities!");
            }
            id = nextId++;
        }
        signatures[id].reset();
        return id;
    }
    void destroyEntity(Entity entity) {
        for (auto& array : componentArrays) {
            if (array) {
                array->EntityDestroyed(entity);
            }
        }
        signatures[entity].reset();

        // ===== 新增：通知系统移除该实体 =====
        for (auto& pair : entitiesBySignature) {
            std::vector<Entity>& list = pair.second;
            list.erase(std::remove(list.begin(), list.end(), entity), list.end());
        }

        availableIds.push(entity);
    }
    template<typename T>
    void addComponent(Entity entity, T component) {  //must call notifyEntityChanged manually!!
        getComponentArray<T>()->InsertData(entity, component);
        signatures[entity].set(getComponentTypeID<T>(), true);
    }
    template<typename T>
    void removeComponent(Entity entity) {  //must call notifyEntityChanged manually!!
        getComponentArray<T>()->RemoveData(entity);
        signatures[entity].set(getComponentTypeID<T>(), false);
    }
    template<typename T>
    T& getComponent(Entity entity) {  //unsafe
        return getComponentArray<T>()->GetData(entity);
    }
    void registerSystem(Signature signature) {
        entitiesBySignature[signature] = {};
    }
    const std::vector<Entity>& getEntitiesWith(Signature signature) {
        return entitiesBySignature[signature];
    }
    void notifyEntityChanged(Entity entity) {
        for (auto& pair : entitiesBySignature) {
            const Signature& sig = pair.first;
            std::vector<Entity>& list = pair.second;
            bool nowMatches = (signatures[entity] & sig) == sig;
            auto it = std::find(list.begin(), list.end(), entity);
            bool wasInList = (it != list.end());
            if (nowMatches && !wasInList) {
                list.push_back(entity);
            } else if (!nowMatches && wasInList) {
                *it = list.back();
                list.pop_back();
            }
        }
    }
};
#endif //UNDEROCEAN_COORDINATOR_H