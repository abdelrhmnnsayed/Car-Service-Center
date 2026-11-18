#ifndef UI_H
#define UI_H

#include <iostream>
#include "Center.h"

class UI
{
public:
    void PrintTimestep(
        IDLE_List& idle,
        ERLY_List& early,
        LATE_List& late,
        REDY_List& ready,
        Free_DU_List& freeDiagnosisBays,
        DIAG_List& diagnosis,
        WAIT_MU& waitingMechanical,
        WAIT_EU& waitingElectrical,
        WAIT_WU& waitingWash,
        Free_MU_List& freeMechanicalBays,
        Free_EU_List& freeElectricalBays,
        Free_WU_List& freeWashBays,
        InServ_List& inService,
        Cancelled_List& cancelled,
        Finished_List& finished,
        int timestep) const
    {
        std::cout << "\nCurrent Timestep: " << timestep << "\n";
        std::cout << "============================================================\n";
        std::cout << "IDLE Cars [CarID, VT, PT] -- first 15 of "
                  << idle.Count() << " cars\n";
        idle.Print();

        std::cout << "\nERLY Cars [CarID, VT, PT] -- all cars\n";
        early.Print();

        std::cout << "\nLATE Cars [CarID, VT, PT] -- all cars\n";
        late.Print();

        std::cout << "\nREDY Cars [CarID, VT, PT] -- all cars\n";
        ready.Print();

        std::cout << "\nFree Diagnosis Bays IDs\n";
        freeDiagnosisBays.Print();

        std::cout << "\nDIAG Cars [CarID, Diag Bay ID] -- all cars\n";
        diagnosis.Print();

        std::cout << "\nCars Waiting for Service [CarID, Next Service Time]\n";
        std::cout << "Mechanical (MB) waiting cars\n";
        waitingMechanical.Print();
        std::cout << "Electrical (EB) waiting cars\n";
        waitingElectrical.Print();
        std::cout << "Wash (WB) waiting cars\n";
        waitingWash.Print();

        std::cout << "\nFree Bays IDs\n";
        std::cout << "Mechanical (MB) free bays\n";
        freeMechanicalBays.Print();
        std::cout << "Electrical (EB) free bays\n";
        freeElectricalBays.Print();
        std::cout << "Wash (WB) free bays (including remaining capacity)\n";
        freeWashBays.Print();

        std::cout << "\nIn-Service Cars [CarID, Bay ID]\n";
        inService.Print();

        std::cout << "\nCNCL Cars [CarID, CancelTime] (descending cancel time)\n";
        cancelled.Print();

        std::cout << "\nFNSH Cars [CarID, FinishTime] (descending finish time)\n";
        finished.Print();

        std::cout << "\n============================================================\n";
        std::cout << "Press any key then Enter to move to next step.\n";
    }

    void PrintSimulationEnd(Center& center, int timestep, int generatedCars) const
    {
        std::cout << "\n========== SIMULATION ENDED ==========\n";
        std::cout << "Final timestep: " << timestep << std::endl;
        std::cout << "Finished: " << center.getFinished().Count() << std::endl;
        std::cout << "Cancelled: " << center.getCancelled().Count() << std::endl;
        std::cout << "Terminal cars: "
                  << center.getFinished().Count() + center.getCancelled().Count()
                  << " / " << generatedCars << std::endl;
    }
};

#endif
