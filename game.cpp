#include "game.hpp"
vector<sf::RectangleShape>& Game::getVectorRect() { return rs;}
vector<sf::Text>& Game::getVText() { return txs;}

void Game::keybP1(sf::Vector2f& d, float n)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) d.x += n;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) d.x -= n;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) d.y -= n;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) d.y += n;
}
void Game::keybP2(sf::Vector2f& d1, sf::Vector2f& d2, float n)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) d1.y -= n;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) d1.x -= n;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) d1.y += n;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) d1.x += n;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) d2.y -= n;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) d2.x -= n;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) d2.y += n;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) d2.x += n;
}
// void Game::tests_keyb(sf::Vector2f& d, float n)
// {
//     if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num1)) d.x -= n;
//     if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num2)) d.y -= n;
//     if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num3)) d.y += n;
//     if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num4)) d.x += n;
// }
void Game::printPos(sf::Shape& pp, string name, char c)
{
    if (c == '1' || c == '3') cout << "(" << name << ")|pX: " << pp.getPosition().x << "/pY: " << pp.getPosition().y << "|\n";
    if (c == '2' || c == '3') cout << "(" << name << ")|gPX: " << pp.getGlobalBounds().position.x << "/gPY: " << pp.getGlobalBounds().position.y << "/sX: " << pp.getGlobalBounds().size.x << "/sY: " << pp.getGlobalBounds().size.y << "|\n";
}
void Game::mapV1Cr(sf::RenderWindow& w)
{
    rs.clear();
    sf::Vector2f ws = winSizeF(w);

    for (size_t i = 0; i < 3; i++)
    {
        rs.emplace_back(sf::RectangleShape({4.f, winSizeF(w).y}));
        rs[i].setOrigin(rs[i].getSize() / 2.f);
    }
    rs[0].setFillColor(sf::Color(255, 255, 255, 100));
    rs[0].setPosition({winSizeF(w).x / 2.f, winSizeF(w).y / 2.f});
    rs[1].setFillColor(sf::Color(255, 120, 0, 150));
    rs[1].setPosition({40, winSizeF(w).y / 2});
    rs[2].setFillColor(rs[1].getFillColor());
    rs[2].setPosition({winSizeF(w).x - 40, winSizeF(w).y / 2});
}
void Game::drawMAPV1(sf::RenderWindow& w)
{
    for (size_t i = 0; i < 3; i++)
        w.draw(rs[i]);
}
void Game::pauseMenuCr(sf::RenderWindow& w)
{
    if (rs.size() > 3) return;
    for (size_t i = 0; i < 3; i++)
    {
        rs.emplace_back(sf::Vector2f({120.f, 70.f}));
    }
    const size_t curr_s = rs.size();
    for (size_t i = curr_s - 3; i < curr_s; i++)
    {
        rs[i].setOrigin(rs[i].getSize() / 2.f);
        rs[i].setFillColor(sf::Color::Black);
        rs[i].setOutlineColor(sf::Color::White);
        rs[i].setOutlineThickness(2);
    }
    const int s = static_cast<int>(rs.size() - 3);
    rs[s].setPosition({winSizeF(w).x / 2.f, winSizeF(w).y / 2.f - 250.f});
    rs[s + 1].setPosition({winSizeF(w).x / 2.f, rs[3].getPosition().y + 220.f});
    rs[s + 2].setPosition({winSizeF(w).x / 2.f, rs[4].getPosition().y + 120.f});
}
void Game::score_input_cr(const sf::Font& f, sf::RenderWindow& w)
{
    for (size_t i = 0; i < 2; i++)
    {
        txs.emplace_back(sf::Text(f, "0", 100.f));
        txs[i].setOrigin(txs[i].getLocalBounds().position + txs[i].getLocalBounds().size / 2.f);
        txs[i].setFillColor(sf::Color(255, 255, 255, 50));
    }

    txs[0].setPosition({(rs[0].getPosition().x + rs[1].getPosition().x) / 2.f - 20.f, winSizeF(w).y / 2.f});
    txs[1].setPosition({(rs[0].getPosition().x + rs[2].getPosition().x) / 2.f + 20.f, winSizeF(w).y / 2.f});
}
void Game::score_input(const sf::Font& f, sf::RenderWindow& w, int& sc_r, int& sc_l)
{
    int ns_r = std::stoi(txs[0].getString().toAnsiString()), ns_l = std::stoi(txs[1].getString().toAnsiString());
    if (sc_r != ns_r) 
    { 
        txs[0].setString(to_string(sc_r));
        ns_r = sc_r; 
    } else if (sc_l != ns_l)
    {
        txs[1].setString(to_string(sc_l));
        ns_l = sc_r;
    }
    w.draw(txs[0]);
    w.draw(txs[1]);
    // Example: ns_r = new score right; ns_l = new score left; 
}
void Game::draw_pause(sf::RenderWindow& w, const sf::Font& f, Menu& m)
{
    sf::Vector2f posm(sf::Mouse::getPosition(w));

    txs.emplace_back(sf::Text(f, "Menu", 30.f));
    txs.emplace_back(sf::Text(f, "Continue", 30.f));
    txs.emplace_back(sf::Text(f, "Exit", 30.f));

    const size_t sl = txs.size(); // sl = start last
    for (size_t i = sl - 3; i < sl; i++)
    {
        txs[i].setOrigin(txs[i].getGlobalBounds().size / 2.f);
    }
    const int fs = static_cast<int>(txs.size() - 3); // fs = first start

    txs[fs].setPosition({rs[3].getPosition().x - 2.f, rs[3].getPosition().y - 5.f});
    txs[fs + 1].setPosition({rs[4].getPosition().x - 1.f, rs[4].getPosition().y - 5.f});
    txs[fs + 2].setPosition({rs[5].getPosition().x - 1.f, rs[5].getPosition().y - 5.f});

    sf::Color c(rs[3].getFillColor());

    (m.test(posm, rs[4])) ? rs[4].setFillColor(sf::Color(0, 120, 0)) : rs[4].setFillColor(c);
    (m.test(posm, rs[5])) ? rs[5].setFillColor(sf::Color(220, 0, 0)) : rs[5].setFillColor(c);

    sf::RectangleShape blackR(winSizeF(w));
    blackR.setOrigin(blackR.getSize() / 2.f);
    blackR.setPosition(winSizeF(w) / 2.f);
    blackR.setFillColor(sf::Color(0, 1, 1, 100));
    w.draw(blackR);
    for (size_t i = 3; i < 6; ++i)
        w.draw(rs[i]);
    for (size_t i = fs; i < sl; i++)
        w.draw(txs[i]);
}