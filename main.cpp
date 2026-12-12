#include "border_map.hpp"
#include "game.hpp"
#include "paddle.hpp"
#include "ball.hpp"
#include "menu.hpp"
enum State
{
    menu, game, pause
};
int main()
{
    sf::RenderWindow w(sf::VideoMode({1920, 1080}), "PIN-Pong");
    w.setFramerateLimit(144);
    Game g;
    Paddle LeftP({4.f, 50.f}, {0.f, 0.f});
    Paddle RightP(LeftP.getSize(), {0.f, 0.f});
    sf::Font f;
    if (!f.openFromFile("Roboto-Black.ttf"))
    {
        return -1;
    }
    Menu menu(f, w);
    Ball ball(6.f, w);
    sf::Clock cl;
    float sp = 150.f;
    State st = State::menu;
    int a = 0, b = 0;
    auto reset = [&]() { a = 0, b = 0; st = State::game; g.mapV1Cr(w); 
    LeftP.setPos({(g.getVectorRect()[0].getPosition().x + g.getVectorRect()[1].getPosition().x) / 2.f, (g.getVectorRect()[0].getPosition().y + g.getVectorRect()[1].getPosition().y) / 2.f});
    RightP.setPos({(g.getVectorRect()[0].getPosition().x + g.getVectorRect()[2].getPosition().x) / 2.f, (g.getVectorRect()[0].getPosition().y + g.getVectorRect()[2].getPosition().y) / 2.f});
    ball.reset(w, true);};
    while (w.isOpen())
    {
        
        while (std::optional ev = w.pollEvent())
        {
            if (ev->is<sf::Event::Closed>())
            {
                w.close();
            }
            if (ev->is<sf::Event::KeyPressed>())
            {
                
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape))
                {
                    if (st == State::game) st = State::pause;
                    else if (st == State::pause) st = State::game;
                }
            }
            if (ev->is<sf::Event::MouseButtonPressed>())
            {
                sf::Vector2f posm(sf::Mouse::getPosition(w));
                if (st == State::menu)
                {
                    if (menu.test(posm, menu.play_get())) 
                    {
                        reset();
                    }
                    else if (menu.test(posm, menu.exit_get())) w.close();
                }
                if (st == State::pause)
                {
                    
                    if (menu.test(posm, g.getVectorRect()[4])) 
                    { 
                        st = State::game;
                    }
                    else if (menu.test(posm, g.getVectorRect()[5])) st = State::menu;
                }
            }
        } 

        w.clear();
        if (st == State::menu)
        {
            menu.drawMenu(w);
        } else if (st == State::game || st == State::pause)
        {
            g.score_input_cr(f, w);
            float t = cl.restart().asSeconds();
            t = std::min(t, 0.02f);

            if (st == State::game)
            {
                sf::Vector2f dir1(0.f, 0.f);
                sf::Vector2f dir2(0.f, 0.f);
                sf::Vector2f p1(RightP.getPos());
                sf::Vector2f p2(LeftP.getPos());

                g.keybP2(dir1, dir2, 2.f);
                RightP.move(dir2 * sp * t);
                LeftP.move(dir1 * sp * t);
                countersMAP(w, LeftP.getRect());
                countersMAP(w, RightP.getRect());
                colBetween(LeftP.getRect(), g.getVectorRect()[1], g.getVectorRect()[0]);
                colBetween(RightP.getRect(), g.getVectorRect()[0], g.getVectorRect()[2]);

                sf::Vector2f posb(ball.getPos());
                sf::Vector2f pAFT1((RightP.getPos() - p1) / t);
                sf::Vector2f pAFT2((LeftP.getPos() - p2) / t);
                float x = g.getVectorRect()[1].getPosition().x;
                float x2 = g.getVectorRect()[2].getPosition().x;
                Goal go = ball.update(w, t, x, x2);
                ball.colRockets(LeftP.getRect(), pAFT2);
                ball.colRockets(RightP.getRect(), pAFT1);

                if (go == Goal::Right)
                {
                    a++; ball.reset(w, true);
                } else if (go == Goal::Left)
                {
                    b++; ball.reset(w, false);
                }
                g.score_input(f, w, a, b);
            }
            g.drawMAPV1(w);
            g.pauseMenuCr(w);
            ball.draw(w);
            LeftP.draw(w);
            RightP.draw(w);
            if (st == State::pause)
            {
                g.draw_pause(w, f, menu);
            }
        }
        w.display();
    }
    return 0;
}