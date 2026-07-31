#include <iostream>
#include "vec2.h"
#include <SFML/Graphics.hpp>


class CTransform
{
public:
    Vec2 position = { 0 , 0 };

    CTransform (const Vec2 &pos)
    :   position(pos)
    {
    
    }
    
};


class CShape
{
public:
    sf::RectangleShape rectangle;

    CShape (const Vec2 &dimension , const sf::Color fillColor , float outline)
    {
        rectangle.setSize( { dimension.x , dimension.y } );
        rectangle.setOrigin( { dimension.x / 2 , dimension.y / 2 } );
        rectangle.setFillColor(fillColor);
        rectangle.setOutlineThickness(outline);
    }
    
};