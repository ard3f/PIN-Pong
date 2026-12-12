#pragma once
#include "menu.hpp"
class Game
{
    private:
    vector<sf::RectangleShape> rs;
    vector<sf::Text> txs;
    public:
    Game () {}
    vector<sf::RectangleShape>& getVectorRect();
    vector<sf::Text>& getVText();
    void keybP1(sf::Vector2f& d, float n);
    void keybP2(sf::Vector2f& d1, sf::Vector2f& d2, float n);
    // void tests_keyb(sf::Vector2f& d, float n);
    void printPos(sf::Shape& pp, string name, char c);
    void mapV1Cr(sf::RenderWindow& w);
    void pauseMenuCr(sf::RenderWindow& w);
    void drawPauseMenu(sf::RenderWindow& w);
    void drawMAPV1(sf::RenderWindow& w);
    void draw_pause(sf::RenderWindow& w, const sf::Font& f, Menu& m);
    void score_input(const sf::Font& f, sf::RenderWindow& w, int& r, int& l);
    void score_input_cr(const sf::Font& f, sf::RenderWindow& w);
};
