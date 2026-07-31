#include "include/entityManager.h"


void EntityManager::update ()
{
    for(auto &e : m_toadd)
    {
        m_entities.push_back(e);

    }
    m_toadd.clear();
}


std::shared_ptr<Entity> EntityManager::add (const int id,const std::string &tag)
{
    m_total++;
    auto e = std::shared_ptr<Entity> (new Entity(id,tag));
    m_toadd.push_back(e);
    return e;
    
}


EntityVector EntityManager::getEntities () 
{
    return m_entities;
}