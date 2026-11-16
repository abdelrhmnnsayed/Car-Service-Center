#ifndef WASH_BAY_H
#define WASH_BAY_H

#include <iostream>
#include "LinkedQueue.h"

class car;

// A wash bay can hold multiple cars up to its configured capacity.
class WashBay : public LinkedQueue<car*>
{
private:
    int ID;
    int capacity;

public:
    WashBay(int id, int cap = 5)
    {
        ID = id;

        if (cap > 0)
            capacity = cap;
        else
            capacity = 1;
    }

    int getID() const
    {
        return ID;
    }

    int getCapacity() const
    {
        return capacity;
    }

    int getCarCount() const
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

    bool isFull() const
    {
        return getCarCount() >= capacity;
    }

    bool isAvailable() const
    {
        return !isFull();
    }

    car* getAssignedCar() const
    {
        car* currentCar = nullptr;
        peek(currentCar);
        return currentCar;
    }

    bool assignCar(car* currentCar)
    {
        if (currentCar == nullptr || isFull())
            return false;

        return enqueue(currentCar);
    }

    bool releaseCar(car* carToRelease)
    {
        if (carToRelease == nullptr || isEmpty())
            return false;

        LinkedQueue<car*> temporary;
        car* currentCar = nullptr;
        bool removed = false;

        while (dequeue(currentCar))
        {
            if (!removed && currentCar == carToRelease)
                removed = true;
            else
                temporary.enqueue(currentCar);
        }

        while (temporary.dequeue(currentCar))
            enqueue(currentCar);

        return removed;
    }

    void releaseCar()
    {
        car* currentCar = nullptr;
        dequeue(currentCar);
    }

    void print() const
    {
        std::cout << "Wash Bay ID: " << ID
                  << " | Cars: " << getCarCount()
                  << " / " << capacity << std::endl;
    }
};

#endif
