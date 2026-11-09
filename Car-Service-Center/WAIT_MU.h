#ifndef WAIT_MU_H
#define WAIT_MU_H

#include "LinkedQueue.h"
#include "Car.h"

class WAIT_MU : public LinkedQueue<car*>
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

    void Print() const
    {
        Node<car*>* current = frontPtr;
        cout << "Waiting cars:" << endl;
        while (current != nullptr)
        {
            car* currentCar = current->getItem();
            if (currentCar != nullptr)
                currentCar->print();
            current = current->getNext();
        }
        cout << "Total service time: " << GetTotalServiceTime() << endl;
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