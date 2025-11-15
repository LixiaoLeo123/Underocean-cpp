#pragma once
#include "IRenderable.hpp"
class IWidget : public IRenderable{
protected:
	sf::Vector2f pos_;
	sf::Vector2f size_;
public:
	IWidget(const sf::Vector2f pos, const sf::Vector2f size)
		:pos_(pos), size_(size) {
	};
	const sf::Vector2f getPos() const {    //all pos are world-based
		return pos_;
	};
	const sf::Vector2f getSize() const {
		return size_;
	}
	virtual void setBounds(const sf::Vector2f pos, const sf::Vector2f size) = 0;
	virtual void handleEvent(const sf::Event& event) = 0;
	virtual ~IWidget() = default;
	friend class GridLayout;
};