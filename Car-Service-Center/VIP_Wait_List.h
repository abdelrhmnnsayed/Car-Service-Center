#ifndef VIP_WAIT_LIST_H
#define VIP_WAIT_LIST_H

#include <iostream>
#include "LinkedQueue.h"
#include "Car.h"

// VIP cars are served FIFO within their stage; the VIP list itself has priority
// over the corresponding normal-car list.
class VIP_Wait_List : public LinkedQueue<car*>
{
private:
    const char* label;

public:
    explicit VIP_Wait_List(const char* listLabel) : label(listLabel) {}

    int Count() const
    {
        int count = 0;
        for (Node<car*>* p = frontPtr; p != nullptr; p = p->getNext())
            count++;
        return count;
    }

    int GetTotalServiceTime() const
    {
        int total = 0;
        for (Node<car*>* p = frontPtr; p != nullptr; p = p->getNext())
            total += p->getItem()->getNextServiceDuration();
        return total;
    }

    void Print() const
    {
        std::cout << Count() << " " << label << " cars waiting: ";
        for (Node<car*>* p = frontPtr; p != nullptr; p = p->getNext())
        {
            car* currentCar = p->getItem();
            std::cout << "[C" << currentCar->getCID() << ", "
                      << currentCar->getNextServiceDuration() << "] ";
        }
        std::cout << std::endl;
    }
};

#endif
