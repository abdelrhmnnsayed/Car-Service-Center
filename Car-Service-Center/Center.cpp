#include <cstdlib>
#include "Center.h"

const int DIAGNOSIS_TIMESTEPS = 3;   // Phase 1: fixed diagnosis time
const int SERVICE_TIMESTEPS = 4;     // any service takes 4 timesteps
const int MAX_CARS = 1000;           // capacity of the ArrayStack used by CNCL / FNSH

Center::Center(int diagBays, int mechBays, int elecBays, int washBays, int washCapacity)
{
    totalCars = 0;
    terminalCars = 0;
    timestep = 0;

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

void Center::GenerateRandomCars(int count)
{
    if (count > MAX_CARS)
        count = MAX_CARS;

    for (int i = 0; i < count; i++)
    {
        int vt = 1 + rand() % 1000;
        int pt = 1 + rand() % 1000;
        int dd = 1 + rand() % 10;

        car* newCar = new car(totalCars + 1, pt, vt, dd);
        newCar->setStatus(car::IDLE);

        int numberOfServices = 1 + rand() % 3;
        for (int j = 0; j < numberOfServices; j++)
        {
            Service::ServiceType type = static_cast<Service::ServiceType>(rand() % 3);
            newCar->addService(type, 1 + rand() % 8);
        }

        ownedCars.enqueue(newCar);
        idleCars.InsertCar(newCar);
        totalCars++;
    }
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

// 2.1: Top 50 cars of IDLE are distributed randomly on LATE, ERLY and REDY.
void Center::MoveIdleToLists()
{
    for (int i = 0; i < 50; i++)
    {
        car* currentCar = nullptr;

        if (!idleCars.dequeue(currentCar))
            break;

        int destination = rand() % 3;

        if (destination == 0)
        {
            currentCar->setStatus(car::LATE);
            lateCars.enqueue(currentCar);
        }
        else if (destination == 1)
        {
            currentCar->setStatus(car::ERLY);
            earlyCars.enqueue(currentCar, -currentCar->getPT());   // ordered by PT
        }
        else
        {
            currentCar->setStatus(car::REDY);
            readyCars.enqueue(currentCar);
        }
    }
}

// 2.2: Top 6 cars of ERLY move to REDY.
void Center::MoveEarlyToReady()
{
    for (int i = 0; i < 6; i++)
    {
        car* currentCar = nullptr;
        int priority = 0;

        if (!earlyCars.dequeue(currentCar, priority))
            break;

        currentCar->setStatus(car::REDY);
        readyCars.enqueue(currentCar);
    }
}

// 2.3: With probability 10%, a random car (not the top one) of LATE is cancelled.
void Center::CancelRandomLateCar()
{
    if (rand() % 100 >= 10)
        return;

    car* cancelledCar = nullptr;

    if (lateCars.RemoveRandomNonTopCar(cancelledCar))
        CancelCar(cancelledCar);
}

// 2.4: Top 6 cars of LATE move to REDY.
void Center::MoveLateToReady()
{
    for (int i = 0; i < 6; i++)
    {
        car* currentCar = nullptr;

        if (!lateCars.dequeue(currentCar))
            break;

        currentCar->setStatus(car::REDY);
        readyCars.enqueue(currentCar);
    }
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

        // Negative priority: the earliest completion time is at the front.
        diagnosisCars.enqueue(currentCar, -(timestep + DIAGNOSIS_TIMESTEPS));
    }
}

// 2.7: Cars that spent 3 timesteps in DIAG go to a random WAIT list (80%) or CNCL (20%).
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

        if (rand() % 100 < 20)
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

void Center::SimulateRandom(UI& ui, bool interactive)
{
    bool pause = interactive;

    if (!interactive)
        ui.PrintSilentStart();

    while (terminalCars < totalCars)
    {
        timestep++;

        MoveIdleToLists();            // 2.1
        MoveEarlyToReady();           // 2.2
        CancelRandomLateCar();        // 2.3
        MoveLateToReady();            // 2.4
        AssignReadyToDiagnosis();     // 2.5, 2.6
        FinishDiagnosis();            // 2.7
        AssignWaitingToBays();        // 2.8
        FinishService();              // 2.9, 2.10

        if (pause)
        {
            PrintState(ui);           // 2.11
            if (!ui.WaitForNextStep())
                pause = false;
        }
    }

    // If the user ran to the end ('q'), the last timestep was not printed inside the loop.
    // (When stepping manually to the very end it was already printed there.)
    if (interactive && !pause)
        PrintState(ui);

    ui.PrintSimulationEnd(finishedCars.Count(), cancelledCars.Count(), totalCars, timestep);
}
