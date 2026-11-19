#ifndef BAY_H
#define BAY_H

#include <iostream>

class car;

// Common data/behaviour of the one-car-at-a-time bays (diagnosis, mechanical, electrical).
class Bay
{
protected:
    int ID;
    car* assignedCar;
    int busyTime;    // total timesteps this bay has been occupied (for utilization)
    int busySince;   // timestep the current car was assigned

public:
    Bay(int id) : ID(id), assignedCar(nullptr), busyTime(0), busySince(0) {}
    virtual ~Bay() {}

    int getID() const { return ID; }
    car* getAssignedCar() const { return assignedCar; }
    bool isBusy() const { return assignedCar != nullptr; }
    int getBusyTime() const { return busyTime; }

    void assignCar(car* c, int timestep)
    {
        assignedCar = c;
        busySince = timestep;
    }

    void releaseCar(int timestep)
    {
        if (assignedCar != nullptr)
            busyTime += timestep - busySince;
        assignedCar = nullptr;
    }
};

#endif
