// Center_Arrival.cpp - arrival stage (features 3, 4, 5, 6 and 8).   Owner: Salma Alaa
//
// Moves cars out of IDLE into ERLY / LATE / REDY, releases early and late cars into REDY,
// cancels late cars and cars that just finished diagnosis, and gives REDY cars to the free
// diagnosis bays. Simulate calls these functions in this order every timestep:
// MoveArrivedCars, MoveEarlyToReady, HandleLateCancellation, (rescheduling),
// MoveLateToReady, AssignReadyToDiagnosis. CancelAfterDiagnosis is called by FinishDiagnosis.
#include <cstdlib>
#include "Center.h"

void Center::AddCarToReady(car* currentCar)
{
    currentCar->setStatus(car::REDY);
    if (currentCar->isVIP())
        vipReadyCars.enqueue(currentCar, timestep);
    else
        readyCars.enqueue(currentCar);
}

// ------------------------------------------------------------------ feature 3
// Moves every car whose arrival time VT has come out of IDLE:
//   VT < PT -> ERLY  (early: waits for its appointment time)
//   VT > PT -> LATE  (late: waits for on-time cars, see MoveLateToReady)
//   VT = PT -> REDY  (on time: counted in onTimeCarsThisTimestep)
// IDLE is sorted by VT, so we stop at the first car that has not arrived yet.
// The condition is VT <= timestep (not ==) as a safety net: a car whose VT is already in
// the past (for example a rescheduled car) is still taken out instead of blocking IDLE.
void Center::MoveArrivedCars()
{
    car* currentCar = nullptr;

    // The counter belongs to this timestep only, so it starts from zero each time.
    // MoveEarlyToReady and MoveLateToReady read it later in the same timestep.
    onTimeCarsThisTimestep = 0;

    while (idleCars.peek(currentCar) && currentCar != nullptr &&
           currentCar->getVT() <= timestep)
    {
        idleCars.dequeue(currentCar);

        if (currentCar->isRemoteRequest())
        {
            currentCar->setStatus(car::RMOT);
            remoteCars.enqueue(currentCar);
        }
        else if (currentCar->getVT() < currentCar->getPT())
        {
            // Priority -PT: the priority queue serves the largest priority first,
            // so the smallest PT (the nearest appointment) is at the front.
            currentCar->setStatus(car::ERLY);
            earlyCars.enqueue(currentCar, -currentCar->getPT());
        }
        else if (currentCar->getVT() > currentCar->getPT())
        {
            // Late cars are kept in arrival order (a plain FIFO queue).
            currentCar->setStatus(car::LATE);
            lateCars.enqueue(currentCar);
        }
        else
        {
            AddCarToReady(currentCar);
            onTimeCarsThisTimestep++;
        }
    }
}

// ------------------------------------------------------------------ feature 4
// 1) An early car enters REDY when its appointment time PT is reached.
// 2) Exception: if REDY is still empty and no on-time car arrived this timestep, up to 3
//    early cars (smallest PT first) enter REDY so the diagnosis bays do not stay idle.
// The exception is tested AFTER step 1 on purpose: if some early cars were released at
// their PT, REDY is no longer empty and the exception must not move extra cars.
// Decision: early cars released here are NOT counted as on-time cars for the late-car rule
// (they arrived early, not on time), so onTimeCarsThisTimestep is not changed here.
void Center::MoveEarlyToReady()
{
    const int MAX_EARLY_IN_EXCEPTION = 3;

    car* currentCar = nullptr;
    int priority = 0;

    // Step 1: cars whose appointment time has come (PT <= timestep).
    while (earlyCars.peek(currentCar, priority) && currentCar != nullptr &&
           currentCar->getPT() <= timestep)
    {
        earlyCars.dequeue(currentCar, priority);
        AddCarToReady(currentCar);
    }

    // Step 2: the exception, only when REDY is empty and nobody arrived on time.
    if (readyCars.isEmpty() && vipReadyCars.isEmpty() &&
        onTimeCarsThisTimestep == 0)
    {
        for (int i = 0; i < MAX_EARLY_IN_EXCEPTION; i++)
        {
            if (!earlyCars.dequeue(currentCar, priority))
                break;   // ERLY became empty

            AddCarToReady(currentCar);
        }
    }
}

// ------------------------------------------------------------------ feature 6 (part 1)
// Each timestep, with probability Pcancel, one random late car cancels.
// Any late car can be chosen, the first one included (LATE_List::RemoveRandomCar picks a
// uniform index from 0 to Count-1); Phase 1 skipped the first car, Phase 2 does not.
// Decision on the roll: rand() % 100 gives 0..99 and the car cancels when the number is
// < Pcancel. So the chance is exactly Pcancel %: Pcancel = 0 never cancels and
// Pcancel = 100 always cancels. The project text says "0 to 100 compared with <=", which
// would give a 1/101 chance of cancelling even when Pcancel = 0; we keep the exact version
// because a probability of 0 should mean "never".
void Center::HandleLateCancellation()
{
    if (lateCars.isEmpty())
        return;

    if (rand() % 100 >= Pcancel)
        return;   // no cancellation this timestep

    car* cancelledCar = nullptr;

    if (lateCars.RemoveRandomCar(cancelledCar) && cancelledCar != nullptr)
        CancelCar(cancelledCar);   // sets CNCL, the end time and the terminal counter
}

// ------------------------------------------------------------------ feature 6 (part 2)
// Called by FinishDiagnosis (Sama) for a car that just finished diagnosis.
// Same roll as above: the car cancels with probability Pcancel (it cannot afford the
// services). Returns true if it cancelled, so the caller stops routing it to a waiting list.
bool Center::CancelAfterDiagnosis(car* currentCar)
{
    if (currentCar == nullptr)
        return false;

    if (rand() % 100 >= Pcancel)
        return false;   // the car stays and goes on to its services

    CancelCar(currentCar);
    return true;
}

// ------------------------------------------------------------------ feature 5
// A late car must wait until 3 on-time cars have entered REDY, and at most 2 late cars
// move to REDY in one timestep.
// onTimeCarsSinceLateRelease is a "credit": every on-time car that arrives while late cars
// are waiting adds 1, every late car that moves uses 3. Unused credit carries over to the
// next timestep (for example 4 on-time cars move one late car and leave 1 for later).
// Decisions:
//   - On-time cars of the SAME timestep as the late car count (this stage runs after
//     MoveArrivedCars, so they are already in onTimeCarsThisTimestep).
//   - Early cars released at their PT do not count (see MoveEarlyToReady).
//   - When LATE is empty the credit is reset to 0: on-time cars that came while nobody was
//     waiting must not let a future late car skip its wait.
// Deadlock fix: if IDLE and ERLY are both empty, no on-time car can ever arrive again
// (every car still to come is already late, in REDY or further). Waiting for 3 on-time
// cars would then last forever when Pcancel is 0, and the simulation would never end. In
// that case the late cars stop waiting and move, still at most 2 per timestep.
// (ERLY is checked too because a rescheduled early car goes back to IDLE and may come back
// on time.)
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

    bool noOnTimeCarCanArrive = idleCars.isEmpty() && earlyCars.isEmpty();

    int movedCars = 0;
    car* currentCar = nullptr;

    while (movedCars < MAX_LATE_PER_TIMESTEP && !lateCars.isEmpty())
    {
        bool hasEnoughOnTimeCars = onTimeCarsSinceLateRelease >= ON_TIME_CARS_TO_WAIT_FOR;

        if (!hasEnoughOnTimeCars && !noOnTimeCarCanArrive)
            break;   // the front late car keeps waiting

        lateCars.dequeue(currentCar);
        AddCarToReady(currentCar);

        // Use the credit only if the car really waited for it, so it never goes negative.
        if (hasEnoughOnTimeCars)
            onTimeCarsSinceLateRelease -= ON_TIME_CARS_TO_WAIT_FOR;

        movedCars++;
    }

    if (lateCars.isEmpty())
        onTimeCarsSinceLateRelease = 0;
}

// ------------------------------------------------------------------ feature 8
// Every free diagnosis bay takes the first car of REDY (first come, first served).
// The diagnosis lasts the car's own DD from the input file, so it ends at timestep + DD.
// Priority -(timestep + DD): the priority queue serves the largest priority first, so the
// car that finishes diagnosis earliest is at the front, and FinishDiagnosis only has to
// look at the front car.
void Center::AssignReadyToDiagnosis()
{
    while (!freeDiagnosisBays.isEmpty() &&
           (!vipReadyCars.isEmpty() || !readyCars.isEmpty()))
    {
        DiagBay* bay = nullptr;
        car* currentCar = nullptr;

        freeDiagnosisBays.dequeue(bay);
        if (!vipReadyCars.isEmpty())
        {
            int priority = 0;
            vipReadyCars.dequeue(currentCar, priority);
        }
        else
            readyCars.dequeue(currentCar);

        bay->assignCar(currentCar, timestep);   // the bay records its busy time itself
        currentCar->setDiagBay(bay);
        currentCar->setStatus(car::DIAG);

        diagnosisCars.enqueue(currentCar, -(timestep + currentCar->getDD()));
    }
}

// Travel duration is rounded up to whole timesteps so a partial timestep is never
// treated as a completed trip.
void Center::AssignRemoteCars()
{
    while (!freeRescueBays.isEmpty() && !remoteCars.isEmpty())
    {
        RescueBay* bay = nullptr;
        car* currentCar = nullptr;
        freeRescueBays.dequeue(bay);
        remoteCars.dequeue(currentCar);

        int speed = bay->getSpeedKmPerTimestep();
        int distance = currentCar->getRemoteDistanceKm();
        int travelDuration = distance / speed;
        if (distance % speed != 0)
            travelDuration++;

        currentCar->setRemoteWaitingTime(timestep - currentCar->getVT());
        currentCar->setRemoteTravelTime(travelDuration);
        currentCar->setRescueBay(bay);
        currentCar->setStatus(car::RESC);
        bay->dispatch(currentCar, timestep, travelDuration);

        remoteWaitingTotal += currentCar->getRemoteWaitingTime();
        remoteTravelTotal += travelDuration;
        activeRescueTrips++;
    }
}

// The car is complete when the rescue bay reaches it; the bay remains occupied
// until it completes the equal-duration return trip.
void Center::FinishRescues()
{
    for (int i = 0; i < ownedRescueBays.Count(); i++)
    {
        RescueBay* bay = ownedRescueBays.GetBayAt(i);
        if (bay->getTravelState() == RescueBay::OUTBOUND &&
            bay->getEventTime() <= timestep)
        {
            FinishCar(bay->getAssignedCar());
            remoteCompletedCount++;
            bay->beginReturn(timestep);
        }
        else if (bay->getTravelState() == RescueBay::RETURNING &&
                 bay->getEventTime() <= timestep)
        {
            bay->finishReturn(timestep);
            freeRescueBays.enqueue(bay);
            activeRescueTrips--;
        }
    }
}
