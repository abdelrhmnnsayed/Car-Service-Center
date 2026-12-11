#include <cstring>
#include <fstream>
#include <iostream>
#include <iomanip>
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

    // Optional BONUS section after normal car records.
    char keyword[32];
    if (inputFile >> std::setw(32) >> keyword)
    {
        if (std::strcmp(keyword, "BONUS") != 0)
        {
            std::cerr << "Error: unexpected token after car list (expected BONUS).\n";
            return false;
        }

        bool hasRemoteCars = false;

        while (inputFile >> std::setw(32) >> keyword)
        {
            if (std::strcmp(keyword, "COMBO") == 0)
            {
                int prob, minDur, maxDur;
                if (!(inputFile >> prob >> minDur >> maxDur))
                {
                    std::cerr << "Error: invalid or incomplete COMBO configuration.\n";
                    return false;
                }
                if (prob < 0 || prob > 100 || minDur < 1 || maxDur < minDur)
                {
                    std::cerr << "Error: COMBO configuration contains an out-of-range value.\n";
                    return false;
                }

                Pcombo = prob;
                comboMinDur = minDur;
                comboMaxDur = maxDur;
                bonusComboEnabled = true;
            }
            else if (std::strcmp(keyword, "VIP") == 0)
            {
                int vipCount;
                if (!(inputFile >> vipCount) || vipCount < 0)
                {
                    std::cerr << "Error: invalid VIP count.\n";
                    return false;
                }

                bonusVipEnabled = true;
                for (int i = 0; i < vipCount; i++)
                {
                    int cid, level;
                    if (!(inputFile >> cid >> level))
                    {
                        std::cerr << "Error: invalid or incomplete VIP entry.\n";
                        return false;
                    }
                    if (level < 1)
                    {
                        std::cerr << "Error: VIP level must be at least 1.\n";
                        return false;
                    }

                    car* target = ownedCars.FindByCID(cid);
                    if (target == nullptr || target->isRemote() || target->isVIP())
                    {
                        std::cerr << "Error: invalid, remote, or duplicate VIP car ID.\n";
                        return false;
                    }
                    target->setVIP(level);
                }
            }
            else if (std::strcmp(keyword, "RESCUE") == 0)
            {
                int rescueCount;
                if (!(inputFile >> rescueCount) || rescueCount < 0)
                {
                    std::cerr << "Error: invalid RESCUE bay count.\n";
                    return false;
                }

                bonusRescueEnabled = true;
                int startId = ownedRescueBays.Count() + 1;
                for (int i = 0; i < rescueCount; i++)
                {
                    double speed;
                    if (!(inputFile >> speed) || speed <= 0.0)
                    {
                        std::cerr << "Error: rescue bay speed must be positive.\n";
                        return false;
                    }

                    RescueBay* rbay = new RescueBay(startId + i, speed);
                    ownedRescueBays.enqueue(rbay);
                    freeRescueBays.enqueue(rbay);
                }
            }
            else if (std::strcmp(keyword, "REMOTE") == 0)
            {
                int remoteCount;
                if (!(inputFile >> remoteCount) || remoteCount < 0)
                {
                    std::cerr << "Error: invalid REMOTE request count.\n";
                    return false;
                }
                if (totalCars + remoteCount > MAX_INPUT_CARS)
                {
                    std::cerr << "Error: total cars exceeds stack capacity.\n";
                    return false;
                }

                bonusRescueEnabled = true;
                for (int i = 0; i < remoteCount; i++)
                {
                    int reqTime, cid, dd;
                    double distance;
                    if (!(inputFile >> reqTime >> cid >> distance >> dd))
                    {
                        std::cerr << "Error: invalid or incomplete REMOTE request.\n";
                        return false;
                    }
                    if (reqTime < 0 || cid < 0 || distance < 0.0 || dd < 1)
                    {
                        std::cerr << "Error: REMOTE request contains an out-of-range value.\n";
                        return false;
                    }
                    if (ownedCars.Contains(cid))
                    {
                        std::cerr << "Error: duplicate car ID in REMOTE request.\n";
                        return false;
                    }

                    car* remoteCar = new car(cid, reqTime, reqTime, dd);
                    remoteCar->setRemote(distance);
                    remoteCar->setStatus(car::IDLE);
                    ownedCars.enqueue(remoteCar);
                    idleCars.InsertCar(remoteCar);
                    totalCars++;
                    hasRemoteCars = true;
                }
            }
            else
            {
                std::cerr << "Error: unknown BONUS keyword.\n";
                return false;
            }
        }

        if (hasRemoteCars && ownedRescueBays.isEmpty())
        {
            std::cerr << "Error: remote requests require at least one rescue bay.\n";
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
    int vipWait = 0;
    int vipCount = 0;
    int normalWait = 0;
    int normalCount = 0;
    int comboWait = 0;
    int comboService = 0;
    int comboCount = 0;
    int remoteWait = 0;
    int remoteTravel = 0;
    int remoteCount = 0;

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

        if (currentCar->isVIP())
        {
            vipWait += tw;
            vipCount++;
        }
        else
        {
            normalWait += tw;
            normalCount++;
        }

        if (currentCar->isCombo())
        {
            comboWait += tw;
            comboService += ts;
            comboCount++;
        }

        if (currentCar->isRemote())
        {
            remoteWait += currentCar->getRescueWaitTime();
            remoteTravel += currentCar->getRescueTravelTime();
            remoteCount++;
        }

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

    if (bonusVipEnabled)
    {
        double vipAvgWait = vipCount > 0 ? static_cast<double>(vipWait) / vipCount : 0.0;
        double normalAvgWait = normalCount > 0 ? static_cast<double>(normalWait) / normalCount : 0.0;
        outputFile << "\n--- VIP Statistics ---\n";
        outputFile << "VIP Cars = " << vipCount << " | VIP Avg WT = " << vipAvgWait
                   << " timesteps | Normal Avg WT = " << normalAvgWait << " timesteps\n";
    }

    if (bonusComboEnabled)
    {
        double comboAvgTS = comboCount > 0 ? static_cast<double>(comboService) / comboCount : 0.0;
        double comboAvgWT = comboCount > 0 ? static_cast<double>(comboWait) / comboCount : 0.0;
        outputFile << "\n--- COMBO Statistics ---\n";
        outputFile << "COMBO Cars = " << comboCount << " | COMBO Avg TS = " << comboAvgTS
                   << " timesteps | COMBO Avg WT = " << comboAvgWT << " timesteps\n";
    }

    if (bonusRescueEnabled)
    {
        double avgRemoteWait = remoteCount > 0 ? static_cast<double>(remoteWait) / remoteCount : 0.0;
        double avgRemoteTravel = remoteCount > 0 ? static_cast<double>(remoteTravel) / remoteCount : 0.0;
        double rbUtilization = Percent(ownedRescueBays.GetTotalBusyTime(), totalTime * ownedRescueBays.Count());
        outputFile << "\n--- Rescue Unit Statistics ---\n";
        outputFile << "Remote Cars = " << remoteCount << " | Avg Remote Wait = " << avgRemoteWait
                   << " timesteps | Avg Travel Time = " << avgRemoteTravel
                   << " timesteps | RB Utilization = " << rbUtilization << "%\n";
    }

    return outputFile.good();
}
