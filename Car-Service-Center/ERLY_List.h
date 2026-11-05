
#ifndef ERLY_LIST_H
#define ERLY_LIST_H

#include "priQueue.h"
#include "car.h"
#include <cstdlib>

class ERLY_List : public priQueue<car*>
{
public:
    bool RemoveRandomCar(car*& removedCar)
    {
        if (isEmpty())
            return false;

        int count = 0;
        priNode<car*>* current = head;

        while (current != nullptr)
        {
            count++;
            current = current->getNext();
        }

        int randomIndex = rand() % count;

        priNode<car*>* previous = nullptr;
        current = head;

        for (int i = 0; i < randomIndex; i++)
        {
            previous = current;
            current = current->getNext();
        }

        int priority;
        removedCar = current->getItem(priority);

        if (previous == nullptr)
        {
            head = current->getNext();
        }
        else
        {
            previous->setNext(current->getNext());
        }

        delete current;
        return true;
    }
};

#endif
