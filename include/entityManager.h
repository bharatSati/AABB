#pragma once
#include "entity.h"

typedef std::vector<std::shared_ptr<Entity>> EntityVector;


class EntityManager
{
    EntityVector m_entities;
    EntityVector m_toadd;
    size_t m_total = 0;

public:
    EntityManager () {}

    void update () ;

    std::shared_ptr<Entity> add(const int id,const std::string &tag) ;

    EntityVector getEntities () ;


};