
#ifndef CAR_H
#define CAR_H

#include <iostream>
#include "Service.h"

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

    CarStatus status;
    SequenceType sequenceType;
    Service* serviceHead;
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
        status = IDLE;
        sequenceType = SS;
        serviceHead = nullptr;
        diagBay = nullptr;
        mechBay = nullptr;
        elecBay = nullptr;
        washBay = nullptr;
    }

    ~car()
    {
        Service* current = serviceHead;

        while (current != nullptr)
        {
            Service* temp = current;
            current = current->getNext();
            delete temp;
        }
    }

    int getCID() const
    {
        return CID;
    }

    int getPT() const
    {
        return PT;
    }

    int getVT() const
    {
        return VT;
    }

    int getDD() const
    {
        return DD;
    }

    CarStatus getStatus() const
    {
        return status;
    }

    SequenceType getSequenceType() const
    {
        return sequenceType;
    }

    Service* getServiceHead() const
    {
        return serviceHead;
    }

    void setStatus(CarStatus s)
    {
        status = s;
    }

    void setSequenceType(SequenceType s)
    {
        sequenceType = s;
    }

    void addService(Service::ServiceType type, int duration)
    {
        Service* newService = new Service(type, duration);

        if (serviceHead == nullptr)
        {
            serviceHead = newService;
        }
        else
        {
            Service* current = serviceHead;

            while (current->getNext() != nullptr)
            {
                current = current->getNext();
            }

            current->setNext(newService);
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

        cout << " | Sequence: "
            << (sequenceType == SS ? "SS" : "FS")
            << endl;
    }

    void printServices() const
    {
        Service* current = serviceHead;

        while (current != nullptr)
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

            cout << " | Duration: " << current->getDuration() << endl;

            current = current->getNext();
        }
    }

    DiagBay* getDiagBay() const
    {
        return diagBay;
    }

    void setDiagBay(DiagBay* bay)
    {
        diagBay = bay;
    }

    MechBay* getMechBay() const
    {
        return mechBay;
    }

    void setMechBay(MechBay* bay)
    {
        mechBay = bay;
    }

    ElecBay* getElecBay() const
    {
        return elecBay;
    }

    void setElecBay(ElecBay* bay)
    {
        elecBay = bay;
    }

    WashBay* getWashBay() const
    {
        return washBay;
    }

    void setWashBay(WashBay* bay)
    {
        washBay = bay;
    }

};

#endif
