#include <iostream>
#include "vec2.h"
#include <SFML/Graphics.hpp>


class CTransform
{
public:
    Vec2 position = { 0 , 0 };
    // after collision, to know from which side collider has approached
    // we use pvsPosition
    Vec2 pvsPosition = { 0 , 0 };

    CTransform (const Vec2 &pos)
    :   position(pos)
    ,   pvsPosition(pos)
    {
    }
    
};


class CShape
{
public:
    sf::RectangleShape rectangle;
    sf::CircleShape circle;


    CShape (const Vec2 &dimension , const sf::Color fillColor , float outline)
    {
        rectangle.setSize( { dimension.x , dimension.y } );
        rectangle.setOrigin( { dimension.x / 2 , dimension.y / 2 } );
        rectangle.setFillColor(fillColor);
        rectangle.setOutlineThickness(outline);
    }



    CShape (float r , const sf::Color fillColor , float outline)
    {
        circle.setRadius(r);
        circle.setOrigin( { r , r } );
        circle.setFillColor(fillColor);
        // circle.setOutlineColor(sf::Color::Red);
        circle.setOutlineThickness(outline);
    }
    
    
};


class CInput
{
public:
    bool right = 0;
    bool left = 0;
    bool top = 0;
    bool down = 0;
    CInput () { }
};