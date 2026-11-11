#ifndef IDLE_LIST_H
#define IDLE_LIST_H

#include "LinkedQueue.h"
#include "Car.h"

class IDLE_List : public LinkedQueue<car*>
{
public:
    // Used when inserting/rescheduling a car while preserving VT order.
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
        {
            current = current->getNext();
        }

        newNode->setNext(current->getNext());
        current->setNext(newNode);

        if (newNode->getNext() == nullptr)
            backPtr = newNode;

        return true;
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

    void Print() const
    {
        Node<car*>* current = frontPtr;
        int printed = 0;

        std::cout << "IDLE cars in VT order (first 15):" << std::endl;

        while (current != nullptr && printed < 15)
        {
            car* currentCar = current->getItem();

            if (currentCar != nullptr)
            {
                currentCar->print();
                printed++;
            }

            current = current->getNext();
        }

        std::cout << "Total IDLE cars: " << Count() << std::endl;
    }
};

#endif
