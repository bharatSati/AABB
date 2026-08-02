#pragma once
#include "entityManager.h"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>


struct music
{
    sf::Music left;
    sf::Music right;
    sf::Music top;
    sf::Music bottom;
    sf::Music fun;
};

class Game
{
    sf::RenderWindow m_window;
    sf::View m_camera;
    std::shared_ptr<Entity> m_player;
    EntityManager m_entities;
    music m_music;
    bool m_running = 1;

    // system
    void sCollison () ;
    void sRender () ;
    void sMovement () ;
    void sInputHandler ();
    void sRectangleSpawner () ;
    void sPlayerSpawner () ;

public:
    Game (const std::string &config) ;
    void init (const std::string &config) ;
    void run () ;

};