#ifndef UI_H
#define UI_H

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
#include "Bonus_Lists.h"
#include "RescueBay.h"
#include "Free_List.h"

// All console input/output. It only calls the Print() of each list;
// it never reads or writes files.
class UI
{
public:
    // Asks for the program mode. Returns true for interactive, false for silent.
    bool ReadModeIsInteractive() const
    {
        int mode = 0;

        while (mode != 1 && mode != 2)
        {
            std::cout << "Select program mode:\n"
                      << "  1) Interactive\n"
                      << "  2) Silent\n"
                      << "Mode: ";

            if (!(std::cin >> mode))
            {
                std::cin.clear();
                mode = 0;
            }
            std::cin.ignore(1000, '\n');
        }

        return mode == 1;
    }

    void ReadInputFilename(char filename[], int size) const
    {
        do
        {
            std::cout << "Input filename: ";
            std::cin.getline(filename, size);
            if (std::cin.fail())
            {
                std::cin.clear();
                std::cin.ignore(1000, '\n');
                filename[0] = '\0';
            }
        } while (filename[0] == '\0');
    }

    void ReadOutputFilename(char filename[], int size) const
    {
        do
        {
            std::cout << "Output filename: ";
            std::cin.getline(filename, size);
            if (std::cin.fail())
            {
                std::cin.clear();
                std::cin.ignore(1000, '\n');
                filename[0] = '\0';
            }
        } while (filename[0] == '\0');
    }

    void PrintSilentStart() const
    {
        std::cout << "Simulation Starts in Silent mode ..." << std::endl;
    }

    void PrintSilentEnd() const
    {
        std::cout << "Simulation ends, Output file created" << std::endl;
    }

    // Waits for the user. Returns false if the user asked to run to the end ('q').
    bool WaitForNextStep() const
    {
        char command[16];

        std::cout << "PRESS ANY KEY TO MOVE TO NEXT STEP ! (q + Enter: run to the end) ";
        std::cin.getline(command, 16);

        if (std::cin.fail())
        {
            std::cin.clear();
            return true;
        }

        return !(command[0] == 'q' || command[0] == 'Q');
    }

    void PrintTimestep(
        const IDLE_List& idle,
        const ERLY_List& early,
        const LATE_List& late,
        const REDY_List& ready,
        const VIP_REDY_List& vipReady,
        const Free_DU_List& freeDiagnosisBays,
        const DIAG_List& diagnosis,
        const WAIT_MU& waitingMechanical,
        const WAIT_EU& waitingElectrical,
        const WAIT_WU& waitingWash,
        const WAIT_List& waitingCombo,
        const VIP_WAIT_List& vipWaitingMechanical,
        const VIP_WAIT_List& vipWaitingElectrical,
        const VIP_WAIT_List& vipWaitingWash,
        const VIP_WAIT_List& vipWaitingCombo,
        const Free_MU_List& freeMechanicalBays,
        const Free_EU_List& freeElectricalBays,
        const Free_WU_List& freeWashBays,
        const InServ_List& inService,
        const RMOT_List& rmotCars,
        const Free_List<RescueBay>& freeRescueBays,
        const RESC_TRVL_List& travellingRescueCars,
        const Cancelled_List& cancelled,
        const Finished_List& finished,
        bool showVip,
        bool showCombo,
        bool showRescue,
        int timestep) const
    {
        std::cout << "\nCurrent Timestep: " << timestep << "\n";

        std::cout << "=============== IDLE Cars [CarID, VT, PT] ===============\n";
        idle.Print();

        std::cout << "\n=============== ERLY & LATE & REDY Cars [CarID, VT, PT] ===============\n";
        early.Print();
        late.Print();
        ready.Print();
        if (showVip)
            vipReady.Print();

        std::cout << "\n------------ Free Diagnosis Bays IDs ------------\n";
        freeDiagnosisBays.Print();

        std::cout << "\n=============== DIAG Cars [CarID, Diag Bay ID] ===============\n";
        diagnosis.Print();

        std::cout << "\n=============== Cars waiting for Service [CarID, next Serv Time] ===============\n";
        waitingMechanical.Print();
        waitingElectrical.Print();
        waitingWash.Print();
        if (showCombo)
            waitingCombo.Print();
        if (showVip)
        {
            vipWaitingMechanical.Print();
            vipWaitingElectrical.Print();
            vipWaitingWash.Print();
            if (showCombo)
                vipWaitingCombo.Print();
        }

        std::cout << "\n------------ Free Bays IDs ------------\n";
        freeMechanicalBays.Print();
        freeElectricalBays.Print();
        freeWashBays.Print();

        std::cout << "\n=============== In-Service Cars [CarID, Bay ID] ===============\n";
        inService.Print();

        if (showRescue)
        {
            std::cout << "\n=============== Rescue Unit [RMOT / Free RB / Travelling] ===============\n";
            rmotCars.Print();
            freeRescueBays.Print();
            travellingRescueCars.Print();
        }

        std::cout << "\n=============== CNCL Cars [CarID, CancelTime] ===============\n";
        cancelled.Print();

        std::cout << "\n=============== FNSH Cars [CarID, FinishTime] ===============\n";
        finished.Print();

        std::cout << std::endl;
    }

    void PrintSimulationEnd(int finishedCount, int cancelledCount,
                            int generatedCars, int timestep) const
    {
        std::cout << "\n========== SIMULATION ENDED ==========\n";
        std::cout << "Final timestep: " << timestep << std::endl;
        std::cout << "Finished: " << finishedCount << std::endl;
        std::cout << "Cancelled: " << cancelledCount << std::endl;
        std::cout << "Terminal cars: " << finishedCount + cancelledCount
                  << " / " << generatedCars << std::endl;
    }
};

#endif
