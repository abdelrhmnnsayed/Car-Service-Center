#ifndef DIAG_BAY_H
#define DIAG_BAY_H

#include <iostream>

class car;

class DiagBay
{
private:
    int ID;
    car* assignedCar;

public:
    DiagBay(int id)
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
        std::cout << "Diagnosis Bay ID: " << ID << " | Assigned: ";

        if (assignedCar != nullptr)
            std::cout << "Yes";
        else
            std::cout << "No";

        std::cout << std::endl;
    }
};

#endif