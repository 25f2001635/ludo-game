#include "ui/panel.hpp"

Panel::Panel(sf::FloatRect area, float radius, sf::Color fill)
    : shadow(area.size, radius), card(area.size, radius) {
    shadow.setPosition({area.position.x, area.position.y + 8.f});
    shadow.setFillColor(sf::Color(0, 0, 0, 90));

    card.setPosition(area.position);
    card.setFillColor(fill);
    card.setOutlineThickness(1.f);
    card.setOutlineColor(Theme::border);
}

void Panel::draw(sf::RenderWindow& window) const {
    window.draw(shadow);
    window.draw(card);
}