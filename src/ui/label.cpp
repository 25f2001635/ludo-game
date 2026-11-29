#include "ui/label.hpp"

Label::Label(const sf::Font& font, const std::string& str, unsigned int size,
             sf::Vector2f position, sf::Color colour, Align alignment)
    : text(font, str, size), shadow(font, str, size),
      anchor(position), shadowOffset(0.f, 3.f), align(alignment), hasShadow(false) {
    text.setFillColor(colour);
    refresh();
}

void Label::refresh() {
    sf::FloatRect b = text.getLocalBounds();
    float ox = b.position.x;
    if (align == Align::CENTER)     ox += b.size.x / 2.f;
    else if (align == Align::RIGHT) ox += b.size.x;
    text.setOrigin({ox, 0.f});
    text.setPosition(anchor);

    if (hasShadow) {
        shadow.setString(text.getString());
        shadow.setOrigin({ox, 0.f});
        shadow.setPosition({anchor.x + shadowOffset.x, anchor.y + shadowOffset.y});
    }
}

void Label::setText(const std::string& str) {
    text.setString(str);
    refresh();
}

void Label::setColour(sf::Color colour) {
    text.setFillColor(colour);
}

void Label::setPosition(sf::Vector2f position) {
    anchor = position;
    refresh();
}

void Label::setShadow(sf::Color colour, sf::Vector2f offset) {
    hasShadow = true;
    shadowOffset = offset;
    shadow.setFillColor(colour);
    refresh();
}

void Label::draw(sf::RenderWindow& window) const {
    if (hasShadow) window.draw(shadow);
    window.draw(text);
}