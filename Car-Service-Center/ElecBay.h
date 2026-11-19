#ifndef ELEC_BAY_H
#define ELEC_BAY_H

#include "Bay.h"

// Electrical bay: serves one car at a time.
class ElecBay : public Bay
{
public:
    ElecBay(int id) : Bay(id) {}

    void print() const
    {
        std::cout << "E" << ID;
    }
};

#endif
