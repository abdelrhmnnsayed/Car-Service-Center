
#ifndef CAR_H
#define CAR_H

#include <iostream>
#include "Service.h"
#include "LinkedQueue.h"

using namespace std;

class DiagBay;
class MechBay;
class ElecBay;
class WashBay;

class car
{
public:
    enum CarStatus
    {
        IDLE,
        ERLY,
        LATE,
        REDY,
        DIAG,
        WAIT,
        SERV,
        CNCL,
        FNSH
    };

    enum SequenceType
    {
        SS,
        FS
    };

private:
    int CID;
    int PT;
    int VT;
    int DD;
    int endTime;

    CarStatus status;
    SequenceType sequenceType;

    LinkedQueue<Service*> services;

    DiagBay* diagBay;
    MechBay* mechBay;
    ElecBay* elecBay;
    WashBay* washBay;

public:
    car(int id = 0, int pt = 0, int vt = 0, int dd = 0)
    {
        CID = id;
        PT = pt;
        VT = vt;
        DD = dd;
        endTime = 0;

        status = IDLE;
        sequenceType = SS;

        diagBay = nullptr;
        mechBay = nullptr;
        elecBay = nullptr;
        washBay = nullptr;
    }

    ~car()
    {
        Service* current;

        while (services.dequeue(current))
        {
            delete current;
        }
    }

    int getCID() const { return CID; }
    int getPT() const { return PT; }
    int getVT() const { return VT; }
    int getDD() const { return DD; }
    int getEndTime() const { return endTime; }
    void setEndTime(int time) { endTime = time; }

    CarStatus getStatus() const { return status; }
    SequenceType getSequenceType() const { return sequenceType; }

    void setStatus(CarStatus s) { status = s; }
    void setSequenceType(SequenceType s) { sequenceType = s; }

    DiagBay* getDiagBay() const { return diagBay; }
    void setDiagBay(DiagBay* bay) { diagBay = bay; }

    MechBay* getMechBay() const { return mechBay; }
    void setMechBay(MechBay* bay) { mechBay = bay; }

    ElecBay* getElecBay() const { return elecBay; }
    void setElecBay(ElecBay* bay) { elecBay = bay; }

    WashBay* getWashBay() const { return washBay; }
    void setWashBay(WashBay* bay) { washBay = bay; }

    void addService(Service::ServiceType type, int duration)
    {
        Service* newService = new Service(type, duration);
        services.enqueue(newService);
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

    bool getNextService(Service*& service)
    {
        return services.peek(service);
    }

    bool removeNextService(Service*& service)
    {
        return services.dequeue(service);
    }

    void printServices()
    {
        LinkedQueue<Service*> tempQueue;
        Service* current;

        while (services.dequeue(current))
        {
            cout << "Type: ";

            switch (current->getType())
            {
            case Service::MECHANICAL:
                cout << "Mechanical";
                break;

            case Service::ELECTRICAL:
                cout << "Electrical";
                break;

            case Service::WASH:
                cout << "Wash";
                break;
            }

            cout << " | Duration: "
                << current->getDuration() << endl;

            tempQueue.enqueue(current);
        }

        while (tempQueue.dequeue(current))
        {
            services.enqueue(current);
        }
    }

    void print() const
    {
        cout << "Car ID: " << CID
            << " | PT: " << PT
            << " | VT: " << VT
            << " | DD: " << DD
            << " | Status: ";

        switch (status)
        {
        case IDLE: cout << "IDLE"; break;
        case ERLY: cout << "ERLY"; break;
        case LATE: cout << "LATE"; break;
        case REDY: cout << "REDY"; break;
        case DIAG: cout << "DIAG"; break;
        case WAIT: cout << "WAIT"; break;
        case SERV: cout << "SERV"; break;
        case CNCL: cout << "CNCL"; break;
        case FNSH: cout << "FNSH"; break;
        }

        cout << " | Sequence: ";

        if (sequenceType == SS)
            cout << "SS";
        else
            cout << "FS";

        cout << endl;
    }
};

inline ostream& operator<<(ostream& out, const car* currentCar)
{
    if (currentCar == nullptr)
        return out << "(null car)";

    out << "Car ID: " << currentCar->getCID()
        << " | PT: " << currentCar->getPT()
        << " | VT: " << currentCar->getVT()
        << " | DD: " << currentCar->getDD()
        << " | Status: ";

    switch (currentCar->getStatus())
    {
    case car::IDLE: out << "IDLE"; break;
    case car::ERLY: out << "ERLY"; break;
    case car::LATE: out << "LATE"; break;
    case car::REDY: out << "REDY"; break;
    case car::DIAG: out << "DIAG"; break;
    case car::WAIT: out << "WAIT"; break;
    case car::SERV: out << "SERV"; break;
    case car::CNCL: out << "CNCL"; break;
    case car::FNSH: out << "FNSH"; break;
    }

    return out;
}

#endif
