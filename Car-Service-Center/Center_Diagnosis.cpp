// Center_Diagnosis.cpp - diagnosis stage (features 9 and 10).   Owner: Sama
//
// PLACEHOLDER: the Phase 1 random logic is kept so the program runs end to end.
// Replace it with the real rules: generate the service list and the SS / FS type when
// diagnosis ends, and route the car to the waiting list of its next service.
#include <cstdlib>
#include "Center.h"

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

        // Cancellation right after diagnosis (feature 6) is decided by CancelAfterDiagnosis.
        if (!CancelAfterDiagnosis(currentCar))
            MoveToNextWaitList(currentCar);
    }
}

// Puts the car in the waiting list of its next service (feature 10).
// PLACEHOLDER: the list is chosen at random until the SS / FS rules are written.
void Center::MoveToNextWaitList(car* currentCar)
{
    if (currentCar == nullptr)
        return;

    currentCar->setStatus(car::WAIT);

    int choice = rand() % 3;

    if (choice == 0)
        waitingMechanical.enqueue(currentCar);
    else if (choice == 1)
        waitingElectrical.enqueue(currentCar);
    else
        waitingWash.enqueue(currentCar);
}
