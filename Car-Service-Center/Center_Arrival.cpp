#include <cstdlib>
#include "Center.h"

bool Center::ClassifyArrivedCars()
{
    bool onTimeCarArrived = false;
    car* currentCar = nullptr;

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
            onTimeCarsSinceLateRelease++;
            onTimeCarArrived = true;
        }
    }

    return onTimeCarArrived;
}

void Center::MoveEarlyCarsToReady(bool onTimeCarArrived)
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
    if (readyCars.isEmpty() && !onTimeCarArrived)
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

void Center::HandleEarlyRescheduling()
{
    if (earlyCars.isEmpty())
        return;

    if (rand() % 100 >= Presc)
        return;

    car* currentCar = nullptr;
    if (!earlyCars.RemoveRandomCar(currentCar) || currentCar == nullptr)
        return;

    int newPT = currentCar->getPT() + 1 + rand() % 10;
    int newVT = timestep + 1 + rand() % 10;

    currentCar->reschedule(newPT, newVT);
    currentCar->setStatus(car::IDLE);
    idleCars.InsertCar(currentCar);
}