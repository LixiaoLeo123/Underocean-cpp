#pragma once
#include "WidgetBase.hpp"
#include <functional>
#include <string>

class Button : public WidgetBase {
public:
    Button(const sf::Vector2f& pos, const sf::Vector2f& size,
        const std::string& text, const sf::Font& font);
    void render(sf::RenderWindow& window) override {
        window.draw(shape_);
        window.draw(text_);
    }
    void handleEvent(const sf::Event& event) override {
		if (event.type == sf::Event::MouseMoved) {
			// 更新悬停状态（颜色在 render 中处理更高效，但这里也可更新）
		}
		else if (event.type == sf::Event::MouseButtonPressed) {
			if (event.mouseButton.button == sf::Mouse::Left && isHovered()) {
				isPressed_ = true;
			}
		}
		else if (event.type == sf::Event::MouseButtonReleased) {
			if (event.mouseButton.button == sf::Mouse::Left) {
				if (isPressed_ && isHovered() && onClick_) {
					onClick_(); // 触发回调
				}
				isPressed_ = false;
			}
		}
    }

    // 设置点击回调
    void setOnClick(std::function<void()> callback);

    // 可选：设置颜色（正常、悬停、按下）
    void setColor(const sf::Color& normal,
        const sf::Color& hover = sf::Color::Transparent,
        const sf::Color& pressed = sf::Color::Transparent);

private:
    bool isHovered() const;
    bool isPressed_ = false;
    sf::RectangleShape shape_;
    sf::Text text_;
    std::function<void()> onClick_;

    sf::Color normalColor_ = sf::Color(70, 70, 70);
    sf::Color hoverColor_ = sf::Color(90, 90, 90);
    sf::Color pressedColor_ = sf::Color(50, 50, 50);
};