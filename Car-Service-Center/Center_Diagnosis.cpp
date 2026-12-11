// Center_Diagnosis.cpp - diagnosis stage (features 9 and 10).   Owner: Sama Tarik
//
// FinishDiagnosis      : takes the cars whose diagnosis has ended out of DIAG, frees their
//                        bay, gives each car its service list and SS / FS type, then either
//                        cancels it (Salma's CancelAfterDiagnosis) or routes it.
// GenerateServices     : builds the random service list and the SS / FS type of one car.
// MoveToNextWaitList   : puts a car in the waiting list of its next service (SS / FS rules).
//                        Also called by Amina's FinishService after every finished service.
#include <cstdlib>
#include "Center.h"

// ------------------------------------------------------------------ feature 9
// While the first car of DIAG has finished its diagnosis:
//   1) take it out of DIAG, release its diagnosis bay and put the bay back in the free list,
//   2) generate its services and its SS / FS type,
//   3) ask CancelAfterDiagnosis whether it cancels (it cannot afford the services),
//   4) if it did not cancel, send it to the waiting list of its next service.
// DIAG is a priority queue with priority -(end of diagnosis), so the car that finishes
// first is always at the front. The front car has finished when its end time <= timestep,
// i.e. when its priority >= -timestep. If it has not finished, no other car has either.
void Center::FinishDiagnosis()
{
    while (!diagnosisCars.isEmpty())
    {
        car* currentCar = nullptr;
        int completionPriority = 0;

        diagnosisCars.peek(currentCar, completionPriority);

        if (completionPriority < -timestep)
            break;   // the front car is still being diagnosed

        diagnosisCars.dequeue(currentCar, completionPriority);

        // Free the diagnosis bay (it adds its busy time itself) and make it available again.
        DiagBay* bay = currentCar->getDiagBay();
        bay->releaseCar(timestep);
        currentCar->setDiagBay(nullptr);
        freeDiagnosisBays.enqueue(bay);

        // The diagnosis tells what the car needs. This is done BEFORE the cancellation
        // check: a car that cancels because it cannot afford the services has already been
        // diagnosed, so it has its services and its type.
        GenerateServices(currentCar);

        // Cancellation right after diagnosis (feature 6) is decided by Salma's function.
        if (!CancelAfterDiagnosis(currentCar))
            MoveToNextWaitList(currentCar);
    }
}

// ------------------------------------------------------------------ feature 9
// Gives the car a random list of services and a random sequence type.
// The project text does not fix the ranges, so we keep the Phase 1 ones:
//   - number of services : 1 to 3
//   - type of a service  : mechanical, electrical or wash (equal chance)
//   - duration           : 1 to 8 timesteps
//   - sequence type      : SS or FS (equal chance)
// Every service is created with new inside car::addService. The car owns its services:
// a finished service is deleted by FinishService (Amina), and the services that are left
// when the program ends (for example a cancelled car) are deleted by the car's destructor.
void Center::GenerateServices(car* currentCar)
{
    if (currentCar == nullptr)
        return;

    if (Pcombo > 0 && !ownedMechBays.isEmpty() && !ownedElecBays.isEmpty() &&
        (rand() % 100) < Pcombo)
    {
        int duration = comboMinDur + rand() % (comboMaxDur - comboMinDur + 1);
        currentCar->setCombo(duration);
        return;
    }

    const int MIN_SERVICES = 1;
    const int MAX_SERVICES = 3;
    const int MIN_DURATION = 1;
    const int MAX_DURATION = 8;

    int serviceCount = MIN_SERVICES + rand() % (MAX_SERVICES - MIN_SERVICES + 1);

    for (int i = 0; i < serviceCount; i++)
    {
        // 0 = MECHANICAL, 1 = ELECTRICAL, 2 = WASH (the order of Service::ServiceType)
        Service::ServiceType type = static_cast<Service::ServiceType>(rand() % 3);
        int duration = MIN_DURATION + rand() % (MAX_DURATION - MIN_DURATION + 1);

        currentCar->addService(type, duration);
    }

    if (rand() % 2 == 0)
        currentCar->setSequenceType(car::SS);
    else
        currentCar->setSequenceType(car::FS);
}

// ------------------------------------------------------------------ feature 10
// Puts the car at the back of the waiting list of the service it will do next.
//   SS (strict sequence)  : the services must be done in their order, so the car goes to the
//                           list of the type of its FIRST service.
//   FS (flexible sequence): the order does not matter. For each type the car still needs,
//                           we look at the total next-service time of the cars already
//                           waiting in that list (WAIT_List::GetTotalServiceTime). That total
//                           is roughly how long the car would wait there, so it joins the
//                           list with the SMALLEST total. Then moveServiceToFront makes the
//                           service of that type its next one, so the service at the front of
//                           the car's list is always the one it is waiting for.
//   Tie rule (FS): on equal totals the first type in the order mechanical, electrical, wash
//                  wins (we only replace the best type when a total is strictly smaller).
// This works for a car with 1 to 3 services left, so Amina's FinishService calls it again
// after every finished service.
void Center::MoveToNextWaitList(car* currentCar)
{
    if (currentCar == nullptr)
        return;

    currentCar->setStatus(car::WAIT);

    if (currentCar->isCombo())
    {
        if (currentCar->isVIP())
            vipWaitingCombo.enqueue(currentCar, currentCar->getVIPPriority());
        else
            waitingCombo.enqueue(currentCar);
        return;
    }

    Service* nextService = nullptr;
    if (!currentCar->getNextService(nextService) || nextService == nullptr)
    {
        // No service left: nothing to wait for. This should not happen (FinishService
        // finishes such a car itself), but it protects the program from a lost car.
        FinishCar(currentCar);
        return;
    }

    Service::ServiceType chosenType = nextService->getType();   // the SS choice

    if (currentCar->getSequenceType() == car::FS)
    {
        bool found = false;
        int smallestTotal = 0;

        // Mechanical
        if (currentCar->hasServiceOfType(Service::MECHANICAL))
        {
            int total = waitingMechanical.GetTotalServiceTime();
            if (currentCar->isVIP())
                total += vipWaitingMechanical.GetTotalServiceTime();
            if (!found || total < smallestTotal)
            {
                found = true;
                smallestTotal = total;
                chosenType = Service::MECHANICAL;
            }
        }

        // Electrical
        if (currentCar->hasServiceOfType(Service::ELECTRICAL))
        {
            int total = waitingElectrical.GetTotalServiceTime();
            if (currentCar->isVIP())
                total += vipWaitingElectrical.GetTotalServiceTime();
            if (!found || total < smallestTotal)
            {
                found = true;
                smallestTotal = total;
                chosenType = Service::ELECTRICAL;
            }
        }

        // Wash
        if (currentCar->hasServiceOfType(Service::WASH))
        {
            int total = waitingWash.GetTotalServiceTime();
            if (currentCar->isVIP())
                total += vipWaitingWash.GetTotalServiceTime();
            if (!found || total < smallestTotal)
            {
                found = true;
                smallestTotal = total;
                chosenType = Service::WASH;
            }
        }

        // The chosen service becomes the car's next one (the others keep their order).
        currentCar->moveServiceToFront(chosenType);
    }

    if (currentCar->isVIP())
    {
        int vipPriority = currentCar->getVIPPriority();
        if (chosenType == Service::MECHANICAL)
            vipWaitingMechanical.enqueue(currentCar, vipPriority);
        else if (chosenType == Service::ELECTRICAL)
            vipWaitingElectrical.enqueue(currentCar, vipPriority);
        else
            vipWaitingWash.enqueue(currentCar, vipPriority);
        return;
    }

    // The car joins the back of the list of the chosen type (first come, first served).
    if (chosenType == Service::MECHANICAL)
        waitingMechanical.enqueue(currentCar);
    else if (chosenType == Service::ELECTRICAL)
        waitingElectrical.enqueue(currentCar);
    else
        waitingWash.enqueue(currentCar);
}
