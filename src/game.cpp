#include "game.h"
#include <fstream>
#include <iostream>
#include <SFML/Graphics.hpp>



Game::Game(const std::string &config)
{
    init(config);
}

void Game::init(const std::string &config)
{
    std::ifstream file(config);

    // reading music
    std::string type;
    std::string left,right,top,bottom;
    file >> type;
    if(type == "Music")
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
    
    // setting up the window
    m_window.create(
        sf::VideoMode::getDesktopMode() ,
        "aabb" ,
        sf::State::Fullscreen
    );

    
}



void Game::run ()
{
    while(m_running)
    {
        m_entities.update();
    }


}