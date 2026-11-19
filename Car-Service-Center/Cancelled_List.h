#ifndef CANCELLED_LIST_H
#define CANCELLED_LIST_H

#include <iostream>
#include "ArrayStack.h"
#include "Car.h"

// Cancelled cars. Being a stack, the latest cancellation is on top.
class Cancelled_List : public ArrayStack<car*>
{
public:
    int Count() const { return top + 1; }

    // "1 cancelled: [C99, 68] ..."  ([CarID, CancelTime], latest first)
    void Print() const
    {
        std::cout << Count() << " cancelled: ";
        for (int i = top; i >= 0; --i)
            std::cout << "[C" << items[i]->getCID() << ", " << items[i]->getEndTime() << "] ";
        std::cout << std::endl;
    }
};

#endif
