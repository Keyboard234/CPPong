#include "ponggame.h"

PongGame::PongGame() {
    this->playerOne = new PongPlayer({20, 240}, true);
    this->playerTwo = new PongPlayer({460, 240}, false);
    
    for (int i=0; i<480; i += 10) {
        this->centerLineVertices.push_back(sf::Vertex{sf::Vector2f{240, (float)i}, sf::Color{125, 125, 0}});
    }

    this->scorePointBuf.loadFromFile("assets/sound/scorepoint.wav");
    this->scorePointSound.setBuffer(scorePointBuf);

    this->gameFont.loadFromFile("assets/font/Silkscreen/Silkscreen-Regular.ttf");

    this->plrOnePointText = createText(gameFont, 50, sf::Color{0, 0, 125}, "0");
    this->plrOnePointText.setPosition(20, 20);
    this->plrTwoPointText = createText(gameFont, 50, sf::Color{125, 0, 0}, "0");
    this->plrTwoPointText.setPosition(460 - (plrTwoPointText.getLocalBounds().width), 20);
    
    this->titleText = createText(gameFont, 35, sf::Color{255, 255, 255}, "PONG: THE GAME");
    this->titleText.setPosition(240 - (titleText.getLocalBounds().width/2), 80);
    this->pressAnyText = createText(gameFont, 25, sf::Color{255, 255, 255}, "PRESS ANY KEY");
    this->pressAnyText.setPosition(240 - (pressAnyText.getLocalBounds().width/2), 360);

    this->winText = createText(gameFont, 25, sf::Color{255, 255, 255}, "PLAYER 0 WINS");
    this->winText.setPosition(240 - (winText.getLocalBounds().width/2), 80);

    this->menuWinCondText = createText(gameFont, 15, sf::Color{125, 125, 125}, "FIRST TO " + std::to_string(WIN_POINTS) + " WINS");
    this->menuWinCondText.setPosition(240 - (menuWinCondText.getLocalBounds().width/2), 440);
    
    this->menuPlrOneControlsText = createText(gameFont, 15, sf::Color{0, 0, 150}, "WASD");
    this->menuPlrOneControlsText.setPosition(20, 440);
    this->menuPlrTwoControlsText = createText(gameFont, 15, sf::Color{150, 0, 0}, "ARROWS");
    this->menuPlrTwoControlsText.setPosition(460 - (menuPlrTwoControlsText.getLocalBounds().width), 440);

    this->state = MENU;
}

PongGame::~PongGame() {
    delete playerOne;
    delete playerTwo;
}

sf::Text PongGame::createText(sf::Font& font, int charSize, sf::Color fillColor, std::string string) {
    sf::Text output;
    
    output.setFont(font);
    output.setCharacterSize(charSize);
    output.setFillColor(fillColor);
    output.setString(string);

    return output;
}

void PongGame::changeState(pongGameState newState) {
    switch (newState) {
        case PLAY:
            delayTimer = 120;

            playerOne->setPosition({20, 240});
            playerTwo->setPosition({460, 240});

            playerOne->resetPoints();
            playerTwo->resetPoints();
            this->plrOnePointText.setString("0");
            this->plrTwoPointText.setString("0");

            gameBall.setPosition({240, 240});
            gameBall.resetVelocity();
            
            break;
        case MENU:
            break;
        case GAMEEND:
            delayTimer = 120;

            if (playerOne->getPoints() == WIN_POINTS) {
                winText.setFillColor(sf::Color{0, 0, 255});
                winText.setString("PLAYER 1 WINS");
            } else {
                winText.setFillColor(sf::Color{255, 0, 0});
                winText.setString("PLAYER 2 WINS");
            }
            break;
    }

    state = newState;
}

void PongGame::update(sf::RenderWindow& window) {
    switch (state) {
        case PLAY:
            updatePlay();
            renderPlay(window);
            break;
        case MENU:
            updateMenu();
            renderMenu(window);
            break;
        case GAMEEND:
            updateEnd();
            renderEnd(window);
            break;
    }

    timer++;
    if (timer > 59) {
        timer = 0;
    }

    if (delayTimer > 0) {
        delayTimer--;
    }
}

void PongGame::updatePlay() {
    bool plrScoredPoint = false;

    playerOne->update();
    playerTwo->update();
    
    if (delayTimer == 0) {
        gameBall.update({playerOne, playerTwo});
    }
    
    sf::Vector2f ballPosition = gameBall.getPosition();
    int ballSize = gameBall.getSize();
    
    if (ballPosition.x > 480-ballSize/2) { //PLR1 gain point
        plrScoredPoint = true;
        playerOne->addPoint();
        plrOnePointText.setString(std::to_string(playerOne->getPoints()));
    } else if (ballPosition.x < 0+ballSize/2) { //PLR2 gain point
        plrScoredPoint = true;
        playerTwo->addPoint();
        plrTwoPointText.setString(std::to_string(playerTwo->getPoints()));
        
        //int textOffsetX = plrTwoPointText.getLocalBounds().width;
        //plrTwoPointText.setPosition(460 - textOffsetX, 20);
    }
    
    if (plrScoredPoint) {
        delayTimer = 60;
        scorePointSound.play();
        gameBall.setPosition({240, 240});
        gameBall.resetVelocity();
        if ((playerOne->getPoints() == WIN_POINTS) || (playerTwo->getPoints() == WIN_POINTS)) {
            changeState(GAMEEND);
        }
    }
}

void PongGame::renderPlay(sf::RenderWindow& window) {
    window.clear(sf::Color::Black);
    
    window.draw(plrOnePointText);
    window.draw(plrTwoPointText);

    playerOne->render(window);
    playerTwo->render(window);

    window.draw(centerLineVertices.data(), centerLineVertices.size(), sf::PrimitiveType::Lines);
    
    if (delayTimer > 0 && timer < 30) {
        gameBall.render(window);
    } else if (delayTimer == 0) {
        gameBall.render(window);
    }
    window.display();

}

void PongGame::updateMenu() {
    return;
}

void PongGame::renderMenu(sf::RenderWindow& window) {
    window.clear(sf::Color::Black);
    
    window.draw(titleText);
    if (timer < 30) {
        window.draw(pressAnyText);
    }
    
    window.draw(menuWinCondText);
    
    window.draw(menuPlrOneControlsText);
    window.draw(menuPlrTwoControlsText);

    window.display();
}

void PongGame::updateEnd() {
    return;
}

void PongGame::renderEnd(sf::RenderWindow& window) {
    window.clear(sf::Color::Black);
    
    window.draw(centerLineVertices.data(), centerLineVertices.size(), sf::PrimitiveType::Lines);
    
    window.draw(plrOnePointText);
    window.draw(plrTwoPointText);

    playerOne->render(window);
    playerTwo->render(window);

    window.draw(winText);
    if (delayTimer == 0 && timer < 30) {
        window.draw(pressAnyText);
    }

    window.display();
}

void PongGame::handleInput(sf::Event& event) {
    if (state == PLAY) {
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Escape) {
                changeState(MENU);
            }
        }
        
        playerOne->handleInput(event);
        playerTwo->handleInput(event);
    } else if (state == MENU) {
        if (delayTimer == 0 && event.type == sf::Event::KeyPressed) {
            changeState(PLAY);
        }
    } else if (state == GAMEEND) {
        if (delayTimer == 0 && event.type == sf::Event::KeyPressed) {
            changeState(MENU);
        }
    }
}
