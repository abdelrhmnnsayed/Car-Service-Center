#ifndef VIP_WAIT_LIST_H
#define VIP_WAIT_LIST_H

#include <iostream>
#include "priQueue.h"
#include "Car.h"

// VIP cars are ordered by how long they have waited in this stage.
class VIP_Wait_List : public priQueue<car*>
{
private:
    const char* label;

public:
    explicit VIP_Wait_List(const char* listLabel) : label(listLabel) {}

    void enqueue(car* currentCar, int waitStartedAt)
    {
        priQueue<car*>::enqueue(currentCar, -waitStartedAt);
    }

    int Count() const { return priQueue<car*>::Count(); }

    int GetTotalServiceTime() const
    {
        int total = 0;
        int priority = 0;
        for (priNode<car*>* p = head; p != nullptr; p = p->getNext())
            total += p->getItem(priority)->getNextServiceDuration();
        return total;
    }

    void Print() const
    {
        int priority = 0;
        std::cout << Count() << " " << label << " cars waiting: ";
        for (priNode<car*>* p = head; p != nullptr; p = p->getNext())
        {
            car* currentCar = p->getItem(priority);
            std::cout << "[C" << currentCar->getCID() << ", "
                      << currentCar->getNextServiceDuration() << "] ";
        }
        std::cout << std::endl;
    }
};

#endif
