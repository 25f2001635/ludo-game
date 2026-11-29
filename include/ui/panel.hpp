#ifndef UI_PANEL_HPP
#define UI_PANEL_HPP

#include "ui/widget.hpp"
#include "ui/rounded_rect.hpp"
#include "ui/theme.hpp"

class Panel : public Widget {
private:
    RoundedRect shadow;
    RoundedRect card;

public:
    Panel(sf::FloatRect area, float radius = Theme::panelRadius,
          sf::Color fill = Theme::surface);

    void draw(sf::RenderWindow& window) const override;
};

#endif