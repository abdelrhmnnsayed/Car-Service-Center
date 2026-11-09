#include <iostream>
#include "car.h"
#include "DaigBay.h"
#include "MechBay.h"
#include "ElecBay.h"
#include "WashBay.h"
#include "IDLE_List.h"

using namespace std;

int main()
{
    IDLE_List idle;

    car c1(101, 5, 2, 10);

    DiagBay d1(1);
    MechBay m1(1);
    ElecBay e1(1);
    WashBay w1(1);

    c1.setDiagBay(&d1);
    c1.setMechBay(&m1);
    c1.setElecBay(&e1);
    c1.setWashBay(&w1);

	

    cout << "Diagnostic bay ID: " << c1.getDiagBay()->getID() << endl;
    cout << "Mechanical bay ID: " << c1.getMechBay()->getID() << endl;
    cout << "Electrical bay ID: " << c1.getElecBay()->getID() << endl;
    cout << "Wash bay ID: " << c1.getWashBay()->getID() << endl;

    return 0;
}