#ifndef FREE_LIST_H
#define FREE_LIST_H

#include <iostream>
#include "LinkedQueue.h"

// Queue of pointers to the free bays of one type (B = DiagBay, MechBay or ElecBay).
template <typename B>
class Free_List : public LinkedQueue<B*>
{
private:
    const char* label;   // e.g. "MB free"
    char prefix;         // e.g. 'M'

public:
    Free_List(const char* listLabel, char idPrefix) : label(listLabel), prefix(idPrefix) {}

    int Count() const
    {
        int count = 0;
        for (Node<B*>* p = this->frontPtr; p != nullptr; p = p->getNext())
            count++;
        return count;
    }

    // "13 MB free: M14, M11"
    void Print() const
    {
        std::cout << Count() << " " << label << ": ";
        for (Node<B*>* p = this->frontPtr; p != nullptr; p = p->getNext())
        {
            std::cout << prefix << p->getItem()->getID();
            if (p->getNext() != nullptr)
                std::cout << ", ";
        }
        std::cout << std::endl;
    }
};

#endif
