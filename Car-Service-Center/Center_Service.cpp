// Center_Service.cpp - service stage (features 11 and 12).   Owner: Amina
//
// PLACEHOLDER: the Phase 1 random logic is kept so the program runs end to end.
// Replace it with the real rules: FCFS from each waiting list, wash bay capacity,
// the real service duration, and finished cars to FNSH.
#include <cstdlib>
#include "Center.h"

// 2.8: Up to 6 WAIT cars are assigned to randomly chosen bays.
void Center::AssignWaitingToBays()
{
    for (int i = 0; i < 6; i++)
        AssignOneWaitingCar();
}

// 2.9 / 2.10: Cars that spent 4 timesteps in SERV go to FNSH (40%) or back to WAIT (60%).
void Center::FinishService()
{
    const int SERVICE_TIMESTEPS = 4;   // Phase 1 placeholder: any service takes 4 timesteps

    while (!inServiceCars.isEmpty())
    {
        car* currentCar = nullptr;
        int completionPriority = 0;

        inServiceCars.peek(currentCar, completionPriority);

        if (completionPriority < -timestep)
            break;

        inServiceCars.dequeue(currentCar, completionPriority);

        ReleaseServiceBay(currentCar);
        currentCar->addServiceTime(SERVICE_TIMESTEPS);

        if (rand() % 100 < 40)
            FinishCar(currentCar);
        else
            MoveToNextWaitList(currentCar);
    }
}

// Takes one car from a random non-empty WAIT list.
bool Center::RemoveOneWaitingCar(car*& removedCar)
{
    int start = rand() % 3;

    for (int i = 0; i < 3; i++)
    {
        int choice = (start + i) % 3;

        if (choice == 0 && !waitingMechanical.isEmpty())
            return waitingMechanical.dequeue(removedCar);

        if (choice == 1 && !waitingElectrical.isEmpty())
            return waitingElectrical.dequeue(removedCar);

        if (choice == 2 && !waitingWash.isEmpty())
            return waitingWash.dequeue(removedCar);
    }

    return false;
}

// Picks a random bay type (MB 60%, EB 30%, WB 10%). If no bay of that type is
// available, no car is taken from the WAIT lists.
bool Center::AssignOneWaitingCar()
{
    const int SERVICE_TIMESTEPS = 4;   // Phase 1 placeholder: any service takes 4 timesteps

    int bayChoice = rand() % 100;
    int bayType = 2;

    if (bayChoice < 60)
        bayType = 0;
    else if (bayChoice < 90)
        bayType = 1;

    MechBay* mechanicalBay = nullptr;
    ElecBay* electricalBay = nullptr;
    WashBay* washBay = nullptr;

    if (bayType == 0)
    {
        if (!freeMechanicalBays.peek(mechanicalBay))
            return false;
    }
    else if (bayType == 1)
    {
        if (!freeElectricalBays.peek(electricalBay))
            return false;
    }
    else
    {
        if (!freeWashBays.peek(washBay) || !washBay->isAvailable())
            return false;
    }

    car* currentCar = nullptr;
    if (!RemoveOneWaitingCar(currentCar) || currentCar == nullptr)
        return false;

    if (bayType == 0)
    {
        freeMechanicalBays.dequeue(mechanicalBay);
        mechanicalBay->assignCar(currentCar, timestep);
        currentCar->setMechBay(mechanicalBay);
    }
    else if (bayType == 1)
    {
        freeElectricalBays.dequeue(electricalBay);
        electricalBay->assignCar(currentCar, timestep);
        currentCar->setElecBay(electricalBay);
    }
    else
    {
        washBay->assignCar(currentCar, timestep);
        currentCar->setWashBay(washBay);

        // A wash bay stays in the free list until it reaches its capacity.
        if (washBay->isFull())
        {
            WashBay* fullBay = nullptr;
            freeWashBays.dequeue(fullBay);
        }
    }

    currentCar->setStatus(car::SERV);
    inServiceCars.enqueue(currentCar, -(timestep + SERVICE_TIMESTEPS));
    return true;
}

void Center::ReleaseServiceBay(car* currentCar)
{
    if (currentCar->getMechBay() != nullptr)
    {
        MechBay* bay = currentCar->getMechBay();
        bay->releaseCar(timestep);
        currentCar->setMechBay(nullptr);
        freeMechanicalBays.enqueue(bay);
    }

    if (currentCar->getElecBay() != nullptr)
    {
        ElecBay* bay = currentCar->getElecBay();
        bay->releaseCar(timestep);
        currentCar->setElecBay(nullptr);
        freeElectricalBays.enqueue(bay);
    }

    if (currentCar->getWashBay() != nullptr)
    {
        WashBay* bay = currentCar->getWashBay();
        bool wasFull = bay->isFull();
        bay->releaseCar(currentCar, timestep);
        currentCar->setWashBay(nullptr);

        // A full wash bay is not in the free list; it returns when a car leaves.
        if (wasFull)
            freeWashBays.enqueue(bay);
    }
}
