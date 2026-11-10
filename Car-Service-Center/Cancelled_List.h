#ifndef CANCELLED_LIST_H
#define CANCELLED_LIST_H

#include "ArrayStack.h"
#include "Car.h"

class Cancelled_List : public ArrayStack<car*>
{
public:
    int Count() const
    {
        return top + 1;
    }

    void Print() const
    {
        std::cout << "Cancelled cars (latest timestep first):" << std::endl;

        for (int i = top; i >= 0; --i)
        {
            if (items[i] != nullptr)
            {
                items[i]->print();
                std::cout << "  Cancellation timestep: "
                          << items[i]->getEndTime() << std::endl;
            }
        }

        std::cout << "Total cancelled cars: " << Count() << std::endl;
    }
};

#endif
