#include "ui/droplets.hpp"
#include <algorithm>
#include <cmath>

Droplets::Droplets(sf::FloatRect areaRect, int staticCount, int runnerCount, unsigned int seed)
    : area(areaRect), rngState(seed * 2654435761u + 12345u), circle(1.f, 18) {

    // many small drops, few big ones: squaring a random number favours small values
    for (int i = 0; i < staticCount; i++) {
        float u = random(0.f, 1.f);
        Drop d;
        d.r = 1.6f + u * u * 6.5f;
        d.x = random(area.position.x, area.position.x + area.size.x);
        d.y = random(area.position.y, area.position.y + area.size.y);
        d.runner = false; d.moving = false; d.timer = 0.f; d.speed = 0.f; d.trailStart = d.y;
        drops.push_back(d);
    }
    for (int i = 0; i < runnerCount; i++) {
        Drop d;
        d.r = random(6.f, 9.5f);
        d.x = random(area.position.x + 10.f, area.position.x + area.size.x - 10.f);
        d.y = random(area.position.y, area.position.y + area.size.y * 0.7f);
        d.runner = true; d.moving = false; d.timer = random(0.2f, 2.f);
        d.speed = random(40.f, 110.f); d.trailStart = d.y;
        drops.push_back(d);
    }
}

float Droplets::random(float lo, float hi) {
    // xorshift: tiny and the same on every machine
    rngState ^= rngState << 13;
    rngState ^= rngState >> 17;
    rngState ^= rngState << 5;
    float u = static_cast<float>(rngState & 0xFFFFFF) / static_cast<float>(0x1000000);
    return lo + (hi - lo) * u;
}

void Droplets::respawn(Drop& d) {
    d.x = random(area.position.x + 10.f, area.position.x + area.size.x - 10.f);
    d.y = area.position.y - d.r;
    d.trailStart = d.y;
    d.moving = false;
    d.timer = random(0.5f, 3.f);
}

void Droplets::update(float dt) {
    for (Drop& d : drops) {
        if (!d.runner) continue;

        d.timer -= dt;
        if (d.timer <= 0.f) {                      // switch between sliding and resting
            d.moving = !d.moving;
            d.timer = d.moving ? random(0.4f, 1.4f) : random(0.6f, 2.5f);
            d.speed = random(40.f, 110.f);
        }
        if (d.moving) d.y += d.speed * dt;

        if (d.y > area.position.y + area.size.y + d.r) respawn(d);
    }
}

void Droplets::drawDrop(sf::RenderWindow& window, float x, float y, float r) const {
    auto place = [&](float rad, float cx, float cy) {
        circle.setRadius(rad);
        circle.setOrigin({rad, rad});
        circle.setPosition({cx, cy});
    };

    // 1. shadow cast on the surface, down and to the right
    place(r, x + r * 0.18f, y + r * 0.34f);
    circle.setOutlineThickness(0.f);
    circle.setFillColor(sf::Color(0, 0, 0, 120));
    window.draw(circle);

    // 2. glassy body with a bright rim
    place(r, x, y);
    circle.setFillColor(sf::Color(235, 225, 205, 18));
    circle.setOutlineThickness(std::max(0.6f, r * 0.14f));
    circle.setOutlineColor(sf::Color(255, 240, 215, 75));
    window.draw(circle);

    // 3. light gathered at the bottom (a flattened lens)
    place(r, x, y + r * 0.40f);
    circle.setScale({0.78f, 0.42f});
    circle.setOutlineThickness(0.f);
    circle.setFillColor(sf::Color(255, 240, 215, 36));
    window.draw(circle);
    circle.setScale({1.f, 1.f});

    // 4. bright highlight top-left and a small glint bottom-right
    place(r * 0.26f, x - r * 0.38f, y - r * 0.42f);
    circle.setFillColor(sf::Color(255, 252, 245, 235));
    window.draw(circle);

    place(r * 0.11f, x + r * 0.42f, y + r * 0.44f);
    circle.setFillColor(sf::Color(255, 250, 240, 150));
    window.draw(circle);
}

void Droplets::draw(sf::RenderWindow& window) const {
    // trails first, so the drops sit on top of them
    for (const Drop& d : drops) {
        if (!d.runner || d.y <= d.trailStart) continue;
        float w = d.r * 0.75f;
        sf::RectangleShape trail({w, d.y - d.trailStart});
        trail.setPosition({d.x - w / 2.f, d.trailStart});
        trail.setFillColor(sf::Color(235, 228, 210, 14));
        window.draw(trail);
    }
    for (const Drop& d : drops) {
        drawDrop(window, d.x, d.y, d.r);
    }
}