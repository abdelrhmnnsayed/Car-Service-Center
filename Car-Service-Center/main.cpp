#include <iostream>
#include <cstdlib>
#include <ctime>
#include "car.h"
#include "DaigBay.h"
#include "MechBay.h"
#include "ElecBay.h"
#include "WashBay.h"
#include "IDLE_List.h"

using namespace std;

int main()
{
    srand(static_cast<unsigned int>(time(nullptr)));

    IDLE_List idle;

    // Initial cars have already sorted VT values, so use enqueue.
    car c1(101, 5, 10, 10);
    car c2(102, 6, 20, 10);
    car c3(103, 4, 30, 10);

    idle.enqueue(&c1);
    idle.enqueue(&c2);
    idle.enqueue(&c3);

    cout << "After normal enqueue:" << endl;
    idle.Print();

    // A rescheduled car may need to be inserted between existing VTs.
    car c4(104, 7, 15, 10);
    idle.InsertCar(&c4);

    cout << endl << "After InsertCar for a rescheduled car:" << endl;
    idle.Print();

    return 0;
}
