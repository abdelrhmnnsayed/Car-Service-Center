#ifndef DIAG_LIST_H
#define DIAG_LIST_H

#include "priQueue.h"
#include "Car.h"
#include "DaigBay.h"

class DIAG_List : public priQueue<car*>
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

        std::cout << "Cars in diagnosis:" << std::endl;

        while (current != nullptr)
        {
            car* currentCar = current->getItem(priority);

            if (currentCar != nullptr)
            {
                std::cout << "[" << currentCar->getCID() << ", ";
                if (currentCar->getDiagBay() != nullptr)
                    std::cout << "D" << currentCar->getDiagBay()->getID();
                else
                    std::cout << "-";
                std::cout << "]" << std::endl;
            }

            current = current->getNext();
        }

        std::cout << "Total cars in diagnosis: " << Count() << std::endl;
    }
};

#endif
