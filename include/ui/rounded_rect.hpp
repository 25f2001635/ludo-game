#ifndef UI_ROUNDED_RECT_HPP
#define UI_ROUNDED_RECT_HPP

#include <SFML/Graphics.hpp>

class RoundedRect : public sf::Shape {
private:
    sf::Vector2f size;
    float radius;
    unsigned cornerPoints;     // points used to draw each rounded corner

public:
    RoundedRect(sf::Vector2f size = {0.f, 0.f}, float radius = 10.f, unsigned cornerPoints = 10);

    void setSize(sf::Vector2f newSize);
    void setRadius(float newRadius);
    sf::Vector2f getSize() const;

    std::size_t getPointCount() const override;
    sf::Vector2f getPoint(std::size_t index) const override;
};

void drawGradient(sf::RenderTarget& target, const RoundedRect& shape,
                  sf::Color top, sf::Color bottom);

#endif