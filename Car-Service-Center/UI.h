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
        std::cout << "\n========== TIMESTEP " << timestep << " ==========\n";

        idle.Print();
        early.Print();
        late.Print();
        ready.Print();
        freeDiagnosisBays.Print();
        diagnosis.Print();
        waitingMechanical.Print();
        waitingElectrical.Print();
        waitingWash.Print();
        freeMechanicalBays.Print();
        freeElectricalBays.Print();
        freeWashBays.Print();
        inService.Print();
        cancelled.Print();
        finished.Print();

        std::cout << "Terminal cars: "
                  << finished.Count() + cancelled.Count()
                  << std::endl;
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
