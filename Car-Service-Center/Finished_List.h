#ifndef FINISHED_LIST_H
#define FINISHED_LIST_H

#include <iostream>
#include "ArrayStack.h"
#include "Car.h"

// Finished cars. Being a stack, the latest finish is on top.
class Finished_List : public ArrayStack<car*>
{
public:
    int Count() const { return top + 1; }

    // Read-only access by position (0 = oldest, Count() - 1 = latest). Used to write the output file.
    car* GetCarAt(int index) const { return items[index]; }

    // "75 DONE: [C91, 168] ..."  ([CarID, FinishTime], latest first)
    void Print() const
    {
        std::cout << Count() << " DONE: ";
        for (int i = top; i >= 0; --i)
            std::cout << "[C" << items[i]->getCID() << ", " << items[i]->getEndTime() << "] ";
        std::cout << std::endl;
    }
};

#endif
