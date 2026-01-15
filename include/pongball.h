#include <iostream>
#include <vector>
#include <cmath>
#include <ctime>
#include <cstdlib>

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

#include "pongplayer.h"

#ifndef PONGBALL_H
#define PONGBALL_H

class PongBall {
    private:
        int size = 10;
        
        //int debounce = 3;
        bool hitThisFrame = false;
        bool hitLastFrame = false;
       
        sf::Vector2f position;
        sf::Vector2f velocity;
        sf::Vector2f originalVel;
        
        sf::SoundBuffer paddleBounceBuf;
        sf::SoundBuffer wallBounceBuf;
        
        sf::Sound paddleBounceSound;
        sf::Sound wallBounceSound;

        void accelerate();
        void randomizeAngle();
        void bounceFromPaddle();
    public:
        PongBall();
        PongBall(sf::Vector2f, sf::Vector2f);
        void update(std::vector<PongPlayer*>);
        sf::Vector2f getPosition();
        void setPosition(sf::Vector2f);
        void resetVelocity();
        int getSize();
        void render(sf::RenderWindow&);
};

#endif
