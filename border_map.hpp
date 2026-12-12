#pragma once
#include "game.hpp"
void countersMAP(sf::RenderWindow& wind, sf::Shape& cs);
void countersMap(sf::RenderWindow& wind, vector<sf::Shape>& cs);
void col(sf::Shape& a, const sf::Shape& b);
void colBetween(sf::Shape& a, const sf::Shape& b1, const sf::Shape& b2);