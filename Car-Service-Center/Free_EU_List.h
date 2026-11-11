#ifndef FREE_EU_LIST_H
#define FREE_EU_LIST_H
#include "LinkedQueue.h"
#include "ElecBay.h"
class Free_EU_List : public LinkedQueue<ElecBay*>
{
public:
    int Count() const {
        int n = 0; Node<ElecBay*>* p = frontPtr;
        while (p) { ++n; p = p->getNext(); }
        return n;
    }
    void Print() const {
        Node<ElecBay*>* p = frontPtr;
        cout << "Free electrical bays:" << endl;
        while (p) { if (p->getItem()) cout << "Bay ID: " << p->getItem()->getID() << endl; p = p->getNext(); }
        cout << "Count: " << Count() << endl;
    }
};
#endif