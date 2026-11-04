
#ifndef SERVICE_H
#define SERVICE_H

class Service
{
public:
    enum ServiceType
    {
        MECHANICAL,
        ELECTRICAL,
        WASH
    };

private:
    ServiceType type;
    int duration;
    Service* next;

public:
    Service(ServiceType t, int d)
    {
        type = t;
        duration = d;
        next = nullptr;
    }

    ServiceType getType() const
    {
        return type;
    }

    int getDuration() const
    {
        return duration;
    }

    Service* getNext() const
    {
        return next;
    }

    void setNext(Service* n)
    {
        next = n;
    }
};

#endif
