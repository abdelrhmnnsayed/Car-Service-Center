#include <cstdlib>
#include "Center.h"

const int SERVICE_TIMESTEPS = 4;     // any service takes 4 timesteps
const int MAX_CARS = 1000;           // capacity of the ArrayStack used by CNCL / FNSH

Center::Center() : Center(0, 0, 0, 0, 0)
{
}

Center::Center(int diagBays, int mechBays, int elecBays, int washBays, int washCapacity)
{
    totalCars = 0;
    terminalCars = 0;
    timestep = 0;
    onTimeCarsSinceLateRelease = 0;

    for (int i = 1; i <= diagBays; i++)
    {
        DiagBay* bay = new DiagBay(i);
        ownedBays.enqueue(bay);
        freeDiagnosisBays.enqueue(bay);
    }

    for (int i = 1; i <= mechBays; i++)
    {
        MechBay* bay = new MechBay(i);
        ownedBays.enqueue(bay);
        freeMechanicalBays.enqueue(bay);
    }

    for (int i = 1; i <= elecBays; i++)
    {
        ElecBay* bay = new ElecBay(i);
        ownedBays.enqueue(bay);
        freeElectricalBays.enqueue(bay);
    }

    for (int i = 1; i <= washBays; i++)
    {
        WashBay* bay = new WashBay(i, washCapacity);
        ownedWashBays.enqueue(bay);
        freeWashBays.enqueue(bay);
    }
}

Center::~Center()
{
    // The lists only hold pointers; the objects are deleted here, exactly once.
    car* currentCar = nullptr;
    while (ownedCars.dequeue(currentCar))
        delete currentCar;

    Bay* bay = nullptr;
    while (ownedBays.dequeue(bay))
        delete bay;

    WashBay* washBay = nullptr;
    while (ownedWashBays.dequeue(washBay))
        delete washBay;
}

// ---------------------------------------------------------------- helpers

void Center::MoveToRandomWaitList(car* currentCar)
{
    if (currentCar == nullptr)
        return;

    currentCar->setStatus(car::WAIT);
    currentCar->beginWait(timestep);

    int choice = rand() % 3;

    if (choice == 0)
        waitingMechanical.enqueue(currentCar);
    else if (choice == 1)
        waitingElectrical.enqueue(currentCar);
    else
        waitingWash.enqueue(currentCar);
}

void Center::CancelCar(car* currentCar)
{
    currentCar->setStatus(car::CNCL);
    currentCar->setEndTime(timestep);
    cancelledCars.push(currentCar);
    terminalCars++;
}

void Center::FinishCar(car* currentCar)
{
    currentCar->setStatus(car::FNSH);
    currentCar->setEndTime(timestep);
    finishedCars.push(currentCar);
    terminalCars++;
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

    currentCar->endWait(timestep);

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

// ------------------------------------------------------ steps of a timestep

// Phase-2 cancellation: uses Pcancel and may select any late car.
void Center::HandleLateCancellation()
{
    if (rand() % 100 >= Pcancel)
        return;

    car* cancelledCar = nullptr;

    if (lateCars.RemoveRandomCar(cancelledCar))
        CancelCar(cancelledCar);
}

// Phase 2: after every three on-time arrivals, move up to two LATE cars to REDY.
void Center::MoveLateToReady()
{
    if (onTimeCarsSinceLateRelease < 3)
        return;

    int movedCars = 0;
    car* currentCar = nullptr;

    while (movedCars < 2 && lateCars.dequeue(currentCar))
    {
        currentCar->setStatus(car::REDY);
        readyCars.enqueue(currentCar);
        movedCars++;
    }

    // Spend three on-time arrivals to release one batch of late cars.
    onTimeCarsSinceLateRelease -= 3;
}

// 2.5 / 2.6: Every free diagnosis bay takes one car from REDY (diagnosis = 3 timesteps).
void Center::AssignReadyToDiagnosis()
{
    while (!freeDiagnosisBays.isEmpty() && !readyCars.isEmpty())
    {
        DiagBay* bay = nullptr;
        car* currentCar = nullptr;

        freeDiagnosisBays.dequeue(bay);
        readyCars.dequeue(currentCar);

        bay->assignCar(currentCar, timestep);
        currentCar->setDiagBay(bay);
        currentCar->setStatus(car::DIAG);

        // Negative priority puts the earliest completion time at the front.
        diagnosisCars.enqueue(currentCar, -(timestep + currentCar->getDD()));
    }
}

// Cars that complete diagnosis go to a random WAIT list or CNCL.
void Center::FinishDiagnosis()
{
    while (!diagnosisCars.isEmpty())
    {
        car* currentCar = nullptr;
        int completionPriority = 0;

        diagnosisCars.peek(currentCar, completionPriority);

        if (completionPriority < -timestep)
            break;

        diagnosisCars.dequeue(currentCar, completionPriority);

        DiagBay* bay = currentCar->getDiagBay();
        bay->releaseCar(timestep);
        currentCar->setDiagBay(nullptr);
        freeDiagnosisBays.enqueue(bay);

        bool shouldCancel = rand() % 100 < Pcancel;

        if (shouldCancel)
            CancelCar(currentCar);
        else
            MoveToRandomWaitList(currentCar);
    }
}

// 2.8: Up to 6 WAIT cars are assigned to randomly chosen bays.
void Center::AssignWaitingToBays()
{
    for (int i = 0; i < 6; i++)
        AssignOneWaitingCar();
}

// 2.9 / 2.10: Cars that spent 4 timesteps in SERV go to FNSH (40%) or back to WAIT (60%).
void Center::FinishService()
{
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
            MoveToRandomWaitList(currentCar);
    }
}

void Center::PrintState(const UI& ui) const
{
    ui.PrintTimestep(idleCars, earlyCars, lateCars, readyCars,
                     freeDiagnosisBays, diagnosisCars,
                     waitingMechanical, waitingElectrical, waitingWash,
                     freeMechanicalBays, freeElectricalBays, freeWashBays,
                     inServiceCars, cancelledCars, finishedCars, timestep);
}

void Center::Simulate(UI& ui, bool interactive)
{
    bool pause = interactive;

    if (!interactive)
        ui.PrintSilentStart();

    while (terminalCars < totalCars)
    {
        timestep++;

        // Phase 2: classify cars whose actual arrival time has been reached.
        bool onTimeCarArrived = ClassifyArrivedCars();
        MoveEarlyCarsToReady(onTimeCarArrived);
        HandleLateCancellation();
        HandleEarlyRescheduling();
        MoveLateToReady();
        AssignReadyToDiagnosis();
        FinishDiagnosis();
        AssignWaitingToBays();
        FinishService();

        if (pause)
        {
            PrintState(ui);
            if (!ui.WaitForNextStep())
                pause = false;
        }
    }

    if (interactive && !pause)
        PrintState(ui);

    ui.PrintSimulationEnd(finishedCars.Count(), cancelledCars.Count(), totalCars, timestep);
}
