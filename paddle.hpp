#pragma once
#include "game.hpp"

class Paddle
{
    private:
    sf::RectangleShape rA;
    public:
    Paddle (sf::Vector2f size, sf::Vector2f pos);
    sf::Vector2f getSize();
    sf::Vector2f getPos();
    sf::Vector2f getOrigin();
    sf::RectangleShape& getRect();
    float getAngleD();
    float getAngleR();
    void setSize(sf::Vector2f s);
    void setPos(sf::Vector2f p);
    void setOrigin(sf::Vector2f o);
    void setAngleR(float r);
    void setAngleD(float d);
    void move(sf::Vector2f offs);
    void draw(sf::RenderWindow& w);
};

