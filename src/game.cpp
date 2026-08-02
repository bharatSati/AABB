#include "game.h"
#include <fstream>
#include <iostream>
#include <SFML/Graphics.hpp>
#include <random>

#include <cmath>



Game::Game(const std::string &config)
{
    init(config);
}

void Game::init(const std::string &config)
{
    std::ifstream file(config);

    // reading music
    std::string type;
    std::string left,right,top,bottom,fun;
    file >> type;
    if(type == "Direction")
    {
        file >> left >> right >> top >> bottom;
        // load the left music
        if(!(m_music.left.openFromFile(left)))
        {
            std::cout << "Music cant be accessed" << std::endl;
            std::exit(EXIT_FAILURE);
        }
      

        // load the right music
        if(!(m_music.right.openFromFile(right)))
        {
            std::cout << "Music cant be accessed" << std::endl;
            std::exit(EXIT_FAILURE);
        }

        // load top music
        if(!(m_music.top.openFromFile(top)))
        {
            std::cout << "Music cant be accessed" << std::endl;
            std::exit(EXIT_FAILURE);
        }
      

        // load bottom music
        if(!(m_music.bottom.openFromFile(bottom)))
        {
            std::cout << "Music cant be accessed" << std::endl;
            std::exit(EXIT_FAILURE);
        }
    }

    file >> type;
    if(type == "Fun")
    {
        file >> fun;
        if(!m_music.fun.openFromFile(fun))
        {
            std::cout << "Music cant be accessed" << std::endl;
            std::exit(EXIT_FAILURE);
        }
        m_music.fun.setVolume(30);
    }
    
    // setting up the window
    m_window.create(
        sf::VideoMode::getDesktopMode() ,
        "aabb" ,
        sf::State::Fullscreen
    );
    m_camera = m_window.getDefaultView();
    m_window.setFramerateLimit(60);


    
}



void Game::run ()
{
    sPlayerSpawner();
    sRectangleSpawner();
    while(m_running)
    {
        m_entities.update();
        // std::cout << "hi " << std::endl;
        m_window.setView(m_camera);
        sRender();
        sInputHandler();
        sMovement();
        sCollison();
    }


}


void Game::sPlayerSpawner ()
{
    auto e = m_entities.add("circle");
    float x = m_window.getSize().x / 2;
    float y = m_window.getSize().y / 2;
    e -> cTransform = std::make_shared<CTransform> (Vec2(x , y));
    e -> cShape = std::make_shared<CShape> (30,sf::Color(255,255,255),1);
    e -> cInput = std::make_shared<CInput> ();
    m_player = e;
}



void Game::sRectangleSpawner ()
{
    float x = 1;
    while(x < 2 * m_window.getSize().x)
    {
        // random position
        float y = rand() % m_window.getSize().y;

        // random dimension
        float len = rand() % 101 + 50; // len = [50,150];
        float wid = rand() % 101 + 50; // wid = [50,150];

        // random color
        int r = rand() % 106 + 150; // r = [150 , 255]
        int g = rand() % 106 + 150; // g = [150 , 255]
        int b = rand() % 106 + 150; // b = [150 , 255]


        auto e = m_entities.add("rectangle");
        e -> cTransform = std::make_shared<CTransform> (Vec2{ x , y });
        e -> cShape  = std::make_shared<CShape> (Vec2{wid,len} , sf::Color(r,g,b) , 2);

        x += 200;

    }
}



void Game::sMovement ()
{
    float deltaX = 0,deltaY = 0;
    if(m_player -> cInput -> left) deltaX -= 5;
    if(m_player -> cInput -> right) deltaX += 5;
    if(m_player -> cInput -> top) deltaY -= 5;
    if(m_player -> cInput -> down) deltaY += 5;

    // also mark the previous position of ball as current position
    // and then add this distance
    m_player -> cTransform -> pvsPosition = m_player -> cTransform -> position;

    m_player -> cTransform -> position += Vec2{ deltaX , deltaY };
    m_camera.move({ deltaX , deltaY });
   
}





// the crux of this project
// axis alligned bounding boxed collision detection


void Game::sCollison ()
{
    float rad = m_player -> cShape -> circle.getRadius();
    rad += m_player -> cShape -> circle.getOutlineThickness();
    for(auto &r : m_entities.getEntities())
    {
        if(r -> getTag() == "circle") continue;
        float w = r -> cShape -> rectangle.getSize().x / 2;
        float l = r -> cShape -> rectangle.getSize().y / 2;

        // add thickness to it
        float t = r -> cShape -> rectangle.getOutlineThickness();
        w += t;
        l += t;
        Vec2 dist = m_player -> cTransform -> position - r -> cTransform -> position;

        if( ( std::abs(dist.x) < w + rad ) && ( std::abs(dist.y) < l + rad) )
        {
            // collison detected
            m_music.fun.play();
            // thus make their position what it was before
            // thus push them outside
            Vec2 pdist = m_player -> cTransform -> pvsPosition - r -> cTransform -> position;

            // detect the side of collision using pvs position
            // if their horizontal axis are alligned, it means approached vertically
            if(std::abs(pdist.x) < w + rad)
            {
                // find that intersecting part of both
                // add that to ccurrent position of player
                float error = l + rad - std::abs(dist.y);
                // in pvs frame they have already pseudo collided horizontally
                // means they have collided virtually horizontally
                // thus in this frame player approached vertically, to collide in real

                // if pdist.y is negative it means player was above the object
                // thus player approached from top
                if(pdist.y < 0)
                {
                    // std::cout << "hi" << std::endl;
                    // approached from above
                    m_player -> cTransform -> position.y -= error;
                    m_camera.move({0 , -1*error});
                    m_music.top.play();
                   
                }

                else
                {
                    // approached from down
                    m_player -> cTransform -> position.y += error;
                    m_camera.move({0 , 1*error});
                    m_music.bottom.play();
                }
            }




            else
            {
                float error = w + rad - std::abs(dist.x);
                // in pvs frame they have already pseudo collided vertically
                // means they have collided virtually vertically
                // thus in this frame player approached horizontally, to collide in real

                // if pdist.x is negative it means player was behind the object
                // thus player approached from left
                if(pdist.x < 0)
                {
                    // approached from left
                    m_player -> cTransform -> position.x -= error;
                    m_camera.move({ -1*error , 0 });
                    m_music.left.play();
                }

                else
                {
                    // approached from right
                    m_player -> cTransform -> position.x += error;
                    m_camera.move({ error , 0 });
                    m_music.right.play();
                }
            }
        }

        
    }
}







void Game::sRender()
{
    m_window.clear();
    for(auto &e : m_entities.getEntities())
    {

        Vec2 pos = e -> cTransform -> position;
        std::string tag = e -> getTag();
        if(tag == "circle") e -> cShape -> circle.setPosition( { pos.x , pos.y });
        if(tag == "rectangle") e -> cShape -> rectangle.setPosition( { pos.x , pos.y });
        m_window.draw(e -> cShape -> circle);
        m_window.draw(e -> cShape -> rectangle);

    }
    m_window.display();
}


void Game::sInputHandler()
{
    while(const std::optional event = m_window.pollEvent())
    {
        if(event -> is <sf::Event::Closed>())
        {
            m_running = 0;
            m_window.close();
        }


        const auto* key = event -> getIf <sf::Event::KeyPressed>();
        if(key)
        {
            if(key -> code == sf::Keyboard::Key::Escape)
            {
                m_running = 0;
                m_window.close();
            }
            if(key -> code == sf::Keyboard::Key::Up)
            {
                m_player -> cInput -> top = 1;
            }
            if(key -> code == sf::Keyboard::Key::Down)
            {
                m_player -> cInput -> down = 1;
            }
            if(key -> code == sf::Keyboard::Key::Left)
            {
                m_player -> cInput -> left = 1;
            }
            if(key -> code == sf::Keyboard::Key::Right)
            {
                m_player -> cInput -> right = 1;
            }
        }


        const auto* keyy = event -> getIf <sf::Event::KeyReleased> ();
        if(keyy)
        {
            if(keyy -> code == sf::Keyboard::Key::Up)
            {
                m_player -> cInput -> top = 0;
            }
            if(keyy -> code == sf::Keyboard::Key::Down)
            {
                m_player -> cInput -> down = 0;
            }
            if(keyy -> code == sf::Keyboard::Key::Left)
            {
                m_player -> cInput -> left = 0;
            }
            if(keyy -> code == sf::Keyboard::Key::Right)
            {
                m_player -> cInput -> right = 0;
            }
        }
    }
}