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
#include "VIP_Wait_List.h"
#include "Remote_List.h"
#include "RescueBay.h"
#include "Free_RB_List.h"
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
#include "Owned_Bays.h"
#include "Owned_Cars.h"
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
    VIP_Wait_List vipReadyCars;
    VIP_Wait_List vipWaitingMechanical;
    VIP_Wait_List vipWaitingElectrical;
    VIP_Wait_List vipWaitingWash;
    WAIT_List waitingCombo;
    VIP_Wait_List vipWaitingCombo;
    Remote_List remoteCars;

    // Free bays
    Free_DU_List freeDiagnosisBays;
    Free_MU_List freeMechanicalBays;
    Free_EU_List freeElectricalBays;
    Free_WU_List freeWashBays;
    Free_RB_List freeRescueBays;

    // Ownership: every car / bay is created once here and deleted once in ~Center.
    // All other lists only hold pointers to them.
    Owned_Cars ownedCars;
    Owned_Bays<DiagBay> ownedDiagBays;
    Owned_Bays<MechBay> ownedMechBays;
    Owned_Bays<ElecBay> ownedElecBays;
    Owned_Bays<WashBay> ownedWashBays;
    Owned_Bays<RescueBay> ownedRescueBays;

    int totalCars;
    int terminalCars;
    int timestep;
    int onTimeCarsThisTimestep;      // on-time cars that arrived in the current timestep
    int onTimeCarsSinceLateRelease;  // on-time cars counted while late cars were waiting

    int WB_Cap;
    int Pcancel;
    int Presc;
    int M;
    int comboRequestCount;
    int comboCompletedCount;
    int comboServiceTime;
    int remoteRequestCount;
    int remoteCompletedCount;
    int remoteWaitingTotal;
    int remoteTravelTotal;
    int activeRescueTrips;
    int vipCarCount;

    // ---- Stages of one timestep, in the order Simulate calls them (see the plan).
    // Arrivals (Center_Arrival.cpp, Salma)
    void MoveArrivedCars();
    void AddCarToReady(car* currentCar);
    void MoveEarlyToReady();
    void HandleLateCancellation();
    bool CancelAfterDiagnosis(car* currentCar);   // true if the car cancelled
    void MoveLateToReady();
    void AssignReadyToDiagnosis();
    void FinishRescues();
    void AssignRemoteCars();

    // Rescheduling (Center.cpp, Abdelrahman)
    void HandleEarlyRescheduling();

    // Diagnosis (Center_Diagnosis.cpp, Sama)
    void FinishDiagnosis();
    void MoveToNextWaitList(car* currentCar);     // also called by FinishService
    void GenerateServices(car* currentCar);       // random services + SS / FS type

    // Service (Center_Service.cpp, Amina)
    void AssignWaitingToBays();
    void FinishService();
    void ReleaseServiceBay(car* currentCar);

    // Shared helpers (Center.cpp)
    void CancelCar(car* currentCar);
    void FinishCar(car* currentCar);
    void PrintState(const UI& ui) const;

public:
    Center();
    ~Center();

    bool LoadInputFile(const char* filename);
    void Simulate(UI& ui, bool interactive);
    bool WriteOutputFile(const char* filename) const;
};

#endif
