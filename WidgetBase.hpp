#pragma once
#include "IWidget.hpp"
#include "ILayout.hpp"
class WidgetBase : public IWidget {   //abstract
public:
	WidgetBase(const sf::Vector2f pos, const sf::Vector2f size)
		: IWidget(pos, size) {
	};
	void handleEvent(const sf::Event& event) override { return; }
	void setBounds(const sf::Vector2f pos, const sf::Vector2f size) override {
		pos_ = pos;
		size_ = size;
	}  //not completed!
	virtual ~WidgetBase() = default;
};