#include <cstdlib>
#include "Center.h"

void Center::MoveArrivedCars()
{
    car* currentCar = nullptr;

    onTimeCarsThisTimestep = 0;   // start counting this timestep's on-time cars

    while (idleCars.peek(currentCar) && currentCar != nullptr &&
           currentCar->getVT() <= timestep)
    {
        idleCars.dequeue(currentCar);

        if (currentCar->getVT() < currentCar->getPT())
        {
            currentCar->setStatus(car::ERLY);
            earlyCars.enqueue(currentCar, -currentCar->getPT());
        }
        else if (currentCar->getVT() > currentCar->getPT())
        {
            currentCar->setStatus(car::LATE);
            lateCars.enqueue(currentCar);
        }
        else
        {
            currentCar->setStatus(car::REDY);
            readyCars.enqueue(currentCar);
            onTimeCarsThisTimestep++;
        }
    }
}

void Center::MoveEarlyToReady()
{
    car* currentCar = nullptr;
    int priority = 0;

    // Cars whose appointment time has arrived can enter the ready queue.
    while (earlyCars.peek(currentCar, priority) && currentCar != nullptr &&
           currentCar->getPT() <= timestep)
    {
        earlyCars.dequeue(currentCar, priority);
        currentCar->setStatus(car::REDY);
        readyCars.enqueue(currentCar);
    }

    // If no on-time car arrived and REDY is empty, allow up to three early cars through.
    if (readyCars.isEmpty() && onTimeCarsThisTimestep == 0)
    {
        for (int i = 0; i < 3; i++)
        {
            if (!earlyCars.dequeue(currentCar, priority))
                break;

            currentCar->setStatus(car::REDY);
            readyCars.enqueue(currentCar);
        }
    }
}

// Phase-2 cancellation: uses Pcancel and may select any late car.
void Center::HandleLateCancellation()
{
    if (rand() % 100 >= Pcancel)
        return;

    car* cancelledCar = nullptr;

    if (lateCars.RemoveRandomCar(cancelledCar))
        CancelCar(cancelledCar);
}

// Cancellation after diagnosis (feature 6): a car that just finished diagnosis cancels with
// probability Pcancel. Returns true if it cancelled, so the caller stops handling the car.
bool Center::CancelAfterDiagnosis(car* currentCar)
{
    if (rand() % 100 >= Pcancel)
        return false;

    CancelCar(currentCar);
    return true;
}

// A late car must wait for 3 on-time cars to enter REDY before it moves to REDY, and at most
// 2 late cars move per timestep. onTimeCarsSinceLateRelease counts the on-time cars that
// arrived while late cars were waiting; every late car that moves uses up 3 of them.
void Center::MoveLateToReady()
{
    const int ON_TIME_CARS_TO_WAIT_FOR = 3;
    const int MAX_LATE_PER_TIMESTEP = 2;

    if (lateCars.isEmpty())
    {
        onTimeCarsSinceLateRelease = 0;   // nobody is waiting, so nothing is counted
        return;
    }

    onTimeCarsSinceLateRelease += onTimeCarsThisTimestep;

    int movedCars = 0;
    car* currentCar = nullptr;

    while (movedCars < MAX_LATE_PER_TIMESTEP && !lateCars.isEmpty() &&
           onTimeCarsSinceLateRelease >= ON_TIME_CARS_TO_WAIT_FOR)
    {
        lateCars.dequeue(currentCar);
        currentCar->setStatus(car::REDY);
        readyCars.enqueue(currentCar);

        onTimeCarsSinceLateRelease -= ON_TIME_CARS_TO_WAIT_FOR;
        movedCars++;
    }

    if (lateCars.isEmpty())
        onTimeCarsSinceLateRelease = 0;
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
