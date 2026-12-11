#ifndef OWNED_CARS_H
#define OWNED_CARS_H

#include <iostream>
#include "LinkedQueue.h"
#include "Car.h"

// Queue of every car of the simulation. Center creates each car once, stores its
// pointer here, and deletes it at the end. All other lists only hold pointers.
class Owned_Cars : public LinkedQueue<car*>
{
public:
    int Count() const
    {
        int count = 0;
        for (Node<car*>* p = frontPtr; p != nullptr; p = p->getNext())
            count++;
        return count;
    }

    // True if a car with this ID already exists (used to reject duplicate IDs in the input file).
    bool Contains(int cid) const
    {
        return FindByCID(cid) != nullptr;
    }

    // Returns the car pointer with the given CID, or nullptr if not found.
    car* FindByCID(int cid) const
    {
        for (Node<car*>* p = frontPtr; p != nullptr; p = p->getNext())
        {
            if (p->getItem()->getCID() == cid)
                return p->getItem();
        }
        return nullptr;
    }

    // "100 cars"
    void Print() const
    {
        std::cout << Count() << " cars" << std::endl;
    }
};

#endif
