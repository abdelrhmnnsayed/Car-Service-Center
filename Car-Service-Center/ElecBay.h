#ifndef ELEC_BAY_H
#define ELEC_BAY_H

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
};

#endif
