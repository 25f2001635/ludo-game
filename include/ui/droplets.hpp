#ifndef UI_DROPLETS_HPP
#define UI_DROPLETS_HPP

#include <vector>
#include "ui/widget.hpp"

class Droplets : public Widget {
private:
    struct Drop {
        float x, y, r;
        bool  runner;
        bool  moving;
        float timer;        // time left in the current moving/resting phase
        float speed;        // pixels per second while moving
        float trailStart;   // where this runner started (for its trail)
    };

    sf::FloatRect area;
    std::vector<Drop> drops;
    unsigned int rngState;
    mutable sf::CircleShape circle;      // one shape reused for every drop

    float random(float lo, float hi);    // small deterministic random generator
    void respawn(Drop& d);
    void drawDrop(sf::RenderWindow& window, float x, float y, float r) const;

public:
    Droplets(sf::FloatRect area, int staticCount, int runnerCount, unsigned int seed = 1);

    void update(float dt) override;
    void draw(sf::RenderWindow& window) const override;
};

#endif