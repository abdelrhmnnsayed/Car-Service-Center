#ifndef BONUS_LISTS_H
#define BONUS_LISTS_H

#include <iostream>
#include "LinkedQueue.h"
#include "priQueue.h"
#include "Car.h"
#include "RescueBay.h"

// VIP cars ready for diagnosis, ordered by VIP priority (highest first).
class VIP_REDY_List : public priQueue<car*>
{
public:
    int Count() const { return priQueue<car*>::Count(); }

    void Print() const
    {
        int priority = 0;
        std::cout << Count() << " VIP REDY: ";
        for (priNode<car*>* p = head; p != nullptr; p = p->getNext())
            std::cout << p->getItem(priority) << " ";
        std::cout << std::endl;
    }
};

// VIP cars waiting for a service unit (or COMBO), ordered by VIP priority.
class VIP_WAIT_List : public priQueue<car*>
{
private:
    const char* label;

public:
    VIP_WAIT_List(const char* listLabel) : label(listLabel) {}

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
            car* c = p->getItem(priority);
            std::cout << "[C" << c->getCID() << ", " << c->getNextServiceDuration() << "] ";
        }
        std::cout << std::endl;
    }
};

// Remote cars waiting for an available rescue bay (FCFS).
class RMOT_List : public LinkedQueue<car*>
{
public:
    int Count() const
    {
        int count = 0;
        for (Node<car*>* p = frontPtr; p != nullptr; p = p->getNext())
            count++;
        return count;
    }

    void Print() const
    {
        std::cout << Count() << " RMOT: ";
        for (Node<car*>* p = frontPtr; p != nullptr; p = p->getNext())
            std::cout << p->getItem() << " ";
        std::cout << std::endl;
    }
};

// Remote cars currently being reached by a travelling rescue bay.
// Priority = -(arrival timestep), so the earliest arriving rescue bay is at the front.
class RESC_TRVL_List : public priQueue<car*>
{
public:
    int Count() const { return priQueue<car*>::Count(); }

    void Print() const
    {
        int priority = 0;
        std::cout << Count() << " Rescues in Travel: ";
        for (priNode<car*>* p = head; p != nullptr; p = p->getNext())
        {
            car* c = p->getItem(priority);
            std::cout << "[C" << c->getCID() << ", ";
            if (c->getRescueBay() != nullptr)
                std::cout << "R" << c->getRescueBay()->getID();
            else
                std::cout << "-";
            std::cout << "] ";
        }
        std::cout << std::endl;
    }
};

#endif
