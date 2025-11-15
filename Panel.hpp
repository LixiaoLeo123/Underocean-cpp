#pragma once
#include "WidgetBase.hpp"
#include "ILayout.hpp"
#include <vector>
#include <memory>
class Panel : public WidgetBase{
protected:
	std::vector<std::unique_ptr<IWidget>> children_;
	std::unique_ptr<ILayout> layout_;
public:
	Panel(const sf::Vector2f pos, const sf::Vector2f size, std::unique_ptr<ILayout> layout) 
	:WidgetBase(pos, size){
		layout_ = std::move(layout);
	}
	void render(sf::RenderWindow& window) override {
		for (auto& child : children_) {
			child->render(window);
		}
	}
	void handleEvent(const sf::Event& event) override { //not window resize, see below
		for (auto& child : children_) {
			child->handleEvent(event);
		}
	}
	void setBounds(const sf::Vector2f pos, const sf::Vector2f size) override {
		pos_ = pos;
		size_ = size;
		layout_->handleLayout(children_, pos, size);
	}
	virtual ~Panel() = default;
};