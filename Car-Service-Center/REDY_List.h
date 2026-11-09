#ifndef REDY_LIST_H
#define REDY_LIST_H
#include "LinkedQueue.h"
#include "car.h"
class REDY_List : public LinkedQueue<car*>
{
public:
    int Count() const {
        int n = 0; Node<car*>* p = frontPtr;
        while (p) { ++n; p = p->getNext(); }
        return n;
    }
    void Print() const {
        Node<car*>* p = frontPtr;
        cout << "REDY cars:" << endl;
        while (p) { if (p->getItem()) p->getItem()->print(); p = p->getNext(); }
        cout << "Count: " << Count() << endl;
    }
};
#endif