#include <iostream>
#include <string>
#include <vector>

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

#include "pongball.h"
#include "pongplayer.h"

#ifndef PONGGAME_H
#define PONGGAME_H

enum pongGameState {
    MENU,
    PLAY,
    GAMEEND,
};

class PongGame {
    private:
        PongPlayer *playerOne;
        PongPlayer *playerTwo;
        PongBall gameBall;
        std::vector<sf::Vertex> centerLineVertices;

        sf::SoundBuffer scorePointBuf;    
        sf::Sound scorePointSound;

        sf::Font gameFont;
        sf::Text plrOnePointText;
        sf::Text plrTwoPointText;

        sf::Text titleText;
        sf::Text pressAnyText;

        sf::Text winText;
        
        sf::Text menuWinCondText;
        sf::Text menuPlrOneControlsText;
        sf::Text menuPlrTwoControlsText;
        
        int timer = 0;
        int delayTimer = 0;

        int WIN_POINTS = 5;

        pongGameState state;

        void changeState(pongGameState);
        sf::Text createText(sf::Font&, int, sf::Color, std::string);
        
        void updatePlay();
        void renderPlay(sf::RenderWindow&);

        void updateMenu();
        void renderMenu(sf::RenderWindow&);

        void updateEnd();
        void renderEnd(sf::RenderWindow&);
    public:
        PongGame();
        ~PongGame();
        void update(sf::RenderWindow&);
        
        void render(sf::RenderWindow&);
        void handleInput(sf::Event&);
};

#endif
