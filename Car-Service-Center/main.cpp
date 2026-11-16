#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include "Car.h"
#include "Center.h"
#include "UI.h"

using namespace std;

void MoveToRandomWaitList(Center& center, car* currentCar)
{
    if (currentCar == nullptr)
        return;

    currentCar->setStatus(car::WAIT);

    int choice = rand() % 3;

    if (choice == 0)
        center.getWAITMU().enqueue(currentCar);
    else if (choice == 1)
        center.getWAITEU().enqueue(currentCar);
    else
        center.getWAITWU().enqueue(currentCar);
}

bool RemoveOneWaitingCar(Center& center, car*& removedCar)
{
    int start = rand() % 3;

    for (int i = 0; i < 3; i++)
    {
        int choice = (start + i) % 3;

        if (choice == 0 && !center.getWAITMU().isEmpty())
            return center.getWAITMU().dequeue(removedCar);

        if (choice == 1 && !center.getWAITEU().isEmpty())
            return center.getWAITEU().dequeue(removedCar);

        if (choice == 2 && !center.getWAITWU().isEmpty())
            return center.getWAITWU().dequeue(removedCar);
    }

    return false;
}

bool AssignOneWaitingCar(Center& center, int timestep)
{
    // Choose a bay type first. If no bay of that type is free, no WAIT car is removed.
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
        if (!center.getFreeMUBays().peek(mechanicalBay) || mechanicalBay == nullptr)
            return false;
    }
    else if (bayType == 1)
    {
        if (!center.getFreeEUBays().peek(electricalBay) || electricalBay == nullptr)
            return false;
    }
    else
    {
        if (!center.getFreeWUBays().peek(washBay) ||
            washBay == nullptr || !washBay->isAvailable())
            return false;
    }

    car* currentCar = nullptr;

    if (!RemoveOneWaitingCar(center, currentCar) || currentCar == nullptr)
        return false;

    if (bayType == 0)
    {
        center.getFreeMUBays().dequeue(mechanicalBay);
        mechanicalBay->assignCar(currentCar);
        currentCar->setMechBay(mechanicalBay);
    }
    else if (bayType == 1)
    {
        center.getFreeEUBays().dequeue(electricalBay);
        electricalBay->assignCar(currentCar);
        currentCar->setElecBay(electricalBay);
    }
    else
    {
        if (!washBay->assignCar(currentCar))
        {
            MoveToRandomWaitList(center, currentCar);
            return false;
        }

        currentCar->setWashBay(washBay);

        // A wash bay remains in the available list until it reaches capacity.
        if (washBay->isFull())
        {
            WashBay* fullBay = nullptr;
            center.getFreeWUBays().dequeue(fullBay);
        }
    }

    currentCar->setStatus(car::SERV);
    center.getInService().enqueue(currentCar, -(timestep + 4));
    return true;
}

void ReleaseServiceBay(Center& center, car* currentCar)
{
    if (currentCar->getMechBay() != nullptr)
    {
        MechBay* bay = currentCar->getMechBay();
        bay->releaseCar();
        currentCar->setMechBay(nullptr);
        center.getFreeMUBays().enqueue(bay);
    }

    if (currentCar->getElecBay() != nullptr)
    {
        ElecBay* bay = currentCar->getElecBay();
        bay->releaseCar();
        currentCar->setElecBay(nullptr);
        center.getFreeEUBays().enqueue(bay);
    }

    if (currentCar->getWashBay() != nullptr)
    {
        WashBay* bay = currentCar->getWashBay();
        bool wasFull = bay->isFull();
        bay->releaseCar(currentCar);
        currentCar->setWashBay(nullptr);

        // A formerly full wash bay becomes available again after a car leaves.
        if (wasFull)
            center.getFreeWUBays().enqueue(bay);
    }
}

int main()
{
    const int CAR_COUNT = 1000;
    srand(static_cast<unsigned int>(time(nullptr)));

    Center center;
    UI ui;
    car* cars[CAR_COUNT];

    DiagBay diagnosisBays[5] = {
        DiagBay(1), DiagBay(2), DiagBay(3), DiagBay(4), DiagBay(5)
    };

    MechBay mechanicalBays[6] = {
        MechBay(1), MechBay(2), MechBay(3),
        MechBay(4), MechBay(5), MechBay(6)
    };

    ElecBay electricalBays[4] = {
        ElecBay(1), ElecBay(2), ElecBay(3), ElecBay(4)
    };

    WashBay washBays[3] = {
        WashBay(1), WashBay(2), WashBay(3)
    };

    for (int i = 0; i < 5; i++)
        center.getFreeDUBays().enqueue(&diagnosisBays[i]);

    for (int i = 0; i < 6; i++)
        center.getFreeMUBays().enqueue(&mechanicalBays[i]);

    for (int i = 0; i < 4; i++)
        center.getFreeEUBays().enqueue(&electricalBays[i]);

    for (int i = 0; i < 3; i++)
        center.getFreeWUBays().enqueue(&washBays[i]);

    // Generate at least 1000 cars and initially place every car in IDLE.
    for (int i = 0; i < CAR_COUNT; i++)
    {
        int vt = 1 + rand() % 1000;
        int pt = 1 + rand() % 1000;
        int dd = 1 + rand() % 10;

        cars[i] = new car(i + 1, pt, vt, dd);
        cars[i]->setStatus(car::IDLE);

        int numberOfServices = 1 + rand() % 3;

        for (int j = 0; j < numberOfServices; j++)
        {
            Service::ServiceType serviceType =
                static_cast<Service::ServiceType>(rand() % 3);

            int duration = 1 + rand() % 8;
            cars[i]->addService(serviceType, duration);
        }

        center.getIDLE().InsertCar(cars[i]);
    }

    int timestep = 0;
    int terminalCars = 0;
    bool pauseEachTimestep = true;

    while (terminalCars < CAR_COUNT)
    {
        timestep++;

        // 2.1: Take up to 50 cars from IDLE and distribute them randomly.
        for (int i = 0; i < 50; i++)
        {
            car* currentCar = nullptr;

            if (!center.getIDLE().dequeue(currentCar) || currentCar == nullptr)
                break;

            int destination = rand() % 3;

            if (destination == 0)
            {
                currentCar->setStatus(car::LATE);
                center.getLATE().enqueue(currentCar);
            }
            else if (destination == 1)
            {
                currentCar->setStatus(car::ERLY);
                center.getERLY().enqueue(currentCar, -currentCar->getPT());
            }
            else
            {
                currentCar->setStatus(car::REDY);
                center.getREDY().enqueue(currentCar);
            }
        }

        // 2.2: Move up to the top six ERLY cars to REDY.
        for (int i = 0; i < 6; i++)
        {
            car* currentCar = nullptr;
            int priority = 0;

            if (!center.getERLY().dequeue(currentCar, priority))
                break;

            if (currentCar != nullptr)
            {
                currentCar->setStatus(car::REDY);
                center.getREDY().enqueue(currentCar);
            }
        }

        // 2.3: With probability 10%, cancel a random non-front LATE car.
        if (rand() % 100 < 10)
        {
            car* cancelledCar = nullptr;

            if (center.getLATE().RemoveRandomNonTopCar(cancelledCar) &&
                cancelledCar != nullptr)
            {
                cancelledCar->setStatus(car::CNCL);
                cancelledCar->setEndTime(timestep);
                center.getCancelled().push(cancelledCar);
                terminalCars++;
            }
        }

        // 2.4: Move up to the top six LATE cars to REDY.
        for (int i = 0; i < 6; i++)
        {
            car* currentCar = nullptr;

            if (!center.getLATE().dequeue(currentCar))
                break;

            if (currentCar != nullptr)
            {
                currentCar->setStatus(car::REDY);
                center.getREDY().enqueue(currentCar);
            }
        }

        // 2.5 and 2.6: Assign REDY cars to every available diagnosis bay.
        while (!center.getFreeDUBays().isEmpty() &&
               !center.getREDY().isEmpty())
        {
            DiagBay* bay = nullptr;
            car* currentCar = nullptr;

            if (!center.getFreeDUBays().dequeue(bay) || bay == nullptr)
                break;

            if (!center.getREDY().dequeue(currentCar) || currentCar == nullptr)
            {
                center.getFreeDUBays().enqueue(bay);
                break;
            }

            bay->assignCar(currentCar);
            currentCar->setDiagBay(bay);
            currentCar->setStatus(car::DIAG);

            // Negative priority makes the earliest completion time come first.
            center.getDIAG().enqueue(currentCar, -(timestep + 3));
        }

        // 2.7: Move all cars whose three diagnosis timesteps have elapsed.
        while (!center.getDIAG().isEmpty())
        {
            car* currentCar = nullptr;
            int completionPriority = 0;

            if (!center.getDIAG().peek(currentCar, completionPriority) ||
                completionPriority < -timestep)
                break;

            center.getDIAG().dequeue(currentCar, completionPriority);

            if (currentCar == nullptr)
                continue;

            DiagBay* bay = currentCar->getDiagBay();

            if (bay != nullptr)
            {
                bay->releaseCar();
                currentCar->setDiagBay(nullptr);
                center.getFreeDUBays().enqueue(bay);
            }

            if (rand() % 100 < 20)
            {
                currentCar->setStatus(car::CNCL);
                currentCar->setEndTime(timestep);
                center.getCancelled().push(currentCar);
                terminalCars++;
            }
            else
            {
                MoveToRandomWaitList(center, currentCar);
            }
        }

        // 2.8: Try to assign up to six WAIT cars to randomly selected bay types.
        // If the selected bay type has no free bay, leave the car in WAIT.
        for (int i = 0; i < 6; i++)
        {
            // If the randomly selected bay type is unavailable, no WAIT car is removed.
            AssignOneWaitingCar(center, timestep);
        }

        // 2.9 and 2.10: Complete service after four timesteps.
        while (!center.getInService().isEmpty())
        {
            car* currentCar = nullptr;
            int completionPriority = 0;

            if (!center.getInService().peek(currentCar, completionPriority) ||
                completionPriority < -timestep)
                break;

            center.getInService().dequeue(currentCar, completionPriority);

            if (currentCar == nullptr)
                continue;

            ReleaseServiceBay(center, currentCar);

            if (rand() % 100 < 40)
            {
                currentCar->setStatus(car::FNSH);
                currentCar->setEndTime(timestep);
                center.getFinished().push(currentCar);
                terminalCars++;
            }
            else
            {
                MoveToRandomWaitList(center, currentCar);
            }
        }

        // Print each timestep only while stepping manually.
        if (pauseEachTimestep)
        {
            ui.PrintTimestep(
                center.getIDLE(),
                center.getERLY(),
                center.getLATE(),
                center.getREDY(),
                center.getFreeDUBays(),
                center.getDIAG(),
                center.getWAITMU(),
                center.getWAITEU(),
                center.getWAITWU(),
                center.getFreeMUBays(),
                center.getFreeEUBays(),
                center.getFreeWUBays(),
                center.getInService(),
                center.getCancelled(),
                center.getFinished(),
                timestep);
        }

        if (pauseEachTimestep)
        {
            cout << "\nPress Enter for the next timestep, or type 'q' to run to the end: ";

            string command;
            getline(cin, command);

            if (command == "q" || command == "Q")
            {
                pauseEachTimestep = false;
                cout << "Running continuously until the simulation finishes...\n";
            }
        }
    }

    ui.PrintSimulationEnd(center, timestep, CAR_COUNT);

    for (int i = 0; i < CAR_COUNT; i++)
        delete cars[i];

    return 0;
}
