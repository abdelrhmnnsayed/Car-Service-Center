#ifndef MECH_BAY_H
#define MECH_BAY_H

#include "Bay.h"

// Mechanical bay: serves one car at a time.
class MechBay : public Bay
{
public:
    MechBay(int id) : Bay(id) {}

    void print() const
    {
        std::cout << "M" << ID;
    }
};

#endif
