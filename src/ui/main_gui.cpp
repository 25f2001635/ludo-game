#include <SFML/Graphics.hpp>
#include <iostream>
#include <memory>
#include <optional>
#include <vector>

#include "ui/widget.hpp"
#include "ui/label.hpp"
#include "ui/button.hpp"
#include "ui/panel.hpp"
#include "ui/droplets.hpp"
#include "ui/theme.hpp"

// Callbacks are plain functions; the void* carries whatever the button needs.
static void onPlay2(void* data)  { static_cast<Label*>(data)->setText("2-player game selected"); }
static void onPlay4(void* data)  { static_cast<Label*>(data)->setText("4-player game selected"); }
static void onScores(void* data) { static_cast<Label*>(data)->setText("High scores selected"); }
static void onQuit(void* data)   { *static_cast<bool*>(data) = true; }

int main() {
    sf::ContextSettings settings;
    settings.antiAliasingLevel = 8;                      // smooth edges
    sf::RenderWindow window(sf::VideoMode({900, 700}), "Ludo Arena",
                            sf::Style::Default, sf::State::Windowed, settings);
    window.setFramerateLimit(60);

    sf::Font regular, bold;
    if (!Theme::loadFonts(regular, bold)) {
        std::cerr << "Could not load a font (run from the repo root, assets/arial.ttf needed)\n";
        return 1;
    }

    bool wantQuit = false;

    // polymorphic container: every widget is used through a Widget pointer.
    // Drawing order = order in this list (first = furthest back).
    std::vector<std::unique_ptr<Widget>> widgets;

    // condensation over the whole window
    widgets.push_back(std::make_unique<Droplets>(sf::FloatRect({0.f, 0.f}, {900.f, 700.f}), 80, 7, 3));

    auto title = std::make_unique<Label>(bold, "LUDO ARENA", Theme::titleSize,
                      sf::Vector2f(450.f, 52.f), Theme::goldLight, Align::CENTER);
    title->setShadow();
    widgets.push_back(std::move(title));
    widgets.push_back(std::make_unique<Label>(regular, "Roll the dice. Race your tokens home.",
                      Theme::bodySize, sf::Vector2f(450.f, 132.f), Theme::textDim, Align::CENTER));

    // glass card, with its own droplets on top of it, then the buttons
    widgets.push_back(std::make_unique<Panel>(sf::FloatRect({240.f, 215.f}, {420.f, 370.f})));
    widgets.push_back(std::make_unique<Droplets>(sf::FloatRect({240.f, 215.f}, {420.f, 370.f}), 26, 3, 9));

    auto status = std::make_unique<Label>(regular, "Choose an option", Theme::smallSize,
                      sf::Vector2f(450.f, 545.f), Theme::textDim, Align::CENTER);
    Label* statusPtr = status.get();

    widgets.push_back(std::make_unique<Button>(bold, "2 Players", sf::FloatRect({280.f, 245.f}, {340.f, 56.f}), onPlay2, statusPtr));
    widgets.push_back(std::make_unique<Button>(bold, "4 Players", sf::FloatRect({280.f, 317.f}, {340.f, 56.f}), onPlay4, statusPtr));
    widgets.push_back(std::make_unique<Button>(bold, "High Scores", sf::FloatRect({280.f, 389.f}, {340.f, 56.f}), onScores, statusPtr, ButtonStyle::SECONDARY));
    widgets.push_back(std::make_unique<Button>(bold, "Quit", sf::FloatRect({280.f, 461.f}, {340.f, 56.f}), onQuit, &wantQuit, ButtonStyle::DANGER));
    widgets.push_back(std::move(status));

    widgets.push_back(std::make_unique<Label>(regular, "OOP End-Sem Project  |  Team 10",
                      Theme::smallSize, sf::Vector2f(450.f, 655.f), Theme::textDim, Align::CENTER));

    sf::Clock clock;
    while (window.isOpen()) {
        while (const std::optional<sf::Event> event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            for (auto& w : widgets) {
                w->handleEvent(*event);                  // virtual call
            }
        }
        if (wantQuit) window.close();

        float dt = clock.restart().asSeconds();
        for (auto& w : widgets) {
            w->update(dt);                               // virtual call (animations)
        }

        Theme::drawBackground(window);
        // warm gold spotlight behind the card
        Theme::drawGlow(window, {450.f, 400.f}, 380.f, sf::Color(230, 176, 52, 3));

        for (const auto& w : widgets) {
            w->draw(window);                             // virtual call
        }

        // four player-colour dots and a fading gold divider under the title
        for (int i = 0; i < 4; i++) {
            sf::CircleShape dot(8.f);
            dot.setFillColor(Theme::playerColour(i));
            dot.setOrigin({8.f, 8.f});
            dot.setPosition({450.f + (i - 1.5f) * 30.f, 182.f});
            window.draw(dot);
        }
        Theme::drawDivider(window, 450.f, 166.f, 360.f, Theme::gold);

        window.display();
    }
    return 0;
}