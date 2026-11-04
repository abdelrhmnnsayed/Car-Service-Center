
#ifndef IDLE_LIST_H
#define IDLE_LIST_H

#include "LinkedQueue.h"
#include "car.h"

class IDLE_List : public LinkedQueue<car*>
{
public:
    bool InsertCar(car* newCar)
    {
        if (newCar == nullptr)
            return false;

        Node<car*>* newNode = new Node<car*>(newCar);

        // Case 1: The list is empty
        if (frontPtr == nullptr)
        {
            frontPtr = newNode;
            backPtr = newNode;
            return true;
        }

        // Case 2: The new car arrives before the first car
        if (newCar->getVT() < frontPtr->getItem()->getVT())
        {
            newNode->setNext(frontPtr);
            frontPtr = newNode;
            return true;
        }

        // Case 3: Find the correct position
        Node<car*>* current = frontPtr;

        while (current->getNext() != nullptr &&
            current->getNext()->getItem()->getVT() <= newCar->getVT())
        {
            current = current->getNext();
        }

        newNode->setNext(current->getNext());
        current->setNext(newNode);

        // Update the rear pointer if inserted at the end
        if (newNode->getNext() == nullptr)
            backPtr = newNode;

        return true;
    }
};

#endif
