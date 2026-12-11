#include <fstream>
#include <iostream>
#include <iomanip>
#include <cstring>
#include "Center.h"

// part / whole as a percentage (0 if whole is 0).
static double Percent(double part, double whole)
{
    if (whole <= 0)
        return 0.0;

    return 100.0 * part / whole;
}

bool Center::LoadInputFile(const char* filename)
{
    if (filename == nullptr)
    {
        std::cerr << "Error: input filename is missing.\n";
        return false;
    }

    std::ifstream inputFile(filename);
    if (!inputFile.is_open())
    {
        std::cerr << "Error: could not open input file.\n";
        return false;
    }

    int diagCount, mechCount, elecCount, washCount;
    int washCapacity, cancelProbability, rescheduleProbability, carCount;

    if (!(inputFile >> diagCount >> mechCount >> elecCount >> washCount
                   >> washCapacity >> cancelProbability >> rescheduleProbability
                   >> carCount))
    {
        std::cerr << "Error: invalid or incomplete input configuration.\n";
        return false;
    }

    const int MAX_INPUT_CARS = 1000;   // capacity of the CNCL / FNSH stacks

    // Every unit needs at least one bay, otherwise cars could never leave their list.
    if (diagCount < 1 || mechCount < 1 || elecCount < 1 || washCount < 1)
    {
        std::cerr << "Error: every unit needs at least one bay.\n";
        return false;
    }

    if (washCapacity < 1 || cancelProbability < 0 || cancelProbability > 100 ||
        rescheduleProbability < 0 || rescheduleProbability > 100 ||
        carCount < 0 || carCount > MAX_INPUT_CARS)
    {
        std::cerr << "Error: input configuration contains an out-of-range value.\n";
        return false;
    }

    // Create each bay once, register ownership, and place it in its free list.
    for (int i = 1; i <= diagCount; i++)
    {
        DiagBay* bay = new DiagBay(i);
        ownedDiagBays.enqueue(bay);
        freeDiagnosisBays.enqueue(bay);
    }

    for (int i = 1; i <= mechCount; i++)
    {
        MechBay* bay = new MechBay(i);
        ownedMechBays.enqueue(bay);
        freeMechanicalBays.enqueue(bay);
    }

    for (int i = 1; i <= elecCount; i++)
    {
        ElecBay* bay = new ElecBay(i);
        ownedElecBays.enqueue(bay);
        freeElectricalBays.enqueue(bay);
    }

    for (int i = 1; i <= washCount; i++)
    {
        WashBay* bay = new WashBay(i, washCapacity);
        ownedWashBays.enqueue(bay);
        freeWashBays.enqueue(bay);
    }

    WB_Cap = washCapacity;
    Pcancel = cancelProbability;
    Presc = rescheduleProbability;
    M = carCount;
    totalCars = 0;
    terminalCars = 0;
    timestep = 0;

    // Read each car line, create the car once, keep it in the ownership queue,
    // and insert it in IDLE (InsertCar keeps IDLE sorted by VT).
    for (int i = 0; i < carCount; i++)
    {
        int vt, cid, pt, dd;

        if (!(inputFile >> vt >> cid >> pt >> dd))
        {
            std::cerr << "Error: invalid or incomplete car record.\n";
            return false;
        }

        if (vt < 0 || cid < 0 || pt < 0 || dd < 1)
        {
            std::cerr << "Error: VT, CID and PT cannot be negative and DD must be at least 1.\n";
            return false;
        }

        if (ownedCars.Contains(cid))
        {
            std::cerr << "Error: duplicate car ID in input file.\n";
            return false;
        }

        car* newCar = new car(cid, pt, vt, dd);
        newCar->setStatus(car::IDLE);
        ownedCars.enqueue(newCar);
        idleCars.InsertCar(newCar);
        totalCars++;
    }

    char section[32];
    inputFile.width(sizeof(section));
    if (inputFile >> section)
    {
        char label[32];
        int count = 0;
        inputFile.width(sizeof(label));
        if (std::strcmp(section, "BONUS") != 0 ||
            !(inputFile >> label >> count) ||
            std::strcmp(label, "VIP_COUNT") != 0 ||
            count < 0 || count > carCount)
        {
            std::cerr << "Error: invalid BONUS section or VIP_COUNT.\n";
            return false;
        }

        for (int i = 0; i < count; i++)
        {
            int cid;
            if (!(inputFile >> cid))
            {
                std::cerr << "Error: incomplete VIP car list.\n";
                return false;
            }

            car* currentCar = ownedCars.FindByCID(cid);
            if (currentCar == nullptr || currentCar->isVIP())
            {
                std::cerr << "Error: VIP list contains an unknown or duplicate car ID.\n";
                return false;
            }
            currentCar->setVIP(true);
            vipCarCount++;
        }

        inputFile.width(sizeof(label));
        if (!(inputFile >> label >> count) ||
            std::strcmp(label, "COMBO_COUNT") != 0 ||
            count < 0 || count > carCount)
        {
            std::cerr << "Error: invalid COMBO_COUNT.\n";
            return false;
        }

        for (int i = 0; i < count; i++)
        {
            int cid;
            if (!(inputFile >> cid))
            {
                std::cerr << "Error: incomplete COMBO car list.\n";
                return false;
            }

            car* currentCar = ownedCars.FindByCID(cid);
            if (currentCar == nullptr || currentCar->isComboRequested())
            {
                std::cerr << "Error: COMBO list contains an unknown or duplicate car ID.\n";
                return false;
            }
            currentCar->setComboRequested(true);
            comboRequestCount++;
        }

        inputFile.width(sizeof(label));
        if (!(inputFile >> label >> count) ||
            std::strcmp(label, "RESCUE_BAYS") != 0 ||
            count < 0 || count > MAX_INPUT_CARS)
        {
            std::cerr << "Error: invalid RESCUE_BAYS count.\n";
            return false;
        }

        for (int i = 1; i <= count; i++)
        {
            int speed;
            if (!(inputFile >> speed) || speed <= 0)
            {
                std::cerr << "Error: rescue bay speeds must be positive km/timestep values.\n";
                return false;
            }

            RescueBay* bay = new RescueBay(i, speed);
            ownedRescueBays.enqueue(bay);
            freeRescueBays.enqueue(bay);
        }

        inputFile.width(sizeof(label));
        if (!(inputFile >> label >> count) ||
            std::strcmp(label, "REMOTE_COUNT") != 0 ||
            count < 0 || count > carCount)
        {
            std::cerr << "Error: invalid REMOTE_COUNT.\n";
            return false;
        }

        remoteRequestCount = count;
        for (int i = 0; i < count; i++)
        {
            int cid;
            int distanceKm;
            if (!(inputFile >> cid >> distanceKm))
            {
                std::cerr << "Error: incomplete remote request record.\n";
                return false;
            }

            car* currentCar = ownedCars.FindByCID(cid);
            if (currentCar == nullptr || currentCar->isRemoteRequest() ||
                currentCar->isComboRequested() || distanceKm <= 0 ||
                currentCar->getVT() != currentCar->getPT())
            {
                std::cerr << "Error: remote request must use a unique known car, "
                             "positive distance, and VT = PT; COMBO cars cannot be remote.\n";
                return false;
            }
            currentCar->setRemoteRequest(distanceKm);
        }

        if (remoteRequestCount > 0 && ownedRescueBays.isEmpty())
        {
            std::cerr << "Error: remote requests require at least one rescue bay.\n";
            return false;
        }

        char unexpected[32];
        inputFile.width(sizeof(unexpected));
        if (inputFile >> unexpected)
        {
            std::cerr << "Error: unexpected data after BONUS section.\n";
            return false;
        }
    }

    return true;
}

// Output file: one line per car, sorted descending by finish time (FT CID PT VT TW TS State),
// then the statistics. The CNCL and FNSH stacks each hold their cars with the latest on top,
// so the two stacks are merged from the top: the car with the larger finish time goes first
// (on a tie the finished car goes first). Nothing is removed from the stacks.
bool Center::WriteOutputFile(const char* filename) const
{
    if (filename == nullptr)
    {
        std::cerr << "Error: output filename is missing.\n";
        return false;
    }

    std::ofstream outputFile(filename);
    if (!outputFile.is_open())
    {
        std::cerr << "Error: could not create output file.\n";
        return false;
    }

    outputFile << "FT CID PT VT TW TS State\n";

    int totalWait = 0;
    int totalService = 0;
    int rescheduledCount = 0;
    int fsWait = 0;
    int fsCount = 0;
    int ssWait = 0;
    int ssCount = 0;

    int finishedIndex = finishedCars.Count() - 1;
    int cancelledIndex = cancelledCars.Count() - 1;

    while (finishedIndex >= 0 || cancelledIndex >= 0)
    {
        car* currentCar = nullptr;
        char state = 'F';
        bool takeFinished = false;

        if (finishedIndex >= 0 && cancelledIndex >= 0)
            takeFinished = finishedCars.GetCarAt(finishedIndex)->getEndTime() >=
                           cancelledCars.GetCarAt(cancelledIndex)->getEndTime();
        else
            takeFinished = (finishedIndex >= 0);

        if (takeFinished)
        {
            currentCar = finishedCars.GetCarAt(finishedIndex);
            finishedIndex--;
        }
        else
        {
            currentCar = cancelledCars.GetCarAt(cancelledIndex);
            cancelledIndex--;
            state = 'C';
        }

        int tw = currentCar->getTW();
        int ts = currentCar->getTS();

        outputFile << currentCar->getFT() << ' '
                   << 'C' << currentCar->getCID() << ' '
                   << currentCar->getPT() << ' '
                   << currentCar->getVT() << ' '
                   << tw << ' '
                   << ts << ' '
                   << state << '\n';

        totalWait += tw;
        totalService += ts;

        if (currentCar->isRescheduled())
            rescheduledCount++;

        // Only cars that finished diagnosis have an SS/FS type.
        if (currentCar->hasSequenceType())
        {
            if (currentCar->getSequenceType() == car::FS)
            {
                fsWait += tw;
                fsCount++;
            }
            else
            {
                ssWait += tw;
                ssCount++;
            }
        }
    }

    // Averages are over all cars (finished and cancelled).
    double averageWait = totalCars > 0 ? static_cast<double>(totalWait) / totalCars : 0.0;
    double averageService = totalCars > 0 ? static_cast<double>(totalService) / totalCars : 0.0;
    double fsAverageWait = fsCount > 0 ? static_cast<double>(fsWait) / fsCount : 0.0;
    double ssAverageWait = ssCount > 0 ? static_cast<double>(ssWait) / ssCount : 0.0;

    // Bay utilization of a type = sum of busy time of its bays /
    //                             (total simulation time * number of bays of that type).
    double totalTime = static_cast<double>(timestep);
    double mbUtilization = Percent(ownedMechBays.GetTotalBusyTime(), totalTime * ownedMechBays.Count());
    double wbUtilization = Percent(ownedWashBays.GetTotalBusyTime(), totalTime * ownedWashBays.Count());
    double ebUtilization = Percent(ownedElecBays.GetTotalBusyTime(), totalTime * ownedElecBays.Count());
    double dbUtilization = Percent(ownedDiagBays.GetTotalBusyTime(), totalTime * ownedDiagBays.Count());

    outputFile << std::fixed << std::setprecision(1);

    outputFile << "\n------------------------ Statistics ------------------------\n";
    outputFile << "Total Simulation Time = " << timestep << " | Total Cars = " << totalCars << '\n';
    outputFile << "Avg Waiting Time (TW) = " << averageWait << " timesteps | Avg Service Time (TS) = "
               << averageService << " timesteps\n";

    if (averageService > 0)
        outputFile << "Average Wait-to-Service Ratio: " << Percent(averageWait, averageService)
                   << "%   (Avg wait/Avg service)\n";
    else
        outputFile << "Average Wait-to-Service Ratio: N/A   (Avg wait/Avg service)\n";

    outputFile << "Bay Utilization: MB = " << mbUtilization << "%, WB = " << wbUtilization
               << "%, EB = " << ebUtilization << "%, DB = " << dbUtilization << "%\n";

    outputFile << "Cancellation Rate = " << Percent(cancelledCars.Count(), totalCars)
               << "% | Rescheduling Rate = " << Percent(rescheduledCount, totalCars) << "%\n";

    if (fsCount > 0)
        outputFile << "Flexible Sequence (FS) Average WT: " << fsAverageWait << " timesteps\n";
    else
        outputFile << "Flexible Sequence (FS) Average WT: N/A\n";

    if (ssCount > 0)
        outputFile << "Strict Sequence (SS) Average WT: " << ssAverageWait << " timesteps\n";
    else
        outputFile << "Strict Sequence (SS) Average WT: N/A\n";

    if (fsCount > 0 && ssCount > 0 && ssAverageWait > 0)
        outputFile << "=> " << Percent(ssAverageWait - fsAverageWait, ssAverageWait)
                   << "% latency reduction via FS\n";
    else
        outputFile << "=> latency reduction via FS: N/A\n";

    if (vipCarCount > 0 || comboRequestCount > 0 || remoteRequestCount > 0)
    {
        outputFile << "\n---------------------- Bonus Statistics ----------------------\n";
        if (vipCarCount > 0)
            outputFile << "VIP Cars = " << vipCarCount
                       << " | VIP cars use queue-wait priority within each stage\n";

        if (comboRequestCount > 0)
        {
            double averageComboTime = comboCompletedCount > 0
                ? static_cast<double>(comboServiceTime) / comboCompletedCount
                : 0.0;
            outputFile << "COMBO Requests = " << comboRequestCount
                       << " | Completed = " << comboCompletedCount
                       << " | Avg COMBO Service Time = " << averageComboTime
                       << " timesteps\n";
        }

        if (remoteRequestCount > 0)
        {
            double averageRemoteWait =
                static_cast<double>(remoteWaitingTotal) / remoteRequestCount;
            double averageRemoteTravel =
                static_cast<double>(remoteTravelTotal) / remoteRequestCount;
            double rescueUtilization = Percent(
                ownedRescueBays.GetTotalBusyTime(),
                totalTime * ownedRescueBays.Count());

            outputFile << "Remote Requests = " << remoteRequestCount
                       << " | Completed = " << remoteCompletedCount
                       << " | Avg RMOT Wait = " << averageRemoteWait
                       << " timesteps | Avg Outbound Travel = "
                       << averageRemoteTravel << " timesteps\n";
            outputFile << "Rescue Bay Utilization = " << rescueUtilization << "%\n";
            outputFile << "Remote Trips (CID Distance_KM RMOT_Wait Outbound_Travel FT):\n";
            for (int i = 0; i < ownedCars.Count(); i++)
            {
                car* remoteCar = ownedCars.GetCarAt(i);
                if (remoteCar->isRemoteRequest())
                    outputFile << 'C' << remoteCar->getCID() << ' '
                               << remoteCar->getRemoteDistanceKm() << ' '
                               << remoteCar->getRemoteWaitingTime() << ' '
                               << remoteCar->getRemoteTravelTime() << ' '
                               << remoteCar->getFT() << '\n';
            }
            outputFile << "Remote TW includes RMOT waiting only; outbound travel is reported separately.\n";
        }
    }

    return outputFile.good();
}
