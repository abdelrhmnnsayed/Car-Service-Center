#include <cmath>
#include <cstdlib>
#include "Center.h"

Center::Center()
    : waitingCombo("COMBO"),
      vipWaitingMechanical("VIP MB"),
      vipWaitingElectrical("VIP EB"),
      vipWaitingWash("VIP WB"),
      vipWaitingCombo("VIP COMBO"),
      freeRescueBays("RB free", 'R')
{
    totalCars = 0;
    terminalCars = 0;
    timestep = 0;
    onTimeCarsThisTimestep = 0;
    onTimeCarsSinceLateRelease = 0;

    WB_Cap = 0;
    Pcancel = 0;
    Presc = 0;
    M = 0;

    Pcombo = 0;
    comboMinDur = 0;
    comboMaxDur = 0;
    bonusVipEnabled = false;
    bonusComboEnabled = false;
    bonusRescueEnabled = false;
}

Center::~Center()
{
    // The lists only hold pointers; the objects are deleted here, exactly once.
    car* currentCar = nullptr;
    while (ownedCars.dequeue(currentCar))
        delete currentCar;

    DiagBay* diagBay = nullptr;
    while (ownedDiagBays.dequeue(diagBay))
        delete diagBay;

    MechBay* mechBay = nullptr;
    while (ownedMechBays.dequeue(mechBay))
        delete mechBay;

    ElecBay* elecBay = nullptr;
    while (ownedElecBays.dequeue(elecBay))
        delete elecBay;

    WashBay* washBay = nullptr;
    while (ownedWashBays.dequeue(washBay))
        delete washBay;

    RescueBay* rescueBay = nullptr;
    while (ownedRescueBays.dequeue(rescueBay))
        delete rescueBay;
}

// ---------------------------------------------------------------- helpers

void Center::CancelCar(car* currentCar)
{
    currentCar->setStatus(car::CNCL);
    currentCar->setEndTime(timestep);
    cancelledCars.push(currentCar);
    terminalCars++;
}

void Center::FinishCar(car* currentCar)
{
    currentCar->setStatus(car::FNSH);
    currentCar->setEndTime(timestep);
    finishedCars.push(currentCar);
    terminalCars++;
}

// ------------------------------------------------------ steps of a timestep

void Center::PrintState(const UI& ui) const
{
    ui.PrintTimestep(idleCars, earlyCars, lateCars, readyCars, vipReadyCars,
                     freeDiagnosisBays, diagnosisCars,
                     waitingMechanical, waitingElectrical, waitingWash, waitingCombo,
                     vipWaitingMechanical, vipWaitingElectrical, vipWaitingWash, vipWaitingCombo,
                     freeMechanicalBays, freeElectricalBays, freeWashBays,
                     inServiceCars, rmotCars, freeRescueBays, travellingRescueCars,
                     cancelledCars, finishedCars,
                     bonusVipEnabled, bonusComboEnabled, bonusRescueEnabled,
                     timestep);
}

void Center::HandleEarlyRescheduling()
{
    if (earlyCars.isEmpty())
        return;

    if (rand() % 100 >= Presc)
        return;

    car* currentCar = nullptr;
    if (!earlyCars.RemoveRandomCar(currentCar) || currentCar == nullptr)
        return;

    // The appointment moves 1 to 10 timesteps later.
    int newPT = currentCar->getPT() + 1 + rand() % 10;

    // The car arrives again after now, and not after its new appointment, so rescheduling
    // never turns an early car into a late one: VT in [timestep + 1, newPT].
    int range = newPT - timestep;
    if (range < 1)
        range = 1;

    int newVT = timestep + 1 + rand() % range;

    currentCar->reschedule(newPT, newVT);
    currentCar->setStatus(car::IDLE);
    idleCars.InsertCar(currentCar);
}

void Center::FinishRescueTravel()
{
    while (!travellingRescueCars.isEmpty())
    {
        car* currentCar = nullptr;
        int arrivalPriority = 0;

        travellingRescueCars.peek(currentCar, arrivalPriority);

        if (arrivalPriority < -timestep)
            break;

        travellingRescueCars.dequeue(currentCar, arrivalPriority);

        RescueBay* bay = currentCar->getRescueBay();
        if (bay != nullptr)
        {
            bay->clearAssignedCar();
            currentCar->setRescueBay(nullptr);
            freeRescueBays.enqueue(bay);
        }

        // Remote cars are not VIP and enter the normal REDY list after rescue.
        currentCar->setStatus(car::REDY);
        readyCars.enqueue(currentCar);
    }
}

void Center::AssignRescueBays()
{
    while (!freeRescueBays.isEmpty() && !rmotCars.isEmpty())
    {
        RescueBay* bay = nullptr;
        car* currentCar = nullptr;

        freeRescueBays.dequeue(bay);
        rmotCars.dequeue(currentCar);

        int travelTime = static_cast<int>(std::ceil(currentCar->getRescueDistance() / bay->getSpeed()));
        if (travelTime < 1)
            travelTime = 1;

        bay->assignCar(currentCar, timestep);
        bay->addBusyTime(travelTime);
        currentCar->setRescueBay(bay);
        currentCar->setRescueWaitTime(timestep - currentCar->getVT());
        currentCar->setRescueTravelTime(travelTime);
        currentCar->setStatus(car::RMOT);

        travellingRescueCars.enqueue(currentCar, -(timestep + travelTime));
    }
}

void Center::Simulate(UI& ui, bool interactive)
{
    bool pause = interactive;

    if (!interactive)
        ui.PrintSilentStart();

    while (terminalCars < totalCars)
    {
        timestep++;

        // The stages of one timestep, in the order of the plan.
        MoveArrivedCars();
        FinishRescueTravel();
        AssignRescueBays();
        MoveEarlyToReady();
        HandleLateCancellation();
        HandleEarlyRescheduling();
        MoveLateToReady();
        AssignReadyToDiagnosis();
        FinishDiagnosis();
        AssignWaitingToBays();
        FinishService();

        if (pause)
        {
            PrintState(ui);
            if (!ui.WaitForNextStep())
                pause = false;
        }
    }

    if (interactive && !pause)
        PrintState(ui);

    // Silent mode prints only its two lines (the end line is printed by main after the output file is written).
    if (interactive)
        ui.PrintSimulationEnd(finishedCars.Count(), cancelledCars.Count(), totalCars, timestep);
}
