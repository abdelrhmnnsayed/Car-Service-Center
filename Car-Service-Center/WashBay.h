#ifndef WASH_BAY_H
#define WASH_BAY_H

#include <iostream>
#include "LinkedQueue.h"

class car;

// A wash bay holds several cars at once (up to its capacity).
class WashBay : public LinkedQueue<car*>
{
private:
    int ID;
    int capacity;
    int carCount;
    int busyTime;    // timesteps with at least one car inside
    int busySince;

public:
    WashBay(int id, int cap = 5)
    {
        ID = id;
        capacity = (cap > 0) ? cap : 1;
        carCount = 0;
        busyTime = 0;
        busySince = 0;
    }

    int getID() const { return ID; }
    int getCapacity() const { return capacity; }
    int getCarCount() const { return carCount; }
    int getRemainingCapacity() const { return capacity - carCount; }
    int getBusyTime() const { return busyTime; }
    bool isFull() const { return carCount >= capacity; }
    bool isAvailable() const { return !isFull(); }

    bool assignCar(car* c, int timestep)
    {
        if (c == nullptr || isFull())
            return false;

        if (carCount == 0)
            busySince = timestep;

        enqueue(c);
        carCount++;
        return true;
    }

    // Removes one specific car (it may not be the front one).
    bool releaseCar(car* c, int timestep)
    {
        if (c == nullptr || isEmpty())
            return false;

        LinkedQueue<car*> temporary;
        car* current = nullptr;
        bool removed = false;

        while (dequeue(current))
        {
            if (!removed && current == c)
                removed = true;
            else
                temporary.enqueue(current);
        }

        while (temporary.dequeue(current))
            enqueue(current);

        if (removed)
        {
            carCount--;
            if (carCount == 0)
                busyTime += timestep - busySince;
        }

        return removed;
    }

    void print() const
    {
        std::cout << "W" << ID << "(" << getRemainingCapacity() << " left)";
    }
};

#endif
