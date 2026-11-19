#ifndef REDY_LIST_H
#define REDY_LIST_H

#include <iostream>
#include "LinkedQueue.h"
#include "Car.h"

// Cars ready for diagnosis (FIFO).
class REDY_List : public LinkedQueue<car*>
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
        std::cout << Count() << " REDY: ";
        for (Node<car*>* p = frontPtr; p != nullptr; p = p->getNext())
            std::cout << p->getItem() << " ";
        std::cout << std::endl;
    }
};

#endif
