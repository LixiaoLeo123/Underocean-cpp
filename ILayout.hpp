#pragma once
#include <vector>
#include <memory>
#include <SFML/Graphics.hpp>
class ILayout {
public:
	virtual void handleLayout(std::vector<std::unique_ptr<IWidget>>& widgets, 
		const sf::Vector2f parentPos, const sf::Vector2f parentSize) = 0;
	virtual ~ILayout() = default;
};