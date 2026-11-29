#ifndef UI_WIDGET_HPP
#define UI_WIDGET_HPP

#include <SFML/Graphics.hpp>

class Widget {
public:
    virtual ~Widget() {}
    virtual void draw(sf::RenderWindow& window) const = 0;   // pure virtual
    virtual void handleEvent(const sf::Event& event);        // default: ignore
    virtual void update(float dt);                           // default: nothing (animations)
};

#endif