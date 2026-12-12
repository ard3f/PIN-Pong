#include "menu.hpp"
Menu::Menu(const sf::Font& f, sf::RenderWindow& w) : title_t(f, "PIN-Pong", 30), play_t(f, "Play", 30), exit_t(f, "Exit", 30), beta_t(f, "beta-0.1.0v", 30)
{
    title_t.setOrigin(title_t.getGlobalBounds().size / 2.f); 
    title_t.setScale({3.f, 3.f});
    title_t.setPosition({winSizeF(w).x / 2.f - title.getGlobalBounds().size.x / 2.f, 120.f});

    play_t.setOrigin(play_t.getGlobalBounds().size / 2.f);
    play_t.setPosition({winSizeF(w).x / 2.f - play.getGlobalBounds().size.x / 2.f, 330.f});
    play_t.setScale({2.f, 2.f});

    exit_t.setOrigin(exit_t.getGlobalBounds().size / 2.f);
    exit_t.setPosition({(winSizeF(w).x / 2.f - exit_t.getGlobalBounds().size.x / 2.f) + 15.f, 525});
    exit_t.setScale({2.f, 2.f});

    beta_t.setOrigin(beta_t.getLocalBounds().size + beta_t.getLocalBounds().position);
    beta_t.setPosition({winSizeF(w).x, winSizeF(w).y - 10.f});

    title.setSize({winSizeF(w).x / 2.f - 100.f, 100.f});
    play.setSize({winSizeF(w).x / 2.f - 600.f, 100.f});
    exit.setSize({winSizeF(w).x / 2.f - 600.f, 100.f});

    title.setOrigin(title.getSize() / 2.f);
    title.setFillColor(sf::Color::Black);
    title.setOutlineColor(sf::Color::White);
    title.setOutlineThickness(2);
    title.setPosition({winSizeF(w).x / 2.f, winSizeF(w).y / 2.f - 400.f});

    play.setOrigin(play.getSize() / 2.f);
    play.setPosition({winSizeF(w).x / 2.f, winSizeF(w).y / 2.f - 200.f});
    play.setFillColor(sf::Color::Black);
    play.setOutlineColor(sf::Color::White);
    play.setOutlineThickness(2);

    exit.setOrigin(exit.getSize() / 2.f);
    exit.setPosition({winSizeF(w).x / 2.f, play.getPosition().y + 200.f});
    exit.setFillColor(sf::Color::Black);
    exit.setOutlineColor(sf::Color::White);
    exit.setOutlineThickness(2);

    title_t.setFillColor(sf::Color::White);
    play_t.setFillColor(sf::Color::White);
    exit_t.setFillColor(sf::Color::White);
    beta_t.setFillColor(sf::Color(255, 0, 250));
    beta_t.setOutlineColor(sf::Color::Black);
    beta_t.setOutlineThickness(1);
}
sf::RectangleShape& Menu::title_get() { return title;}
sf::RectangleShape& Menu::play_get() { return play;}
sf::RectangleShape& Menu::exit_get() { return exit;}

void Menu::drawMenu(sf::RenderWindow& w)
{
    w.clear(sf::Color(120, 30, 190));
    sf::Vector2f posm(sf::Mouse::getPosition(w));
    
    (test(posm, play)) ? (play.setFillColor(sf::Color(0, 220, 0)), play_t.setFillColor(sf::Color(0, 100, 0))) : (play.setFillColor(sf::Color::Black), play_t.setFillColor(sf::Color::White));
    (test(posm, exit)) ? (exit.setFillColor(sf::Color(200, 0, 0)), exit_t.setFillColor(sf::Color(100, 0, 0))) : (exit.setFillColor(sf::Color::Black), exit_t.setFillColor(sf::Color::White));

    w.draw(title);
    w.draw(play);
    w.draw(exit);

    w.draw(title_t);
    w.draw(play_t);
    w.draw(exit_t);
    w.draw(beta_t);
}
bool Menu::test(const sf::Vector2f& pos, sf::RectangleShape& r)
{
    return r.getGlobalBounds().contains(pos);
}
sf::Vector2f winSizeF(sf::RenderWindow& w)
{
    sf::Vector2f ww(static_cast<float>(w.getSize().x), static_cast<float>(w.getSize().y));
    return ww;
}