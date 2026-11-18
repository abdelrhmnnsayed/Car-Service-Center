#ifndef FREE_MU_LIST_H
#define FREE_MU_LIST_H
#include "LinkedQueue.h"
#include "MechBay.h"
class Free_MU_List : public LinkedQueue<MechBay*>
{
public:
    int Count() const {
        int n = 0; Node<MechBay*>* p = frontPtr;
        while (p) { ++n; p = p->getNext(); }
        return n;
    }
    void Print() const {
        Node<MechBay*>* p = frontPtr;
        cout << "Free mechanical bays:" << endl;
        while (p) { if (p->getItem()) cout << "M" << p->getItem()->getID() << " "; p = p->getNext(); }
        cout << endl;
        cout << "Count: " << Count() << endl;
    }
};
#endif