#include <cstdlib>
#include "Center.h"

Center::Center() :
    vipReadyCars("VIP REDY"),
    vipWaitingMechanical("VIP MB"),
    vipWaitingElectrical("VIP EB"),
    vipWaitingWash("VIP WB"),
    waitingCombo("COMBO"),
    vipWaitingCombo("VIP COMBO")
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
    comboRequestCount = 0;
    comboCompletedCount = 0;
    comboServiceTime = 0;
    remoteRequestCount = 0;
    remoteCompletedCount = 0;
    remoteWaitingTotal = 0;
    remoteTravelTotal = 0;
    activeRescueTrips = 0;
    vipCarCount = 0;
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
    ui.PrintTimestep(idleCars, earlyCars, lateCars, readyCars,
                     vipReadyCars,
                     freeDiagnosisBays, diagnosisCars,
                     waitingMechanical, waitingElectrical, waitingWash,
                     vipWaitingMechanical, vipWaitingElectrical, vipWaitingWash,
                     waitingCombo, vipWaitingCombo, remoteCars,
                     freeMechanicalBays, freeElectricalBays, freeWashBays,
                     freeRescueBays, ownedRescueBays,
                     inServiceCars, cancelledCars, finishedCars, timestep);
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

void Center::Simulate(UI& ui, bool interactive)
{
    bool pause = interactive;

    if (!interactive)
        ui.PrintSilentStart();

    while (terminalCars < totalCars || activeRescueTrips > 0)
    {
        timestep++;

        // Remote arrivals and rescue trips are handled before the regular appointment pipeline.
        MoveArrivedCars();
        FinishRescues();
        AssignRemoteCars();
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
