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
    // Removes a uniformly random car, including the front car.
    // Returns false if the list is empty.
    bool RemoveRandomCar(car*& removedCar)
    {
        removedCar = nullptr;

        if (frontPtr == nullptr)
            return false;

        int randomIndex = rand() % Count();
        Node<car*>* previous = nullptr;
        Node<car*>* current = frontPtr;

        for (int i = 0; i < randomIndex; i++)
        {
            previous = current;
            current = current->getNext();
        }

        removedCar = current->getItem();

        if (previous == nullptr)
            frontPtr = current->getNext();
        else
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
