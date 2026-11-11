#ifndef FINISHED_LIST_H
#define FINISHED_LIST_H

#include "ArrayStack.h"
#include "Car.h"

class Finished_List : public ArrayStack<car*>
{
public:
    int Count() const
    {
        return top + 1;
    }

    void Print() const
    {
        std::cout << "Finished cars (latest timestep first):" << std::endl;

        for (int i = top; i >= 0; --i)
        {
            if (items[i] != nullptr)
            {
                items[i]->print();
                std::cout << "  Finish timestep: "
                          << items[i]->getEndTime() << std::endl;
            }
        }

        std::cout << "Total finished cars: " << Count() << std::endl;
    }
};

#endif
