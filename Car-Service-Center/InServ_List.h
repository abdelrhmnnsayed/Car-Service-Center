#ifndef INSERV_LIST_H
#define INSERV_LIST_H

#include <iostream>
#include "priQueue.h"
#include "Car.h"
#include "MechBay.h"
#include "ElecBay.h"
#include "WashBay.h"

// Cars inside a service bay. Priority = -(completion timestep).
class InServ_List : public priQueue<car*>
{
public:
    int Count() const { return priQueue<car*>::Count(); }

    // "25 Cars in Serv: [C18, MB9] [C73, EB5]"
    void Print() const
    {
        int priority = 0;
        std::cout << Count() << " Cars in Serv: ";
        for (priNode<car*>* p = head; p != nullptr; p = p->getNext())
        {
            car* c = p->getItem(priority);
            std::cout << "[C" << c->getCID() << ", ";
            if (c->getMechBay() != nullptr && c->getElecBay() != nullptr)
                std::cout << "MB" << c->getMechBay()->getID()
                          << "+EB" << c->getElecBay()->getID();
            else if (c->getMechBay() != nullptr)
                std::cout << "MB" << c->getMechBay()->getID();
            else if (c->getElecBay() != nullptr)
                std::cout << "EB" << c->getElecBay()->getID();
            else if (c->getWashBay() != nullptr)
                std::cout << "WB" << c->getWashBay()->getID();
            else
                std::cout << "-";
            std::cout << "] ";
        }
        std::cout << std::endl;
    }
};

#endif
