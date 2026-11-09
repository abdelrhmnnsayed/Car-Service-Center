#ifndef WAIT_EU_H
#define WAIT_EU_H

#include "LinkedQueue.h"
#include "Car.h"

class WAIT_EU : public LinkedQueue<car*>
{
public:
    int GetTotalServiceTime() const
    {
        int total = 0;
        Node<car*>* current = frontPtr;
        while (current != nullptr)
        {
            car* currentCar = current->getItem();
            if (currentCar != nullptr)
                total += currentCar->getTotalServiceDuration();
            current = current->getNext();
        }
        return total;
    }

    int Count() const
    {
        int count = 0;
        Node<car*>* current = frontPtr;
        while (current != nullptr)
        {
            count++;
            current = current->getNext();
        }
        return count;
    }
};

#endif