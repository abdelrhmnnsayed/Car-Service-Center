#ifndef WAIT_LIST_H
#define WAIT_LIST_H

#include <iostream>
#include "LinkedQueue.h"
#include "Car.h"

// Base of the three waiting lists (FCFS queues of cars waiting for a service).
class WAIT_List : public LinkedQueue<car*>
{
private:
    const char* label;   // "MB", "EB" or "WB"

public:
    WAIT_List(const char* listLabel) : label(listLabel) {}

    int Count() const
    {
        int count = 0;
        for (Node<car*>* p = frontPtr; p != nullptr; p = p->getNext())
            count++;
        return count;
    }

    // Total time of the service each waiting car is waiting FOR (its next service).
    // Flexible-sequence cars join the list where this total is smallest.
    int GetTotalServiceTime() const
    {
        int total = 0;
        for (Node<car*>* p = frontPtr; p != nullptr; p = p->getNext())
            total += p->getItem()->getNextServiceDuration();
        return total;
    }

    // "20 MB cars waiting: [C74, 9] [C30, 15]"  ([CarID, next service time])
    void Print() const
    {
        std::cout << Count() << " " << label << " cars waiting: ";
        for (Node<car*>* p = frontPtr; p != nullptr; p = p->getNext())
        {
            car* c = p->getItem();
            std::cout << "[C" << c->getCID() << ", " << c->getNextServiceDuration() << "] ";
        }
        std::cout << std::endl;
    }
};

#endif
