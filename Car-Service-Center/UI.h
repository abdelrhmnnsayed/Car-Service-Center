#ifndef UI_H
#define UI_H

#include <iostream>
#include "Center.h"

class UI
{
public:
    void PrintTimestep(const Center& center, int timestep) const
    {
        std::cout << "\n========== TIMESTEP " << timestep << " ==========\n";
        center.PrintAll();
        std::cout << "Terminal cars: "
                  << center.getFinished().Count() + center.getCancelled().Count()
                  << std::endl;
    }

    void PrintSimulationEnd(const Center& center, int timestep, int generatedCars) const
    {
        std::cout << "\n========== SIMULATION ENDED ==========\n";
        std::cout << "Final timestep: " << timestep << std::endl;
        std::cout << "Finished: " << center.getFinished().Count() << std::endl;
        std::cout << "Cancelled: " << center.getCancelled().Count() << std::endl;
        std::cout << "Terminal cars: "
                  << center.getFinished().Count() + center.getCancelled().Count()
                  << " / " << generatedCars << std::endl;
    }
};

#endif
