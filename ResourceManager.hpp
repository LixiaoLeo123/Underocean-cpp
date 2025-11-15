#pragma once
#include <SFML/Graphics.hpp>
#include <map>
#include <vector>
#include <Windows.h>
#include <cassert>
#include "resource.h"
class ResourceManager {
public:
    ResourceManager() = delete;
    ResourceManager(const ResourceManager&) = delete;
    ResourceManager(ResourceManager&&) = delete;
    ResourceManager& operator=(const ResourceManager&) = delete;
    ResourceManager& operator=(ResourceManager&&) = delete;
    static sf::Texture& getTexture(int id) {
        auto it = textures_.find(id);
        if (it != textures_.end()) return *(it->second);
        textures_[id] = std::make_unique<sf::Texture>();
        sf::Image image;
        auto resourceData = getResourceData(id);
        image.loadFromMemory(resourceData.data(), resourceData.size());
        textures_[id]->loadFromImage(image);
        return *(textures_[id]);
    }
    static sf::Font& getFont(int id) {
        auto it = fonts_.find(id);
        if (it != fonts_.end()) return it->second;
        fonts_[id] = sf::Font();
        auto resourceData = getResourceData(id);
        fonts_[id].loadFromMemory(resourceData.data(), resourceData.size());
        return fonts_[id];
    }
private:
    inline static std::unordered_map<int, std::unique_ptr<sf::Texture>> textures_;
    inline static std::map<int, sf::Font> fonts_;
    static std::vector<sf::Uint8> getResourceData(int id) {
        HRSRC hrsrc = FindResource(nullptr, MAKEINTRESOURCE(id), RT_RCDATA);
        assert(hrsrc != nullptr);
        HGLOBAL hglobal = LoadResource(nullptr, hrsrc);
        assert(hglobal != nullptr);
        void* data = LockResource(hglobal);
        DWORD size = SizeofResource(nullptr, hrsrc);
        return std::vector<sf::Uint8>(static_cast<sf::Uint8*>(data),
            static_cast<sf::Uint8*>(data) + size);
    }
};