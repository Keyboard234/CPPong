#include "pongball.h"

PongBall::PongBall() {
    this->position = {240, 240};
    this->velocity = {2, 3}; //1, 2
    this->originalVel = velocity;
    randomizeAngle();
    
    this->paddleBounceBuf.loadFromFile("assets/sound/paddlebounce.wav");
    this->wallBounceBuf.loadFromFile("assets/sound/wallbounce.wav");

    this->paddleBounceSound.setBuffer(paddleBounceBuf);
    this->wallBounceSound.setBuffer(wallBounceBuf);

    std::srand(std::time(0));
}

PongBall::PongBall(sf::Vector2f position, sf::Vector2f velocity) {
    this->position = position;
    this->velocity = velocity;
}

void PongBall::bounceFromPaddle() {
    paddleBounceSound.play();
    velocity.x *= -1;
    randomizeAngle();
    accelerate();
}

void PongBall::randomizeAngle() {
    float newAngle = ((std::rand() / (float)RAND_MAX) * (M_PI/2)) - (M_PI/4);

    if (velocity.x < 0) {
        newAngle += M_PI;
    }

    float oldMag = std::sqrt(std::pow(velocity.x, 2) + std::pow(velocity.y, 2));

    velocity.x = std::cos(newAngle)*oldMag;
    velocity.y = std::sin(newAngle)*oldMag;

}

void PongBall::accelerate() {
    float angle = std::atan2(velocity.y, velocity.x);
    float oldMag = std::sqrt(std::pow(velocity.x, 2) + std::pow(velocity.y, 2));

    float newMag = oldMag*1.1;

    velocity.x = std::cos(angle)*newMag;
    velocity.y = std::sin(angle)*newMag;
}

void PongBall::update(std::vector<PongPlayer*> players) {
    //collision with top, bottom
    if (position.y > 480-size/2) {
        wallBounceSound.play();
        position.y = 480-size/2;
        velocity.y *= -1;
    }
    if (position.y < 0+size/2) {
        wallBounceSound.play();
        position.y = 0+size/2;
        velocity.y *= -1;
    }

    //collision with players
    if (hitLastFrame == true) {
        hitLastFrame = false;
    }

    if (hitThisFrame == true) {
        hitThisFrame = false;
        hitLastFrame = true;
    }

    for (PongPlayer* player : players) {
        //check x
        if (player->checkCollision(position + sf::Vector2f{velocity.x, 0}, size)) {
            hitThisFrame = true;
            if (hitLastFrame) {
                continue;
            }
            bounceFromPaddle();
        }
        //check y
        if (player->checkCollision(position + sf::Vector2f{0, velocity.y}, size)) {
            if (hitThisFrame) { //did we just detect collision horizontally?
                continue;
            }

            hitThisFrame = true;
            if (hitLastFrame) {
                continue;
            }
            bounceFromPaddle();
        }
    }
    
    position += velocity;
}

sf::Vector2f PongBall::getPosition() {
    return position;
}

void PongBall::setPosition(sf::Vector2f position) {
    this->position = position;
}

void PongBall::resetVelocity() {
    this->velocity = originalVel;
    randomizeAngle();
}

int PongBall::getSize() {
    return size;
}

void PongBall::render(sf::RenderWindow& window) {
    sf::RectangleShape rectangle;
    rectangle.setSize(sf::Vector2f(size, size));
    rectangle.setFillColor(sf::Color::White);
    rectangle.setOrigin(size/2, size/2);
    rectangle.setPosition(position);
    window.draw(rectangle);
}
