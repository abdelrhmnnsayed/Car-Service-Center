#ifndef DIAG_LIST_H
#define DIAG_LIST_H

#include <iostream>
#include "priQueue.h"
#include "Car.h"
#include "DiagBay.h"

// Cars being diagnosed. Priority = -(completion timestep), so the car that
// finishes first is at the front.
class DIAG_List : public priQueue<car*>
{
public:
    int Count() const { return priQueue<car*>::Count(); }

    // "7 Cars in Diag: [C1, D9] [C3, D5]"
    void Print() const
    {
        int priority = 0;
        std::cout << Count() << " Cars in Diag: ";
        for (priNode<car*>* p = head; p != nullptr; p = p->getNext())
        {
            car* c = p->getItem(priority);
            std::cout << "[C" << c->getCID() << ", ";
            if (c->getDiagBay() != nullptr)
                std::cout << "D" << c->getDiagBay()->getID();
            else
                std::cout << "-";
            std::cout << "] ";
        }
        std::cout << std::endl;
    }
};

#endif
