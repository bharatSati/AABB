#pragma once
#include <iostream>
#include <memory>
#include "component.h"


class Entity
{
    // no need of defining them rn
    // but maybe if i expand this project i will use them
    size_t m_id = 0;
    std::string m_tag = "default";
    bool m_alive = 0;

    Entity (const int id , const std::string &tag)
    :   m_id(id) ,
        m_tag(tag)
    {
    }

    friend class EntityManager;

public:
    std::shared_ptr<CTransform> cComponent;
    std::shared_ptr<CShape> shape; 

};