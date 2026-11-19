#ifndef LATE_LIST_H
#define LATE_LIST_H

#include <iostream>
#include <cstdlib>
#include "LinkedQueue.h"
#include "Car.h"

// Late cars, in the order they arrived.
class LATE_List : public LinkedQueue<car*>
{
public:
    // Removes a random car other than the front (top) one.
    // Returns false if the list has no such car.
    bool RemoveRandomNonTopCar(car*& removedCar)
    {
        removedCar = nullptr;

        if (frontPtr == nullptr || frontPtr->getNext() == nullptr)
            return false;

        int eligibleCount = Count() - 1;
        int randomIndex = rand() % eligibleCount;

        Node<car*>* previous = frontPtr;
        Node<car*>* current = frontPtr->getNext();

        for (int i = 0; i < randomIndex; i++)
        {
            previous = current;
            current = current->getNext();
        }

        removedCar = current->getItem();
        previous->setNext(current->getNext());

        if (current == backPtr)
            backPtr = previous;

        delete current;
        return true;
    }

    int Count() const
    {
        int count = 0;
        for (Node<car*>* p = frontPtr; p != nullptr; p = p->getNext())
            count++;
        return count;
    }

    void Print() const
    {
        std::cout << Count() << " LATE: ";
        for (Node<car*>* p = frontPtr; p != nullptr; p = p->getNext())
            std::cout << p->getItem() << " ";
        std::cout << std::endl;
    }
};

#endif
