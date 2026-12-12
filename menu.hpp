#pragma once
#include "../SFML.hpp"
#include "../LIBRARIES.hpp"
class Menu
{
    private:
    sf::RectangleShape title;
    sf::RectangleShape play;
    sf::RectangleShape exit;
    sf::Text title_t;
    sf::Text play_t;
    sf::Text exit_t;
    sf::Text beta_t;
    public:
    Menu(const sf::Font& f, sf::RenderWindow& w);
    sf::RectangleShape& title_get();
    sf::RectangleShape& play_get();
    sf::RectangleShape& exit_get();
    bool test(const sf::Vector2f& pos, sf::RectangleShape& r);
    void drawMenu(sf::RenderWindow& w);
    
};
sf::Vector2f winSizeF(sf::RenderWindow& w);
