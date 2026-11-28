
#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>

int main() {
    sf::RenderWindow window(sf::VideoMode({900, 700}), "Ludo Arena");
    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.openFromFile("assets/arial.ttf")) {
        std::cerr << "Could not load assets/arial.ttf (run from the repo root)\n";
        return 1;
    }

    sf::Text title(font, "Ludo Arena", 40);
    title.setFillColor(sf::Color::White);
    title.setPosition({40.f, 30.f});

    while (window.isOpen()) {
        while (const std::optional<sf::Event> event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        window.clear(sf::Color(30, 40, 60));
        window.draw(title);
        window.display();
    }
    return 0;
}