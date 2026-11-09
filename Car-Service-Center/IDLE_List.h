
#ifndef IDLE_LIST_H
#define IDLE_LIST_H

#include "LinkedQueue.h"
#include "car.h"

class IDLE_List : public LinkedQueue<car*>
{
public:

//This function to be used only when a car is rescheduled but when adding normally we will use enqueue O(1) 

    bool InsertCar(car* newCar)
    {
        if (newCar == nullptr)
            return false;

        Node<car*>* newNode = new Node<car*>(newCar);

        // the list is empty
        if (frontPtr == nullptr)
        {
            frontPtr = newNode;
            backPtr = newNode;
            return true;
        }

        // new car arrives before the first car
        if (newCar->getVT() < frontPtr->getItem()->getVT())
        {
            newNode->setNext(frontPtr);
            frontPtr = newNode;
            return true;
        }

        // not first 
        Node<car*>* current = frontPtr;

        while (current->getNext() != nullptr && current->getNext()->getItem()->getVT() <= newCar->getVT())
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

        cout << "IDLE cars in VT order:" << endl;

        while (current != nullptr)
        {
            car* currentCar = current->getItem();

            if (currentCar != nullptr)
            {
                cout << "CID: " << currentCar->getCID()
                     << " | VT: " << currentCar->getVT() << endl;
            }

            current = current->getNext();
        }

        cout << "Total IDLE cars: " << Count() << endl;
    }
};

#endif
