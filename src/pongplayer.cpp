#include "pongplayer.h"

PongPlayer::PongPlayer() {
    this->position = {240, 240};
    this->plr1 = true;
}

PongPlayer::PongPlayer(sf::Vector2f position, bool plr1) {
    this->position = position;
    this->plr1 = plr1;
}

void PongPlayer::update() {
    position += velocity;

    if (position.y < 0) {
        position.y = 0;
    } else if (position.y > 480-size.y) {
        position.y = 480-size.y;
    }
}

void PongPlayer::handleInput(sf::Event& event) {
    
    sf::Keyboard::Key UPKEY;
    sf::Keyboard::Key DOWNKEY;
    if (plr1) {
        UPKEY = sf::Keyboard::W;
        DOWNKEY = sf::Keyboard::S;
    } else {
        UPKEY = sf::Keyboard::Up;
        DOWNKEY = sf::Keyboard::Down;
    }

    if (event.type == sf::Event::KeyReleased) {
        if ((event.key.code == UPKEY && velocity.y == -movespeed) ||
            (event.key.code == DOWNKEY && velocity.y == movespeed)) {

            velocity = {0, 0};
        }
    } else if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == UPKEY) {
            velocity.y = -movespeed;
        } else if (event.key.code == DOWNKEY) {
            velocity.y = movespeed;
        }
    }

}

sf::Vector2f PongPlayer::getPosition() {
    return position;
}

void PongPlayer::setPosition(sf::Vector2f position) {
    this->position = position;
}

bool PongPlayer::checkCollision(sf::Vector2f ballPos, int ballSize) {
    sf::Vector2f paddlePos = position;
    sf::Vector2f paddleSize = size;

    if (ballPos.x-(float)ballSize/2 < paddlePos.x+paddleSize.x &&
        ballPos.x+(float)ballSize/2 > paddlePos.x &&
        ballPos.y-(float)ballSize/2 < paddlePos.y+paddleSize.y &&
        ballPos.y+(float)ballSize/2 > paddlePos.y) {
        
        //std::cout << "COLLIDE! " << position.y << ", " << paddlePos.y << std::endl;
        return true;
    }
    return false;
}

void PongPlayer::addPoint() {
    points += 1;
}

void PongPlayer::resetPoints() {
    points = 0;
}

int PongPlayer::getPoints() {
    return points;
}

void PongPlayer::render(sf::RenderWindow& window) {
    sf::RectangleShape rectangle;
    rectangle.setSize(size);
    if (plr1) {
        rectangle.setFillColor(sf::Color::Blue);
    } else {
        rectangle.setFillColor(sf::Color::Red);
    }
    rectangle.setPosition(position);
    window.draw(rectangle);
}
