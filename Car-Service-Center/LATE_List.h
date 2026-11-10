#ifndef LATE_LIST_H
#define LATE_LIST_H

#include "LinkedQueue.h"
#include "Car.h"
#include <cstdlib>

class LATE_List : public LinkedQueue<car*>
{
public:
    // Removes a random car other than the front (top) car.
    // A single-car list has no eligible car to cancel.
    bool RemoveRandomNonTopCar(car*& removedCar)
    {
        removedCar = nullptr;

        if (frontPtr == nullptr || frontPtr->getNext() == nullptr)
            return false;

        int eligibleCount = 0;
        Node<car*>* current = frontPtr->getNext();

        while (current != nullptr)
        {
            eligibleCount++;
            current = current->getNext();
        }

        int randomIndex = rand() % eligibleCount;
        Node<car*>* previous = frontPtr;
        current = frontPtr->getNext();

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

    // Retained for any other phase/test that needs an unrestricted random removal.
    bool CancelRandomCar(car*& cancelledCar)
    {
        cancelledCar = nullptr;

        if (isEmpty())
            return false;

        int count = 0;
        Node<car*>* current = frontPtr;

        while (current != nullptr)
        {
            count++;
            current = current->getNext();
        }

        int randomIndex = rand() % count;
        Node<car*>* previous = nullptr;
        current = frontPtr;

        for (int i = 0; i < randomIndex; i++)
        {
            previous = current;
            current = current->getNext();
        }

        cancelledCar = current->getItem();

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
        Node<car*>* current = frontPtr;

        while (current != nullptr)
        {
            count++;
            current = current->getNext();
        }

        return count;
    }

    void Print() const
    {
        Node<car*>* current = frontPtr;
        cout << "LATE cars:" << endl;

        while (current != nullptr)
        {
            car* currentCar = current->getItem();

            if (currentCar != nullptr)
                currentCar->print();

            current = current->getNext();
        }

        cout << "Total LATE cars: " << Count() << endl;
    }
};

#endif
