#include "game.h"
#include <fstream>
#include <iostream>
#include <SFML/Graphics.hpp>
#include <random>



Game::Game(const std::string &config)
{
    init(config);
}

void Game::init(const std::string &config)
{
    // std::ifstream file(config);

    // // reading music
    // std::string type;
    // std::string left,right,top,bottom;
    // file >> type;
    // if(type == "Music")
    // {
    //     file >> left >> right >> top >> bottom;
    //     // load the left music
    //     if(!(m_music.left.openFromFile(left)))
    //     {
    //         std::cout << "Music cant be accessed" << std::endl;
    //         std::exit(EXIT_FAILURE);
    //     }

    //     // load the right music
    //     if(!(m_music.right.openFromFile(right)))
    //     {
    //         std::cout << "Music cant be accessed" << std::endl;
    //         std::exit(EXIT_FAILURE);
    //     }

    //     // load top music
    //     if(!(m_music.top.openFromFile(top)))
    //     {
    //         std::cout << "Music cant be accessed" << std::endl;
    //         std::exit(EXIT_FAILURE);
    //     }

    //     // load bottom music
    //     if(!(m_music.bottom.openFromFile(bottom)))
    //     {
    //         std::cout << "Music cant be accessed" << std::endl;
    //         std::exit(EXIT_FAILURE);
    //     }
    // }
    
    // setting up the window
    m_window.create(
        sf::VideoMode::getDesktopMode() ,
        "aabb" ,
        sf::State::Fullscreen
    );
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
        sRender();
        sInputHandler();
    }


}

void Game::sPlayerSpawner ()
{
    auto e = m_entities.add("player");
    float x = m_window.getSize().x / 2;
    float y = m_window.getSize().y / 2;
    e -> cTransform = std::make_shared<CTransform> (Vec2(x , y));
    e -> cShape = std::make_shared<CShape> (10,sf::Color(255,255,255),1);
    e -> cInput = std::make_shared<CInput> ();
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


void Game::sRender()
{
    m_window.clear();
    for(auto &e : m_entities.getEntities())
    {

        Vec2 pos = e -> cTransform -> position;
        e -> cShape -> circle.setPosition( { pos.x , pos.y });
        e -> cShape -> rectangle.setPosition( { pos.x , pos.y });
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