#ifndef FINISHED_LIST_H
#define FINISHED_LIST_H
#include "ArrayStack.h"
#include "car.h"
class Finished_List : public ArrayStack<car*>
{
public:
    int Count() const { return top + 1; }
    void Print() const {
        cout << "Finished cars (top first):" << endl;
        for (int i = top; i >= 0; --i) if (items[i]) items[i]->print();
        cout << "Count: " << Count() << endl;
    }
};
#endif