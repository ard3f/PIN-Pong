#include "border_map.hpp"
void countersMAP(sf::RenderWindow& wind, sf::Shape& cs)
{  
    sf::Vector2f cPos = cs.getPosition();
    sf::FloatRect glob = cs.getGlobalBounds();
    sf::Vector2f wVF(wind.getSize());

    float newX = std::clamp(glob.position.x, 0.f, wVF.x - glob.size.x);
    float newY = std::clamp(glob.position.y, 0.f, wVF.y - glob.size.y);
    cs.setPosition({cPos.x + (newX - glob.position.x), cPos.y + (newY - glob.position.y)});
}
void col(sf::Shape& a, const sf::Shape& b)
{
    sf::FloatRect aG = a.getGlobalBounds();
    sf::FloatRect bG = b.getGlobalBounds();
    sf::Vector2f posA = a.getPosition();
    float newX = std::clamp(aG.position.x, 0.f, bG.position.x - aG.size.x);
    if (aG.findIntersection(bG))
    {
        a.setPosition({posA.x + (newX - aG.position.x), posA.y});
    }
}
void colBetween(sf::Shape& a, const sf::Shape& b1, const sf::Shape& b2)
{
    sf::FloatRect aG = a.getGlobalBounds();
    sf::FloatRect b1G = b1.getGlobalBounds();
    sf::FloatRect b2G = b2.getGlobalBounds();
    float minx = b1G.position.x + b1G.size.x;
    float maxx = b2G.position.x - aG.size.x;
    if (minx > maxx) return;
    float newX = std::clamp(aG.position.x, minx, maxx);
    if (aG.findIntersection(b1G))
    {
        a.setPosition({a.getPosition().x + (newX - aG.position.x), a.getPosition().y});
    }
    else
    {
        col(a, b2);
    }
}