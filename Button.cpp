#include "Button.hpp"
#include <SFML/Graphics.hpp>
Button::Button(const sf::Vector2f& pos, const sf::Vector2f& size,
    const std::string& text, const sf::Font& font)
    : WidgetBase(pos, size) {
    shape_.setSize(size);
    shape_.setPosition(pos);
    shape_.setFillColor(normalColor_);
    shape_.setOutlineThickness(1.f);
    shape_.setOutlineColor(sf::Color::White);
    text_.setFont(font);
    text_.setString(text);
    text_.setCharacterSize(18);
    text_.setFillColor(sf::Color::White);
    auto bounds = text_.getLocalBounds();
    text_.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
    text_.setPosition(pos.x + size.x / 2.f, pos.y + size.y / 2.f);
}

bool Button::isHovered() const {
    sf::Vector2i mousePos = sf::Mouse::getPosition(/*window*/);
    // ?? 问题：这里没有 window 引用！

    // 更好的做法：在 handleEvent 时传入 window，或存储 view
    // 临时方案：假设使用默认视图（无缩放/平移）
    sf::Vector2f worldMouse = static_cast<sf::Vector2f>(mousePos);
    return getGlobalBounds().contains(worldMouse);
}

sf::FloatRect Button::getGlobalBounds() const {
    return shape_.getGlobalBounds();
}

void Button::setOnClick(std::function<void()> callback) {
    onClick_ = std::move(callback);
}

void Button::setColor(const sf::Color& normal,
    const sf::Color& hover,
    const sf::Color& pressed) {
    normalColor_ = normal;
    hoverColor_ = (hover == sf::Color::Transparent) ? normal : hover;
    pressedColor_ = (pressed == sf::Color::Transparent) ? normal : pressed;
}