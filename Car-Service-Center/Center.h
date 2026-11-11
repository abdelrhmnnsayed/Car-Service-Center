#ifndef CENTER_H
#define CENTER_H

#include <iostream>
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

class Center
{
private:
    IDLE_List idleCars;
    ERLY_List earlyCars;
    LATE_List lateCars;
    REDY_List readyCars;
    Free_DU_List freeDiagnosisBays;
    DIAG_List diagnosisCars;
    WAIT_MU waitingMechanical;
    WAIT_EU waitingElectrical;
    WAIT_WU waitingWash;
    Free_MU_List freeMechanicalBays;
    Free_EU_List freeElectricalBays;
    Free_WU_List freeWashBays;
    InServ_List inServiceCars;
    Cancelled_List cancelledCars;
    Finished_List finishedCars;

public:
    IDLE_List& getIDLE() { return idleCars; }
    ERLY_List& getERLY() { return earlyCars; }
    LATE_List& getLATE() { return lateCars; }
    REDY_List& getREDY() { return readyCars; }
    Free_DU_List& getFreeDUBays() { return freeDiagnosisBays; }
    DIAG_List& getDIAG() { return diagnosisCars; }
    WAIT_MU& getWAITMU() { return waitingMechanical; }
    WAIT_EU& getWAITEU() { return waitingElectrical; }
    WAIT_WU& getWAITWU() { return waitingWash; }
    Free_MU_List& getFreeMUBays() { return freeMechanicalBays; }
    Free_EU_List& getFreeEUBays() { return freeElectricalBays; }
    Free_WU_List& getFreeWUBays() { return freeWashBays; }
    InServ_List& getInService() { return inServiceCars; }
    Cancelled_List& getCancelled() { return cancelledCars; }
    Finished_List& getFinished() { return finishedCars; }

    void PrintAll() const
    {
        idleCars.Print();
        earlyCars.Print();
        lateCars.Print();
        readyCars.Print();
        freeDiagnosisBays.Print();
        diagnosisCars.Print();
        waitingMechanical.Print();
        waitingElectrical.Print();
        waitingWash.Print();
        freeMechanicalBays.Print();
        freeElectricalBays.Print();
        freeWashBays.Print();
        inServiceCars.Print();
        cancelledCars.Print();
        finishedCars.Print();
    }
};

#endif