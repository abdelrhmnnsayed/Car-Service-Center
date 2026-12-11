#ifndef IDLE_LIST_H
#define IDLE_LIST_H

#include <iostream>
#include "LinkedQueue.h"
#include "Car.h"

// Cars that have not arrived yet, kept sorted by arrival time (VT).
class IDLE_List : public LinkedQueue<car*>
{
public:
    // Inserts a car in its VT position (ties go after existing cars with the same VT).
    bool InsertCar(car* newCar)
    {
        if (newCar == nullptr)
            return false;

        Node<car*>* newNode = new Node<car*>(newCar);

        if (frontPtr == nullptr)
        {
            frontPtr = newNode;
            backPtr = newNode;
            return true;
        }

        if (newCar->getVT() < frontPtr->getItem()->getVT())
        {
            newNode->setNext(frontPtr);
            frontPtr = newNode;
            return true;
        }

        Node<car*>* current = frontPtr;
        while (current->getNext() != nullptr &&
               current->getNext()->getItem()->getVT() <= newCar->getVT())
            current = current->getNext();

        newNode->setNext(current->getNext());
        current->setNext(newNode);

        if (newNode->getNext() == nullptr)
            backPtr = newNode;

        return true;
    }

    int Count() const
    {
        int count = 0;
        for (Node<car*>* p = frontPtr; p != nullptr; p = p->getNext())
            count++;
        return count;
    }

    // True if at least one non-remote car is still waiting in IDLE.
    bool HasNormalCar() const
    {
        for (Node<car*>* p = frontPtr; p != nullptr; p = p->getNext())
        {
            if (!p->getItem()->isRemote())
                return true;
        }
        return false;
    }

    // Prints only the first 15 cars: "512 cars: [C43, 90, 82] ..."
    void Print() const
    {
        std::cout << Count() << " cars: ";
        int printed = 0;
        for (Node<car*>* p = frontPtr; p != nullptr && printed < 15; p = p->getNext())
        {
            std::cout << p->getItem() << " ";
            printed++;
        }
        std::cout << std::endl;
    }
};

#endif
