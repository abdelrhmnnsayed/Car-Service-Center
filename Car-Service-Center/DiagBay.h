#ifndef DIAG_BAY_H
#define DIAG_BAY_H

#include "Bay.h"

// Diagnosis bay: serves one car at a time.
class DiagBay : public Bay
{
public:
    DiagBay(int id) : Bay(id) {}

    void print() const
    {
        std::cout << "D" << ID;
    }
};

#endif
