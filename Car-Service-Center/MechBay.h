#ifndef MECH_BAY_H
#define MECH_BAY_H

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
};

#endif
