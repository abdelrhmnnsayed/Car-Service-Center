#ifndef RESCUE_BAY_H
#define RESCUE_BAY_H

#include <iostream>
#include "Bay.h"

// Mobile service van / rescue unit: serves one remote request at a time.
class RescueBay : public Bay
{
private:
    double speed;

public:
    RescueBay(int id, double baySpeed) : Bay(id), speed(baySpeed) {}

    double getSpeed() const { return speed; }

    // Rescue bay busy time is recorded on dispatch using the calculated travel duration.
    void addBusyTime(int duration)
    {
        if (duration > 0)
            busyTime += duration;
    }

    void clearAssignedCar()
    {
        assignedCar = nullptr;
    }

    void print() const
    {
        std::cout << "R" << ID;
    }
};

#endif
