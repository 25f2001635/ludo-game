#include "ui/widget.hpp"

void Widget::handleEvent(const sf::Event&) {
    // most widgets (e.g. Label) do not react to events
}

void Widget::update(float) {
    // most widgets have nothing to animate
}