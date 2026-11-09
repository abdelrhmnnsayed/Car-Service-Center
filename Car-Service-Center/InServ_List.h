#ifndef INSERV_LIST_H
#define INSERV_LIST_H
#include "priQueue.h"
#include "car.h"
class InServ_List : public priQueue<car*>
{
public:
    int Count() const {
        int n = 0; priNode<car*>* p = head;
        while (p) { ++n; p = p->getNext(); }
        return n;
    }
    void Print() const {
        priNode<car*>* p = head; int priority = 0;
        cout << "Cars in service:" << endl;
        while (p) { car* c = p->getItem(priority); if (c) c->print(); p = p->getNext(); }
        cout << "Count: " << Count() << endl;
    }
};
#endif