// Center_Service.cpp - service stage (features 11 and 12).   Owner: Amina Amgad
//
// AssignWaitingToBays : gives waiting cars to free mechanical, electrical and wash bays,
//                       first come first served, with the wash bay capacity rule.
// FinishService       : takes the cars whose current service has ended out of InServ,
//                       frees their bay, adds the service time and sends them to FNSH or to
//                       the waiting list of their next service (Sama's MoveToNextWaitList).
// ReleaseServiceBay   : frees the bay a car is using and puts it back in its free list.
#include "Center.h"

// ------------------------------------------------------------------ feature 11
// Three blocks, one per bay type. No random choice anywhere:
//   - the bay is always the FIRST bay of the free list,
//   - the car is always the FIRST car of the waiting list (first come, first served).
// A car in service is put in InServ with priority -(timestep + duration of its next
// service). InServ serves the largest priority first, so the car that finishes first is
// at the front, and FinishService only has to look at the front car.
// Mechanical and electrical bays take one car, so the bay leaves the free list at once.
// A wash bay takes up to WB_Cap cars: it stays in the free list while it still has room,
// and leaves the free list only when it becomes full.
void Center::AssignWaitingToBays()
{
    car* currentCar = nullptr;
    int vipPriority = 0;

    // ---- VIP COMBO (requires both MB and EB; never reserves a single bay)
    while (!freeMechanicalBays.isEmpty() && !freeElectricalBays.isEmpty() &&
           !vipWaitingCombo.isEmpty())
    {
        MechBay* mechBay = nullptr;
        ElecBay* elecBay = nullptr;
        freeMechanicalBays.dequeue(mechBay);
        freeElectricalBays.dequeue(elecBay);
        vipWaitingCombo.dequeue(currentCar, vipPriority);

        mechBay->assignCar(currentCar, timestep);
        elecBay->assignCar(currentCar, timestep);
        currentCar->setMechBay(mechBay);
        currentCar->setElecBay(elecBay);

        int duration = currentCar->getComboDuration();
        currentCar->setStatus(car::SERV);
        inServiceCars.enqueue(currentCar, -(timestep + duration));
    }

    // ---- VIP unit queues (served before normal cars)
    while (!freeMechanicalBays.isEmpty() && !vipWaitingMechanical.isEmpty())
    {
        MechBay* bay = nullptr;
        freeMechanicalBays.dequeue(bay);
        vipWaitingMechanical.dequeue(currentCar, vipPriority);

        bay->assignCar(currentCar, timestep);
        currentCar->setMechBay(bay);

        int duration = currentCar->getNextServiceDuration();
        currentCar->setStatus(car::SERV);
        inServiceCars.enqueue(currentCar, -(timestep + duration));
    }

    while (!freeElectricalBays.isEmpty() && !vipWaitingElectrical.isEmpty())
    {
        ElecBay* bay = nullptr;
        freeElectricalBays.dequeue(bay);
        vipWaitingElectrical.dequeue(currentCar, vipPriority);

        bay->assignCar(currentCar, timestep);
        currentCar->setElecBay(bay);

        int duration = currentCar->getNextServiceDuration();
        currentCar->setStatus(car::SERV);
        inServiceCars.enqueue(currentCar, -(timestep + duration));
    }

    while (!freeWashBays.isEmpty() && !vipWaitingWash.isEmpty())
    {
        WashBay* bay = nullptr;
        freeWashBays.peek(bay);
        vipWaitingWash.dequeue(currentCar, vipPriority);

        bay->assignCar(currentCar, timestep);
        currentCar->setWashBay(bay);

        int duration = currentCar->getNextServiceDuration();
        currentCar->setStatus(car::SERV);
        inServiceCars.enqueue(currentCar, -(timestep + duration));

        if (bay->isFull())
        {
            WashBay* fullBay = nullptr;
            freeWashBays.dequeue(fullBay);
        }
    }

    // ---- Normal COMBO (strict FCFS; requires both MB and EB together)
    while (!freeMechanicalBays.isEmpty() && !freeElectricalBays.isEmpty() &&
           !waitingCombo.isEmpty())
    {
        MechBay* mechBay = nullptr;
        ElecBay* elecBay = nullptr;
        freeMechanicalBays.dequeue(mechBay);
        freeElectricalBays.dequeue(elecBay);
        waitingCombo.dequeue(currentCar);

        mechBay->assignCar(currentCar, timestep);
        elecBay->assignCar(currentCar, timestep);
        currentCar->setMechBay(mechBay);
        currentCar->setElecBay(elecBay);

        int duration = currentCar->getComboDuration();
        currentCar->setStatus(car::SERV);
        inServiceCars.enqueue(currentCar, -(timestep + duration));
    }

    // ---- Mechanical bays
    while (!freeMechanicalBays.isEmpty() && !waitingMechanical.isEmpty())
    {
        MechBay* bay = nullptr;
        freeMechanicalBays.dequeue(bay);          // first free bay
        waitingMechanical.dequeue(currentCar);    // first waiting car (FCFS)

        bay->assignCar(currentCar, timestep);     // the bay starts counting its busy time
        currentCar->setMechBay(bay);

        int duration = currentCar->getNextServiceDuration();
        currentCar->setStatus(car::SERV);
        inServiceCars.enqueue(currentCar, -(timestep + duration));
    }

    // ---- Electrical bays (same steps as the mechanical ones)
    while (!freeElectricalBays.isEmpty() && !waitingElectrical.isEmpty())
    {
        ElecBay* bay = nullptr;
        freeElectricalBays.dequeue(bay);
        waitingElectrical.dequeue(currentCar);

        bay->assignCar(currentCar, timestep);
        currentCar->setElecBay(bay);

        int duration = currentCar->getNextServiceDuration();
        currentCar->setStatus(car::SERV);
        inServiceCars.enqueue(currentCar, -(timestep + duration));
    }

    // ---- Wash bays
    while (!freeWashBays.isEmpty() && !waitingWash.isEmpty())
    {
        WashBay* bay = nullptr;
        freeWashBays.peek(bay);                   // look at the first free wash bay, keep it
        waitingWash.dequeue(currentCar);

        bay->assignCar(currentCar, timestep);
        currentCar->setWashBay(bay);

        // Every car in a wash bay has its own finish time (its own priority in InServ).
        int duration = currentCar->getNextServiceDuration();
        currentCar->setStatus(car::SERV);
        inServiceCars.enqueue(currentCar, -(timestep + duration));

        // The bay leaves the free list only when it is full. It is at the front of the
        // list, because we just peeked it, so a dequeue removes exactly this bay.
        if (bay->isFull())
        {
            WashBay* fullBay = nullptr;
            freeWashBays.dequeue(fullBay);
        }
    }
}

// ------------------------------------------------------------------ feature 12
// While the first car of InServ has finished its current service
// (its end time <= timestep, i.e. its priority >= -timestep):
//   1) take it out of InServ,
//   2) remove the finished service from the car's list and read its duration,
//   3) free the bay (the bay adds its busy time) and put it back in its free list,
//   4) add the duration to the car's service time TS, then delete the service object,
//   5) if the car has no service left it is finished (FNSH), otherwise it goes to the
//      waiting list of its next service with Sama's MoveToNextWaitList.
// The service time is added HERE because this is the moment the service is really done;
// the waiting time is not tracked, it is derived at the end: TW = FT - VT - TS.
// The service object is deleted HERE because it was created with new at diagnosis and,
// once removed from the car's list, nothing else points to it (otherwise it would leak).
void Center::FinishService()
{
    while (!inServiceCars.isEmpty())
    {
        car* currentCar = nullptr;
        int completionPriority = 0;

        inServiceCars.peek(currentCar, completionPriority);

        if (completionPriority < -timestep)
            break;   // the front car has not finished, so no other car has

        inServiceCars.dequeue(currentCar, completionPriority);

        // The finished service is the car's next service (the one it was waiting for).
        Service* finishedService = nullptr;
        int duration = 0;
        if (currentCar->isCombo())
            duration = currentCar->getComboDuration();
        else if (currentCar->removeNextService(finishedService) && finishedService != nullptr)
            duration = finishedService->getDuration();   // read it before deleting

        ReleaseServiceBay(currentCar);

        currentCar->addServiceTime(duration);
        delete finishedService;   // delete of nullptr is safe

        Service* nextService = nullptr;
        if (!currentCar->getNextService(nextService))
            FinishCar(currentCar);             // no service left: the car is finished
        else
            MoveToNextWaitList(currentCar);    // wait for the next service
    }
}

// Frees the bay the car is using and makes it available again.
//   Mechanical / electrical: the bay held only this car, so it goes back to the free list.
//   Wash: only THIS car leaves the bay (the others stay inside). If the bay was full it was
//   not in the free list, so now that it has room again it goes back. If it was not full it
//   is still in the free list, and adding it again would put it there twice.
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

        if (wasFull)
            freeWashBays.enqueue(bay);
    }
}
