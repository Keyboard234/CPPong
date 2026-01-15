#include <iostream>

#include <SFML/Graphics.hpp>

#include "ponggame.h"

int main() {
    PongGame PGame;

    sf::RenderWindow window(sf::VideoMode({480, 480}), "CPPONG", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            PGame.handleInput(event);
            if (event.type == sf::Event::Closed) {
                window.close();
            }
        }
        
        PGame.update(window);
    }
}
