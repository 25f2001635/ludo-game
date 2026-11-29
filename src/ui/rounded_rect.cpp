#include "ui/rounded_rect.hpp"
#include "ui/theme.hpp"
#include <algorithm>
#include <cmath>

RoundedRect::RoundedRect(sf::Vector2f size, float radius, unsigned cornerPoints)
    : size(size), radius(radius), cornerPoints(cornerPoints < 2 ? 2 : cornerPoints) {
    update();
}

void RoundedRect::setSize(sf::Vector2f newSize) {
    size = newSize;
    update();
}

void RoundedRect::setRadius(float newRadius) {
    radius = newRadius;
    update();
}

sf::Vector2f RoundedRect::getSize() const {
    return size;
}

std::size_t RoundedRect::getPointCount() const {
    return static_cast<std::size_t>(cornerPoints) * 4;
}

sf::Vector2f RoundedRect::getPoint(std::size_t index) const {
    const float r = std::min(radius, std::min(size.x, size.y) / 2.f);
    const std::size_t corner = index / cornerPoints;
    const std::size_t step   = index % cornerPoints;
    const float pi = 3.14159265f;
    const float angleStart = (static_cast<float>(corner) * 90.f - 90.f) * pi / 180.f;
    const float angle = angleStart + (static_cast<float>(step) / (cornerPoints - 1)) * (pi / 2.f);

    sf::Vector2f centre;
    switch (corner) {
        case 0:  centre = {size.x - r, r};            break;   // top-right
        case 1:  centre = {size.x - r, size.y - r};   break;   // bottom-right
        case 2:  centre = {r, size.y - r};            break;   // bottom-left
        default: centre = {r, r};                     break;   // top-left
    }
    return {centre.x + r * std::cos(angle), centre.y + r * std::sin(angle)};
}

void drawGradient(sf::RenderTarget& target, const RoundedRect& shape,
                  sf::Color top, sf::Color bottom) {
    const std::size_t n = shape.getPointCount();
    const sf::Vector2f size = shape.getSize();
    const sf::Vector2f pos  = shape.getPosition();

    // triangle fan from the centre: with the centre at the mid colour, the colour
    // across the whole shape is a straight vertical gradient
    sf::VertexArray fan(sf::PrimitiveType::TriangleFan, n + 2);
    fan[0].position = {pos.x + size.x / 2.f, pos.y + size.y / 2.f};
    fan[0].color = Theme::lerp(top, bottom, 0.5f);

    for (std::size_t i = 0; i < n; i++) {
        sf::Vector2f p = shape.getPoint(i);
        float t = size.y > 0.f ? p.y / size.y : 0.f;
        fan[i + 1].position = {pos.x + p.x, pos.y + p.y};
        fan[i + 1].color = Theme::lerp(top, bottom, t);
    }
    fan[n + 1] = fan[1];                      // close the fan
    target.draw(fan);
}