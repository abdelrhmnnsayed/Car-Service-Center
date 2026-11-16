#ifndef ELEC_BAY_H
#define ELEC_BAY_H

#include <iostream>

class car;

class ElecBay
{
private:
    int ID;
    car* assignedCar;

public:
    ElecBay(int id)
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
        std::cout << "Electrical Bay ID: " << ID << " | Assigned: ";

        if (assignedCar != nullptr)
            std::cout << "Yes";
        else
            std::cout << "No";

        std::cout << std::endl;
    }
};

#endif
