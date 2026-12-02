#ifndef CAR_H
#define CAR_H

#include <iostream>
#include "Service.h"
#include "LinkedQueue.h"

class DiagBay;
class MechBay;
class ElecBay;
class WashBay;

class car
{
public:
    enum CarStatus { IDLE, ERLY, LATE, REDY, DIAG, WAIT, SERV, CNCL, FNSH };
    enum SequenceType { SS, FS };

private:
    // Input data
    int CID;
    int PT;                 // appointment time
    int VT;                 // arrival time
    int DD;                 // diagnosis duration

    // State
    CarStatus status;
    SequenceType sequenceType;
    bool rescheduled;       // true if the car rescheduled its appointment (for statistics)
    bool sequenceAssigned;  // true once diagnosis has set SS/FS (statistics only count those cars)

    // Statistics
    int endTime;            // finish time (FNSH) or cancel time (CNCL)
    int totalServiceTime;   // TS: time spent inside service bays

    // Required services (a list of pointers; services are never copied)
    LinkedQueue<Service*> services;

    // Bay currently used by the car (only one of them is non-null at a time)
    DiagBay* diagBay;
    MechBay* mechBay;
    ElecBay* elecBay;
    WashBay* washBay;

    car(const car&) = delete;     // cars are shared by pointer, never copied
    car& operator=(const car&) = delete;

public:
    car(int id = 0, int pt = 0, int vt = 0, int dd = 0)
    {
        CID = id;
        PT = pt;
        VT = vt;
        DD = dd;

        status = IDLE;
        sequenceType = SS;
        rescheduled = false;
        sequenceAssigned = false;

        endTime = 0;
        totalServiceTime = 0;

        diagBay = nullptr;
        mechBay = nullptr;
        elecBay = nullptr;
        washBay = nullptr;
    }

    ~car()
    {
        Service* current;
        while (services.dequeue(current))
            delete current;
    }

    // Input data
    int getCID() const { return CID; }
    int getPT() const { return PT; }
    int getVT() const { return VT; }
    int getDD() const { return DD; }

    // Early appointment rescheduling: new appointment and arrival time.
    void reschedule(int newPT, int newVT)
    {
        PT = newPT;
        VT = newVT;
        rescheduled = true;
    }
    bool isRescheduled() const { return rescheduled; }

    // State
    CarStatus getStatus() const { return status; }
    void setStatus(CarStatus s) { status = s; }
    SequenceType getSequenceType() const { return sequenceType; }
    bool hasSequenceType() const { return sequenceAssigned; }
    void setSequenceType(SequenceType s)
    {
        sequenceType = s;
        sequenceAssigned = true;
    }

    // Finish / cancel time
    int getEndTime() const { return endTime; }
    void setEndTime(int time) { endTime = time; }

    // Statistics
    // FT = VT + TW + TS, so TW = FT - VT - TS (valid once the car is FNSH or CNCL).
    int getFT() const { return endTime; }
    int getTS() const { return totalServiceTime; }
    int getTW() const { return endTime - VT - totalServiceTime; }
    void addServiceTime(int duration) { totalServiceTime += duration; }

    // Bays
    DiagBay* getDiagBay() const { return diagBay; }
    void setDiagBay(DiagBay* bay) { diagBay = bay; }
    MechBay* getMechBay() const { return mechBay; }
    void setMechBay(MechBay* bay) { mechBay = bay; }
    ElecBay* getElecBay() const { return elecBay; }
    void setElecBay(ElecBay* bay) { elecBay = bay; }
    WashBay* getWashBay() const { return washBay; }
    void setWashBay(WashBay* bay) { washBay = bay; }

    // Services
    void addService(Service::ServiceType type, int duration)
    {
        services.enqueue(new Service(type, duration));
    }

    bool getNextService(Service*& service) { return services.peek(service); }
    bool removeNextService(Service*& service) { return services.dequeue(service); }

    // Duration of the service the car is currently waiting for (0 if none left).
    int getNextServiceDuration()
    {
        Service* next = nullptr;
        if (services.peek(next) && next != nullptr)
            return next->getDuration();
        return 0;
    }

    int getTotalServiceDuration()
    {
        int total = 0;
        LinkedQueue<Service*> tempQueue;
        Service* current;

        while (services.dequeue(current))
        {
            total += current->getDuration();
            tempQueue.enqueue(current);
        }
        while (tempQueue.dequeue(current))
            services.enqueue(current);

        return total;
    }

    void printServices()
    {
        LinkedQueue<Service*> tempQueue;
        Service* current;

        while (services.dequeue(current))
        {
            current->print();
            tempQueue.enqueue(current);
        }
        while (tempQueue.dequeue(current))
            services.enqueue(current);
    }

    void print() const;   // prints [C<CID>, VT, PT] (defined below via operator<<)
};

// Prints a car as [C<CID>, VT, PT], the format used on the output screen.
inline std::ostream& operator<<(std::ostream& out, const car* currentCar)
{
    if (currentCar == nullptr)
        return out << "[null car]";

    return out << "[C" << currentCar->getCID() << ", "
               << currentCar->getVT() << ", "
               << currentCar->getPT() << "]";
}

inline void car::print() const
{
    std::cout << this;
}

#endif
