
#ifndef SERVICE_H
#define SERVICE_H

#include <iostream>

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

    void print() const
    {
        std::cout << "Service type: ";

        switch (type)
        {
        case MECHANICAL: std::cout << "Mechanical"; break;
        case ELECTRICAL: std::cout << "Electrical"; break;
        case WASH: std::cout << "Wash"; break;
        }

        std::cout << " | Duration: " << duration << std::endl;
    }
};

#endif
