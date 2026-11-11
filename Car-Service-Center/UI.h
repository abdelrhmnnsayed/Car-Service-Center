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
        std::cout << "Cars: IDLE=" << idle.Count()
                  << " ERLY=" << early.Count()
                  << " LATE=" << late.Count()
                  << " REDY=" << ready.Count()
                  << " DIAG=" << diagnosis.Count()
                  << " WAIT(M/E/W)=" << waitingMechanical.Count()
                  << "/" << waitingElectrical.Count()
                  << "/" << waitingWash.Count()
                  << " SERV=" << inService.Count()
                  << " FNSH=" << finished.Count()
                  << " CNCL=" << cancelled.Count()
                  << " | Terminal=" << finished.Count() + cancelled.Count()
                  << "\n";

        std::cout << "Free bays: DIAG=" << freeDiagnosisBays.Count()
                  << " MB=" << freeMechanicalBays.Count()
                  << " EB=" << freeElectricalBays.Count()
                  << " WB=" << freeWashBays.Count() << "\n";

        // Full list details are printed periodically instead of dumping
        // every car on every timestep. This keeps the simulation responsive
        // while still allowing the user to inspect all lists during the run.
        if (timestep == 1 || timestep % 50 == 0)
        {
            std::cout << "\n--- Detailed list snapshot ---\n";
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
        }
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

        std::cout << "\n--- Final list contents ---\n";
        center.PrintAll();
    }
};

#endif
