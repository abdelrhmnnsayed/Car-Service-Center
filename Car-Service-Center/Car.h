#ifndef CAR_H
#define CAR_H

#include <iostream>
#include "Service.h"
#include "LinkedQueue.h"

class DiagBay;
class MechBay;
class ElecBay;
class WashBay;
class RescueBay;

class car
{
public:
    enum CarStatus { IDLE, ERLY, LATE, REDY, DIAG, WAIT, SERV, CNCL, FNSH, RMOT };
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

    // Bay currently used by the car (only one of them is non-null at a time, except COMBO)
    DiagBay* diagBay;
    MechBay* mechBay;
    ElecBay* elecBay;
    WashBay* washBay;
    RescueBay* rescueBay;

    // Bonus data
    bool vip;
    int vipLevel;
    bool combo;
    int comboDuration;
    bool remote;
    double rescueDistance;
    int rescueWaitTime;
    int rescueTravelTime;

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
        rescueBay = nullptr;

        vip = false;
        vipLevel = 0;
        combo = false;
        comboDuration = 0;
        remote = false;
        rescueDistance = 0.0;
        rescueWaitTime = 0;
        rescueTravelTime = 0;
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
    RescueBay* getRescueBay() const { return rescueBay; }
    void setRescueBay(RescueBay* bay) { rescueBay = bay; }

    // Bonus accessors
    bool isVIP() const { return vip; }
    int getVIPLevel() const { return vipLevel; }
    void setVIP(int level)
    {
        vip = true;
        vipLevel = level;
    }
    int getVIPPriority() const { return vipLevel * 100000 - VT; }

    bool isCombo() const { return combo; }
    int getComboDuration() const { return comboDuration; }
    void setCombo(int duration)
    {
        combo = true;
        comboDuration = duration;
    }

    bool isRemote() const { return remote; }
    double getRescueDistance() const { return rescueDistance; }
    void setRemote(double distance)
    {
        remote = true;
        rescueDistance = distance;
    }
    int getRescueWaitTime() const { return rescueWaitTime; }
    void setRescueWaitTime(int waitTime) { rescueWaitTime = waitTime; }
    int getRescueTravelTime() const { return rescueTravelTime; }
    void setRescueTravelTime(int travelTime) { rescueTravelTime = travelTime; }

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
        if (combo)
            return comboDuration;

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

    // (Sama, feature 10) True if the car still has at least one service of this type.
    // The queue is walked with a temporary queue and every service is put back in the
    // same order, so the car's service list is not changed.
    bool hasServiceOfType(Service::ServiceType type)
    {
        bool found = false;
        LinkedQueue<Service*> tempQueue;
        Service* current;

        while (services.dequeue(current))
        {
            if (current->getType() == type)
                found = true;
            tempQueue.enqueue(current);
        }
        while (tempQueue.dequeue(current))
            services.enqueue(current);

        return found;
    }

    // (Sama, feature 10) Makes the FIRST service of this type the car's next service.
    // The other services keep their old order behind it. Used for FS cars, so the service
    // at the front is the one the car is waiting for in its waiting list.
    // If the car has no service of this type, the list is left as it was.
    void moveServiceToFront(Service::ServiceType type)
    {
        LinkedQueue<Service*> others;     // every service except the chosen one, in order
        Service* chosen = nullptr;
        Service* current;

        while (services.dequeue(current))
        {
            if (chosen == nullptr && current->getType() == type)
                chosen = current;         // the first service of this type
            else
                others.enqueue(current);
        }

        if (chosen != nullptr)
            services.enqueue(chosen);     // the chosen service goes first
        while (others.dequeue(current))
            services.enqueue(current);    // then the others, in their old order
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
