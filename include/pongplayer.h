#include <iostream>

#include <SFML/Graphics.hpp>

#ifndef PONGPLAYER_H
#define PONGPLAYER_H

class PongPlayer {
    private:
        sf::Vector2f position;
        sf::Vector2f velocity = {0, 0};
        sf::Vector2f size = {4, 30};
        bool plr1;
        int movespeed = 7;
        int points = 0;
    public:
        PongPlayer();
        PongPlayer(sf::Vector2f, bool);
        void update();
        bool checkCollision(sf::Vector2f, int);
        void handleInput(sf::Event&);
        sf::Vector2f getPosition();
        void setPosition(sf::Vector2f);
        void addPoint();
        void resetPoints();
        int getPoints();
        void render(sf::RenderWindow&);
};

#endif
