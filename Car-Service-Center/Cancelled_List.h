#ifndef CANCELLED_LIST_H
#define CANCELLED_LIST_H
#include "ArrayStack.h"
#include "Car.h"
class Cancelled_List : public ArrayStack<car*>
{
public:
    int Count() const { return top + 1; }
    void Print() const {
        cout << "Cancelled cars (top first):" << endl;
        for (int i = top; i >= 0; --i) if (items[i]) items[i]->print();
        cout << "Count: " << Count() << endl;
    }
};
#endif