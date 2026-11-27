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
    int onTimeCarsSinceLateRelease;

    int WB_Cap;
    int Pcancel;
    int Presc;
    int M;

    // Phase-2 arrival handling.
    bool ClassifyArrivedCars();
    void MoveEarlyCarsToReady(bool onTimeCarArrived);
    void HandleLateCancellation();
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
    Center();
    Center(int diagBays, int mechBays, int elecBays, int washBays, int washCapacity);
    ~Center();

    bool LoadInputFile(const char* filename);
    void Simulate(UI& ui, bool interactive);
    void HandleEarlyRescheduling();
    bool WriteOutputFile(const char* filename);
};

#endif
