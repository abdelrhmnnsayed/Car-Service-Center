#ifndef FREE_DU_LIST_H
#define FREE_DU_LIST_H
#include "LinkedQueue.h"
#include "DaigBay.h"
class Free_DU_List : public LinkedQueue<DiagBay*>
{
public:
    int Count() const {
        int n = 0; Node<DiagBay*>* p = frontPtr;
        while (p) { ++n; p = p->getNext(); }
        return n;
    }
    void Print() const {
        Node<DiagBay*>* p = frontPtr;
        cout << "Free diagnosis bays:" << endl;
        while (p) { if (p->getItem()) cout << "Bay ID: " << p->getItem()->getID() << endl; p = p->getNext(); }
        cout << "Count: " << Count() << endl;
    }
};
#endif