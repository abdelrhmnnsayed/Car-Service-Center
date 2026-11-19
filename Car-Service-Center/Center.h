#ifndef CENTER_H
#define CENTER_H

#include "IDLE_List.h"
#include "ERLY_List.h"
#include "LATE_List.h"
#include "REDY_List.h"
#include "Free_DU_List.h"
#include "DIAG_List.h"
#include "WAIT_MU.h"
#include "WAIT_EU.h"
#include "WAIT_WU.h"
#include "Free_MU_List.h"
#include "Free_EU_List.h"
#include "Free_WU_List.h"
#include "InServ_List.h"
#include "Cancelled_List.h"
#include "Finished_List.h"
#include "DiagBay.h"
#include "MechBay.h"
#include "ElecBay.h"
#include "WashBay.h"
#include "UI.h"

// The "maestro": owns every car, bay and list, and runs the simulation.
class Center
{
private:
    // Cars
    IDLE_List idleCars;
    ERLY_List earlyCars;
    LATE_List lateCars;
    REDY_List readyCars;
    DIAG_List diagnosisCars;
    InServ_List inServiceCars;
    Cancelled_List cancelledCars;
    Finished_List finishedCars;

    // Waiting lists
    WAIT_MU waitingMechanical;
    WAIT_EU waitingElectrical;
    WAIT_WU waitingWash;

    // Free bays
    Free_DU_List freeDiagnosisBays;
    Free_MU_List freeMechanicalBays;
    Free_EU_List freeElectricalBays;
    Free_WU_List freeWashBays;

    // Ownership: every car / bay is created once here and deleted once in ~Center.
    // All other lists only hold pointers to them.
    LinkedQueue<car*> ownedCars;
    LinkedQueue<Bay*> ownedBays;
    LinkedQueue<WashBay*> ownedWashBays;

    int totalCars;
    int terminalCars;
    int timestep;

    // Steps of one timestep of the random Phase-1 simulation (2.1 - 2.10)
    void MoveIdleToLists();
    void MoveEarlyToReady();
    void CancelRandomLateCar();
    void MoveLateToReady();
    void AssignReadyToDiagnosis();
    void FinishDiagnosis();
    void AssignWaitingToBays();
    void FinishService();

    // Helpers
    void MoveToRandomWaitList(car* currentCar);
    bool RemoveOneWaitingCar(car*& removedCar);
    bool AssignOneWaitingCar();
    void ReleaseServiceBay(car* currentCar);
    void CancelCar(car* currentCar);
    void FinishCar(car* currentCar);
    void PrintState(const UI& ui) const;

public:
    Center(int diagBays, int mechBays, int elecBays, int washBays, int washCapacity);
    ~Center();

    // Randomly generates the cars (at most 1000: the capacity of the CNCL/FNSH stacks)
    // and puts all of them in the IDLE list.
    void GenerateRandomCars(int count);

    // Simple random simulator for Phase 1. Runs until every car is FNSH or CNCL.
    void SimulateRandom(UI& ui, bool interactive);
};

#endif
