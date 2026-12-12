#pragma once
#include "game.hpp"
enum class Goal { None, Right, Left };
class Ball
{
    private:
    sf::CircleShape cs;
    sf::Vector2f vel;
    public:
    Ball (float r, sf::RenderWindow& w);
    sf::CircleShape& getCircle();
    sf::Vector2f getPos();
    sf::Vector2f getOrigin();
    float getRadius();
    void setPos(sf::Vector2f pos);
    void setOrigin(sf::Vector2f origin);
    void setRadius(float r);
    void draw(sf::RenderWindow& w);
    void move(sf::Vector2f off);
    void colRockets(const sf::Shape& a, sf::Vector2f& af);
    Goal update(sf::RenderWindow& w, float& t, float& x, float& x2);
    void reset(sf::RenderWindow& w, bool isRight);
};