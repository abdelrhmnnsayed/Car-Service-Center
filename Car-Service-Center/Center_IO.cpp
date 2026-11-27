#include <fstream>
#include <iostream>
#include "Center.h"
using namespace std;

bool Center::LoadInputFile(const char* filename)
{
    if (filename == nullptr)
    {
        std::cerr << "Error: input filename is missing.\n";
        return false;
    }

    std::ifstream inputFile("Test cases/" + string(filename));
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

    const int MAX_INPUT_CARS = 1000;

    if (diagCount < 0 || mechCount < 0 || elecCount < 0 || washCount < 0 ||
        washCapacity <= 0 || cancelProbability < 0 || cancelProbability > 100 ||
        rescheduleProbability < 0 || rescheduleProbability > 100 ||
        carCount < 0 || carCount > MAX_INPUT_CARS)
    {
        std::cerr << "Error: input configuration contains an out-of-range value.\n";
        return false;
    }

    int carVT[MAX_INPUT_CARS];
    int carCID[MAX_INPUT_CARS];
    int carPT[MAX_INPUT_CARS];
    int carDD[MAX_INPUT_CARS];

    for (int i = 0; i < carCount; i++)
    {
        if (!(inputFile >> carVT[i] >> carCID[i] >> carPT[i] >> carDD[i]))
        {
            std::cerr << "Error: invalid or incomplete car record.\n";
            return false;
        }

        if (carVT[i] < 0 || carCID[i] < 0 || carPT[i] < 0 || carDD[i] < 0)
        {
            std::cerr << "Error: car records cannot contain negative values.\n";
            return false;
        }

        for (int j = 0; j < i; j++)
        {
            if (carCID[j] == carCID[i])
            {
                std::cerr << "Error: duplicate car ID in input file.\n";
                return false;
            }
        }
    }

    // Create each bay once, register ownership, and place it in its free list.
    for (int i = 1; i <= diagCount; i++)
    {
        DiagBay* bay = new DiagBay(i);
        ownedBays.enqueue(bay);
        freeDiagnosisBays.enqueue(bay);
    }

    for (int i = 1; i <= mechCount; i++)
    {
        MechBay* bay = new MechBay(i);
        ownedBays.enqueue(bay);
        freeMechanicalBays.enqueue(bay);
    }

    for (int i = 1; i <= elecCount; i++)
    {
        ElecBay* bay = new ElecBay(i);
        ownedBays.enqueue(bay);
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
    totalCars = carCount;
    terminalCars = 0;
    timestep = 0;

    // Store each car once in the ownership queue and in IDLE in VT order.
    for (int i = 0; i < carCount; i++)
    {
        car* newCar = new car(carCID[i], carPT[i], carVT[i], carDD[i]);
        newCar->setStatus(car::IDLE);
        ownedCars.enqueue(newCar);
        idleCars.InsertCar(newCar);
    }

    return true;
}

bool Center::WriteOutputFile(const char* filename)
{
    if (filename == nullptr)
    {
        std::cerr << "Error: output filename is missing.\n";
        return false;
    }

    std::ofstream outputFile("Test cases/" + string(filename));
    if (!outputFile.is_open())
    {
        std::cerr << "Error: could not create output file.\n";
        return false;
    }

    const int MAX_OUTPUT_CARS = 1000;
    car* outputCars[MAX_OUTPUT_CARS];
    int outputCount = 0;
    car* currentCar = nullptr;

    while (finishedCars.pop(currentCar) && outputCount < MAX_OUTPUT_CARS)
        outputCars[outputCount++] = currentCar;

    while (cancelledCars.pop(currentCar) && outputCount < MAX_OUTPUT_CARS)
        outputCars[outputCount++] = currentCar;

    // Sort all terminal cars by descending finish/cancellation time.
    for (int i = 0; i < outputCount - 1; i++)
    {
        for (int j = i + 1; j < outputCount; j++)
        {
            if (outputCars[j]->getEndTime() > outputCars[i]->getEndTime())
            {
                car* temp = outputCars[i];
                outputCars[i] = outputCars[j];
                outputCars[j] = temp;
            }
        }
    }

    outputFile << "FT CID PT VT TW TS State\n";
    for (int i = 0; i < outputCount; i++)
    {
        currentCar = outputCars[i];
        char state = currentCar->getStatus() == car::FNSH ? 'F' : 'C';

        outputFile << currentCar->getEndTime() << ' '
                   << currentCar->getCID() << ' '
                   << currentCar->getPT() << ' '
                   << currentCar->getVT() << ' '
                   << currentCar->getTW() << ' '
                   << currentCar->getTS() << ' '
                   << state << '\n';
    }

    // Restore the stacks so writing the output does not alter simulation state.
    for (int i = outputCount - 1; i >= 0; i--)
    {
        if (outputCars[i]->getStatus() == car::FNSH)
            finishedCars.push(outputCars[i]);
        else
            cancelledCars.push(outputCars[i]);
    }

    int totalWait = 0;
    int totalService = 0;
    int rescheduledCount = 0;
    int fsWait = 0;
    int fsCount = 0;
    int ssWait = 0;
    int ssCount = 0;

    for (int i = 0; i < outputCount; i++)
    {
        totalWait += outputCars[i]->getTW();
        totalService += outputCars[i]->getTS();
        if (outputCars[i]->isRescheduled())
            rescheduledCount++;

        if (outputCars[i]->getSequenceType() == car::FS)
        {
            fsWait += outputCars[i]->getTW();
            fsCount++;
        }
        else
        {
            ssWait += outputCars[i]->getTW();
            ssCount++;
        }
    }

    double averageWait = outputCount > 0
        ? static_cast<double>(totalWait) / outputCount : 0.0;
    double fsAverageWait = fsCount > 0
        ? static_cast<double>(fsWait) / fsCount : 0.0;
    double ssAverageWait = ssCount > 0
        ? static_cast<double>(ssWait) / ssCount : 0.0;
    double latencyReduction = ssAverageWait > 0
        ? 100.0 * (ssAverageWait - fsAverageWait) / ssAverageWait : 0.0;
    double averageService = outputCount > 0
        ? static_cast<double>(totalService) / outputCount : 0.0;
    double waitToServiceRatio = totalService > 0
        ? 100.0 * totalWait / totalService : 0.0;
    double cancellationRate = totalCars > 0
        ? 100.0 * cancelledCars.Count() / totalCars : 0.0;
    double reschedulingRate = totalCars > 0
        ? 100.0 * rescheduledCount / totalCars : 0.0;

    int diagnosisBusyTime = 0;
    int mechanicalBusyTime = 0;
    int electricalBusyTime = 0;
    int washBusyTime = 0;
    int diagnosisCount = 0;
    int mechanicalCount = 0;
    int electricalCount = 0;
    int washCount = 0;

    Bay* savedBays[1000];
    int bayCount = 0;
    Bay* currentBay = nullptr;
    while (ownedBays.dequeue(currentBay) && bayCount < 1000)
    {
        savedBays[bayCount++] = currentBay;
        if (dynamic_cast<DiagBay*>(currentBay) != nullptr)
        {
            diagnosisCount++;
            diagnosisBusyTime += currentBay->getBusyTime();
        }
        else if (dynamic_cast<MechBay*>(currentBay) != nullptr)
        {
            mechanicalCount++;
            mechanicalBusyTime += currentBay->getBusyTime();
        }
        else if (dynamic_cast<ElecBay*>(currentBay) != nullptr)
        {
            electricalCount++;
            electricalBusyTime += currentBay->getBusyTime();
        }
    }
    for (int i = 0; i < bayCount; i++)
        ownedBays.enqueue(savedBays[i]);

    WashBay* savedWashBays[1000];
    int savedWashCount = 0;
    WashBay* currentWashBay = nullptr;
    while (ownedWashBays.dequeue(currentWashBay) && savedWashCount < 1000)
    {
        savedWashBays[savedWashCount++] = currentWashBay;
        washCount++;
        washBusyTime += currentWashBay->getBusyTime();
    }
    for (int i = 0; i < savedWashCount; i++)
        ownedWashBays.enqueue(savedWashBays[i]);

    outputFile << "\nStatistics\n";
    outputFile << "Total Simulation Time: " << timestep << '\n';
    outputFile << "Total Cars: " << totalCars << '\n';
    outputFile << "Average Waiting Time (TW): " << averageWait << '\n';
    outputFile << "Average Service Time (TS): " << averageService << '\n';
    outputFile << "Average Wait-to-Service Ratio: " << waitToServiceRatio << "%\n";
    outputFile << "FS Average WT: " << fsAverageWait << '\n';
    outputFile << "SS Average WT: " << ssAverageWait << '\n';
    outputFile << "Latency Reduction: " << latencyReduction << "%\n";
    outputFile << "Cancellation Rate: " << cancellationRate << "%\n";
    outputFile << "Rescheduling Rate: " << reschedulingRate << "%\n";

    double totalTime = timestep > 0 ? timestep : 1;
    outputFile << "Bay Utilization (DB): "
               << (diagnosisCount > 0 ? 100.0 * diagnosisBusyTime / (totalTime * diagnosisCount) : 0.0) << "%\n";
    outputFile << "Bay Utilization (MB): "
               << (mechanicalCount > 0 ? 100.0 * mechanicalBusyTime / (totalTime * mechanicalCount) : 0.0) << "%\n";
    outputFile << "Bay Utilization (EB): "
               << (electricalCount > 0 ? 100.0 * electricalBusyTime / (totalTime * electricalCount) : 0.0) << "%\n";
    outputFile << "Bay Utilization (WB): "
               << (washCount > 0 ? 100.0 * washBusyTime / (totalTime * washCount) : 0.0) << "%\n";

    return outputFile.good();
}