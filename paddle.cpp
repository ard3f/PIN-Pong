#include "paddle.hpp"
Paddle::Paddle(sf::Vector2f size, sf::Vector2f pos) 
{ 
    rA.setSize(size); 
    rA.setOrigin(rA.getSize() / 2.f);
    rA.setPosition(pos);
}
sf::RectangleShape& Paddle::getRect() { return rA;}
sf::Vector2f Paddle::getPos() { return rA.getPosition();}
sf::Vector2f Paddle::getSize() { return rA.getSize();}
sf::Vector2f Paddle::getOrigin() { return rA.getOrigin();}
float Paddle::getAngleD() { return rA.getRotation().asDegrees();}
float Paddle::getAngleR() { return rA.getRotation().asRadians();}
void Paddle::setPos(sf::Vector2f p) { rA.setPosition(p);}
void Paddle::setSize(sf::Vector2f s) { rA.setSize(s);}
void Paddle::setOrigin(sf::Vector2f o) { rA.setOrigin(o);}
void Paddle::setAngleR(float r) { rA.setRotation(sf::Angle(sf::radians(r)));}
void Paddle::setAngleD(float d) { rA.setRotation(sf::Angle(sf::degrees(d)));}
void Paddle::move(sf::Vector2f os)
{
    rA.move(os);
}
void Paddle::draw(sf::RenderWindow& w)
{
    w.draw(rA);
}