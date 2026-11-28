#ifndef UI_LABEL_HPP
#define UI_LABEL_HPP

#include <string>
#include "ui/widget.hpp"
#include "ui/theme.hpp"

enum class Align { LEFT, CENTER, RIGHT };

class Label : public Widget {
private:
    sf::Text text;
    sf::Text shadow;              // drawn first, offset, when hasShadow is true
    sf::Vector2f anchor;
    sf::Vector2f shadowOffset;
    Align align;
    bool hasShadow;

    void refresh();

public:
    Label(const sf::Font& font, const std::string& str, unsigned int size,
          sf::Vector2f position, sf::Color colour = Theme::text, Align align = Align::LEFT);

    void setText(const std::string& str);
    void setColour(sf::Color colour);
    void setPosition(sf::Vector2f position);
    void setShadow(sf::Color colour = sf::Color(0, 0, 0, 170),
                   sf::Vector2f offset = sf::Vector2f(0.f, 3.f));

    void draw(sf::RenderWindow& window) const override;
};

#endif