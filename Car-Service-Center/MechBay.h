#ifndef MECH_BAY_H
#define MECH_BAY_H

#include <iostream>

class car;

class MechBay
{
private:
    int ID;
    car* assignedCar;

public:
    MechBay(int id)
    {
        ID = id;
        assignedCar = nullptr;
    }

    int getID() const
    {
        return ID;
    }

    car* getAssignedCar() const
    {
        return assignedCar;
    }

    void assignCar(car* c)
    {
        assignedCar = c;
    }

    void releaseCar()
    {
        assignedCar = nullptr;
    }

    void print() const
    {
        std::cout << "Mechanical Bay ID: " << ID
                  << " | Assigned: " << (assignedCar != nullptr ? "Yes" : "No")
                  << std::endl;
    }
};

#endif
