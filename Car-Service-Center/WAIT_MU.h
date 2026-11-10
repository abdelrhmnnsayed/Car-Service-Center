#ifndef WAIT_MU_H
#define WAIT_MU_H

#include "LinkedQueue.h"
#include "Car.h"

class WAIT_MU : public LinkedQueue<car*>
{
public:
    int GetTotalServiceTime() const
    {
        int total = 0;
        Node<car*>* current = frontPtr;
        while (current != nullptr)
        {
            car* currentCar = current->getItem();
            if (currentCar != nullptr)
                total += currentCar->getTotalServiceDuration();
            current = current->getNext();
        }
        return total;
    }

    void Print() const
    {
        Node<car*>* current = frontPtr;
        std::cout << "Mechanical waiting cars:" << std::endl;

        while (current != nullptr)
        {
            car* currentCar = current->getItem();

            if (currentCar != nullptr)
            {
                currentCar->print();
                Service* nextService = nullptr;

                if (currentCar->getNextService(nextService) && nextService != nullptr)
                {
                    std::cout << "  Next service duration: "
                              << nextService->getDuration() << std::endl;
                }
            }

            current = current->getNext();
        }

        std::cout << "Total cars waiting: " << Count() << std::endl;
        std::cout << "Total remaining service duration: "
                  << GetTotalServiceTime() << std::endl;
    }

    int Count() const
    {
        int count = 0;
        Node<car*>* current = frontPtr;
        while (current != nullptr)
        {
            count++;
            current = current->getNext();
        }
        return count;
    }
};

#endif