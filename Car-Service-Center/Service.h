#ifndef SERVICE_H
#define SERVICE_H

#include <iostream>

// One required service of a car: its type and duration.
class Service
{
public:
    enum ServiceType { MECHANICAL, ELECTRICAL, WASH, COMBO };

private:
    ServiceType type;
    int duration;

public:
    Service(ServiceType t, int d) : type(t), duration(d) {}

    ServiceType getType() const { return type; }
    int getDuration() const { return duration; }

    void print() const
    {
        std::cout << "Service type: ";
        switch (type)
        {
        case MECHANICAL: std::cout << "Mechanical"; break;
        case ELECTRICAL: std::cout << "Electrical"; break;
        case WASH:       std::cout << "Wash"; break;
        case COMBO:      std::cout << "COMBO"; break;
        }
        std::cout << " | Duration: " << duration << std::endl;
    }
};

#endif
