#ifndef FREE_WU_LIST_H
#define FREE_WU_LIST_H
#include "LinkedQueue.h"
#include "WashBay.h"
class Free_WU_List : public LinkedQueue<WashBay*>
{
public:
    int Count() const {
        int n = 0; Node<WashBay*>* p = frontPtr;
        while (p) { ++n; p = p->getNext(); }
        return n;
    }
    void Print() const {
        Node<WashBay*>* p = frontPtr;
        cout << "Free wash bays:" << endl;
        while (p) { if (p->getItem()) cout << "Bay ID: " << p->getItem()->getID() << endl; p = p->getNext(); }
        cout << "Count: " << Count() << endl;
    }
};
#endif