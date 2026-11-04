#ifndef WASH_BAY_H
#define WASH_BAY_H

class car;

class WashBay
{
private:
    int ID;
    car* assignedCar;

public:
    WashBay(int id)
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