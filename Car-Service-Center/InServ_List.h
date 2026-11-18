#ifndef INSERV_LIST_H
#define INSERV_LIST_H

#include "priQueue.h"
#include "Car.h"
#include "MechBay.h"
#include "ElecBay.h"
#include "WashBay.h"

class InServ_List : public priQueue<car*>
{
public:
    int Count() const
    {
        int count = 0;
        priNode<car*>* current = head;

        while (current != nullptr)
        {
            count++;
            current = current->getNext();
        }

        return count;
    }

    void Print() const
    {
        priNode<car*>* current = head;
        int priority = 0;

        std::cout << "Cars in service:" << std::endl;

        while (current != nullptr)
        {
            car* currentCar = current->getItem(priority);

            if (currentCar != nullptr)
            {
                std::cout << "[" << currentCar->getCID() << ", ";
                if (currentCar->getMechBay() != nullptr)
                    std::cout << "M" << currentCar->getMechBay()->getID();
                else if (currentCar->getElecBay() != nullptr)
                    std::cout << "E" << currentCar->getElecBay()->getID();
                else if (currentCar->getWashBay() != nullptr)
                    std::cout << "W" << currentCar->getWashBay()->getID();
                else
                    std::cout << "-";
                std::cout << "]" << std::endl;
            }

            current = current->getNext();
        }

        std::cout << "Total cars in service: " << Count() << std::endl;
    }
};

#endif
