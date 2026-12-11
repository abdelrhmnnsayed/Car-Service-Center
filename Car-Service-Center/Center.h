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
#include "Owned_Bays.h"
#include "Owned_Cars.h"
#include "RescueBay.h"
#include "Bonus_Lists.h"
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
    WAIT_List waitingCombo;

    // Bonus lists
    VIP_REDY_List vipReadyCars;
    VIP_WAIT_List vipWaitingMechanical;
    VIP_WAIT_List vipWaitingElectrical;
    VIP_WAIT_List vipWaitingWash;
    VIP_WAIT_List vipWaitingCombo;
    RMOT_List rmotCars;
    RESC_TRVL_List travellingRescueCars;

    // Free bays
    Free_DU_List freeDiagnosisBays;
    Free_MU_List freeMechanicalBays;
    Free_EU_List freeElectricalBays;
    Free_WU_List freeWashBays;
    Free_List<RescueBay> freeRescueBays;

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

    // Bonus configuration
    int Pcombo;
    int comboMinDur;
    int comboMaxDur;
    bool bonusVipEnabled;
    bool bonusComboEnabled;
    bool bonusRescueEnabled;

    // ---- Stages of one timestep, in the order Simulate calls them (see the plan).
    // Arrivals (Center_Arrival.cpp, Salma)
    void MoveArrivedCars();
    void MoveEarlyToReady();
    void HandleLateCancellation();
    bool CancelAfterDiagnosis(car* currentCar);   // true if the car cancelled
    void MoveLateToReady();
    void AssignReadyToDiagnosis();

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

    // Rescue unit (Center.cpp)
    void FinishRescueTravel();
    void AssignRescueBays();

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
