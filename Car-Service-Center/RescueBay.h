#ifndef RESCUE_BAY_H
#define RESCUE_BAY_H

#include <iostream>
#include "Bay.h"
#include "Car.h"

// A rescue bay is occupied for its outbound trip and its return trip.
class RescueBay : public Bay
{
public:
    enum TravelState { FREE, OUTBOUND, RETURNING };

private:
    int speedKmPerTimestep;
    TravelState travelState;
    int eventTime;
    int tripDuration;

public:
    RescueBay(int id, int speed) :
        Bay(id),
        speedKmPerTimestep(speed),
        travelState(FREE),
        eventTime(0),
        tripDuration(0)
    {
    }

    int getSpeedKmPerTimestep() const { return speedKmPerTimestep; }
    TravelState getTravelState() const { return travelState; }
    int getEventTime() const { return eventTime; }
    int getTripDuration() const { return tripDuration; }

    void dispatch(car* currentCar, int timestep, int travelDuration)
    {
        assignedCar = currentCar;
        busySince = timestep;
        travelState = OUTBOUND;
        tripDuration = travelDuration;
        eventTime = timestep + travelDuration;
    }

    void beginReturn(int timestep)
    {
        travelState = RETURNING;
        eventTime = timestep + tripDuration;
    }

    void finishReturn(int timestep)
    {
        if (assignedCar != nullptr)
            busyTime += timestep - busySince;
        assignedCar = nullptr;
        travelState = FREE;
        eventTime = 0;
        tripDuration = 0;
    }

    void print() const
    {
        std::cout << "RB" << ID << " (" << speedKmPerTimestep << " km/timestep, ";
        if (travelState == OUTBOUND)
            std::cout << "outbound to C" << assignedCar->getCID() << ", arrives " << eventTime;
        else if (travelState == RETURNING)
            std::cout << "returning from C" << assignedCar->getCID() << ", free " << eventTime;
        else
            std::cout << "free";
        std::cout << ")";
    }
};

#endif
