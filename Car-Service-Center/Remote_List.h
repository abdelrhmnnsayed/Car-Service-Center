#ifndef REMOTE_LIST_H
#define REMOTE_LIST_H

#include <iostream>
#include "LinkedQueue.h"
#include "Car.h"

// Remote requests wait in request order for an available rescue bay.
class Remote_List : public LinkedQueue<car*>
{
public:
    int Count() const
    {
        int count = 0;
        for (Node<car*>* p = frontPtr; p != nullptr; p = p->getNext())
            count++;
        return count;
    }

    void Print() const
    {
        std::cout << Count() << " RMOT cars waiting: ";
        for (Node<car*>* p = frontPtr; p != nullptr; p = p->getNext())
            std::cout << "[C" << p->getItem()->getCID() << ", "
                      << p->getItem()->getRemoteDistanceKm() << " km] ";
        std::cout << std::endl;
    }
};

#endif
