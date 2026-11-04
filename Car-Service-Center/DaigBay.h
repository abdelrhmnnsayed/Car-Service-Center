#ifndef DIAG_BAY_H
#define DIAG_BAY_H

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
};

#endif