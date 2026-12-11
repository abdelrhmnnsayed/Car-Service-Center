#ifndef OWNED_BAYS_H
#define OWNED_BAYS_H

#include <iostream>
#include "LinkedQueue.h"

// Queue of every bay of ONE type (B = DiagBay, MechBay, ElecBay or WashBay).
// Center creates each bay once, stores its pointer here, and deletes it at the end.
// Besides ownership, it lets the statistics add up the busy time of the bays of one type.
template <typename B>
class Owned_Bays : public LinkedQueue<B*>
{
public:
    int Count() const
    {
        int count = 0;
        for (Node<B*>* p = this->frontPtr; p != nullptr; p = p->getNext())
            count++;
        return count;
    }

    // Sum of the busy time of all bays in this list (used for bay utilization).
    int GetTotalBusyTime() const
    {
        int total = 0;
        for (Node<B*>* p = this->frontPtr; p != nullptr; p = p->getNext())
            total += p->getItem()->getBusyTime();
        return total;
    }

    B* GetBayAt(int index) const
    {
        if (index < 0)
            return nullptr;

        Node<B*>* current = this->frontPtr;
        for (int i = 0; current != nullptr && i < index; i++)
            current = current->getNext();

        return current != nullptr ? current->getItem() : nullptr;
    }

    // "5 bays: 1, 2, 3, 4, 5"
    void Print() const
    {
        std::cout << Count() << " bays: ";
        for (Node<B*>* p = this->frontPtr; p != nullptr; p = p->getNext())
        {
            std::cout << p->getItem()->getID();
            if (p->getNext() != nullptr)
                std::cout << ", ";
        }
        std::cout << std::endl;
    }

    void PrintDetails() const
    {
        std::cout << Count() << " bays: ";
        for (Node<B*>* p = this->frontPtr; p != nullptr; p = p->getNext())
        {
            p->getItem()->print();
            if (p->getNext() != nullptr)
                std::cout << ", ";
        }
        std::cout << std::endl;
    }
};

#endif
