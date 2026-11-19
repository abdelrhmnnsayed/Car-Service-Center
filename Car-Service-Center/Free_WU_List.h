#ifndef FREE_WU_LIST_H
#define FREE_WU_LIST_H

#include <iostream>
#include "LinkedQueue.h"
#include "WashBay.h"

// Wash bays that still have room. A bay stays here until it is full.
class Free_WU_List : public LinkedQueue<WashBay*>
{
public:
    int Count() const
    {
        int count = 0;
        for (Node<WashBay*>* p = frontPtr; p != nullptr; p = p->getNext())
            count++;
        return count;
    }

    // "3 WB free: W1(5 left), W2(2 left)"  (bay ID and remaining capacity)
    void Print() const
    {
        std::cout << Count() << " WB free: ";
        for (Node<WashBay*>* p = frontPtr; p != nullptr; p = p->getNext())
        {
            p->getItem()->print();
            if (p->getNext() != nullptr)
                std::cout << ", ";
        }
        std::cout << std::endl;
    }
};

#endif
