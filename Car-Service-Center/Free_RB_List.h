#ifndef FREE_RB_LIST_H
#define FREE_RB_LIST_H

#include <iostream>
#include "LinkedQueue.h"
#include "RescueBay.h"

class Free_RB_List : public LinkedQueue<RescueBay*>
{
public:
    int Count() const
    {
        int count = 0;
        for (Node<RescueBay*>* p = frontPtr; p != nullptr; p = p->getNext())
            count++;
        return count;
    }

    void Print() const
    {
        std::cout << Count() << " free RBs: ";
        for (Node<RescueBay*>* p = frontPtr; p != nullptr; p = p->getNext())
        {
            p->getItem()->print();
            if (p->getNext() != nullptr)
                std::cout << ", ";
        }
        std::cout << std::endl;
    }
};

#endif
