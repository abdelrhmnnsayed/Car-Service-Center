#ifndef ERLY_LIST_H
#define ERLY_LIST_H

#include <iostream>
#include <cstdlib>
#include "priQueue.h"
#include "Car.h"

// Early cars, ordered by appointment time (priority = -PT, so the smallest PT is first).
class ERLY_List : public priQueue<car*>
{
public:
    // Removes a random car (used for early-appointment rescheduling).
    bool RemoveRandomCar(car*& removedCar)
    {
        if (isEmpty())
            return false;

        int randomIndex = rand() % Count();

        priNode<car*>* previous = nullptr;
        priNode<car*>* current = head;

        for (int i = 0; i < randomIndex; i++)
        {
            previous = current;
            current = current->getNext();
        }

        int priority;
        removedCar = current->getItem(priority);

        if (previous == nullptr)
            head = current->getNext();
        else
            previous->setNext(current->getNext());

        delete current;
        return true;
    }

    int Count() const { return priQueue<car*>::Count(); }

    void Print() const
    {
        int priority = 0;
        std::cout << Count() << " ERLY: ";
        for (priNode<car*>* p = head; p != nullptr; p = p->getNext())
            std::cout << p->getItem(priority) << " ";
        std::cout << std::endl;
    }
};

#endif
