#pragma once
#include "WidgetBase.hpp"
class ILabel : public WidgetBase{
public:
	ILabel(const sf::Vector2f pos, const sf::Vector2f size)
		: WidgetBase(pos, size) {
	};
	virtual ~ILabel() = default;
};