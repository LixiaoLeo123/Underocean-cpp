#pragma once
#include <SFML/Graphics.hpp>
#include <map>
#include <vector>
#include <Windows.h>
#include <cassert>
#include "resource.h"
class ResourceManager {
public:
    static sf::Texture& getTexture(int id) {
        auto it = textures.find(id);
        if (it != textures.end()) return it->second;
        textures[id] = sf::Texture();
        sf::Image image;
        auto resourceData = getResourceData(id);
        image.loadFromMemory(resourceData.data(), resourceData.size());
        textures[id].loadFromImage(image);
        return textures[id];
    }
private:
    inline static std::map<int, sf::Texture> textures;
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