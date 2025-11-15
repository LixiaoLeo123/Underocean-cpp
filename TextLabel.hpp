#pragma once
#include "ILabel.hpp"
#include <string>
class TextLabel : public ILabel{
protected:
	sf::Text text;
public:
	void setBounds(const sf::Vector2f pos, const sf::Vector2f size) override {
		WidgetBase::setBounds(pos, size);
		text.setPosition(pos);
	}
	void render(sf::RenderWindow& window) override {
		window.draw(text);
	}
};