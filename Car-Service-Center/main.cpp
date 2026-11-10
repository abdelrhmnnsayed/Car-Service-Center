#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Car.h"
#include "Center.h"

using namespace std;

const int CAR_COUNT = 1000; const int MAX_STEPS = 10000;
void ToWait(Center& x, car* c) {
    Service* s = nullptr;
    if (!c->getNextService(s) || !s) { c->setStatus(car::FNSH); x.getFinished().push(c); return; }
    c->setStatus(car::WAIT);
    if (s->getType() == Service::MECHANICAL) x.getWAITMU().enqueue(c);
    else if (s->getType() == Service::ELECTRICAL) x.getWAITEU().enqueue(c);
    else x.getWAITWU().enqueue(c);
}
int main() {
    srand(static_cast<unsigned int>(time(nullptr)));
    Center x; car* cars[CAR_COUNT];
    DiagBay db[5] = {DiagBay(1),DiagBay(2),DiagBay(3),DiagBay(4),DiagBay(5)};
    MechBay mb[6] = {MechBay(1),MechBay(2),MechBay(3),MechBay(4),MechBay(5),MechBay(6)};
    ElecBay eb[4] = {ElecBay(1),ElecBay(2),ElecBay(3),ElecBay(4)};
    WashBay wb[3] = {WashBay(1),WashBay(2),WashBay(3)};
    for(int i=0;i<5;i++) x.getFreeDUBays().enqueue(&db[i]);
    for(int i=0;i<6;i++) x.getFreeMUBays().enqueue(&mb[i]);
    for(int i=0;i<4;i++) x.getFreeEUBays().enqueue(&eb[i]);
    for(int i=0;i<3;i++) x.getFreeWUBays().enqueue(&wb[i]);
    int vt=8;
    for(int i=0;i<CAR_COUNT;i++){
        int pt = vt + (rand()%15) - 7;
        cars[i]=new car(i+1,pt,vt,3+(rand()%8)); vt+=1+(rand()%3);
        int n=1+rand()%3;
        for(int j=0;j<n;j++) cars[i]->addService(static_cast<Service::ServiceType>(rand()%3),3);
        x.getIDLE().enqueue(cars[i]);
    }
    int t=0, terminal=0;
    while(terminal<CAR_COUNT && t<MAX_STEPS){
        ++t;
        for(int i=0;i<30;i++){
            car* c=nullptr; if(!x.getIDLE().peek(c)||!c||c->getVT()>t) break;
            x.getIDLE().dequeue(c);
            if(c->getVT()<c->getPT()){
                c->setStatus(car::ERLY);
                x.getERLY().enqueue(c,c->getPT());
            }
            else if(c->getVT()>c->getPT()){
                c->setStatus(car::LATE);
                x.getLATE().enqueue(c);
            }
            else{
                c->setStatus(car::REDY);
                x.getREDY().enqueue(c);
            }
        }
        for(int i=0;i<3;i++){
            car* c=nullptr; int p=0;
            if(x.getERLY().dequeue(c,p)&&c){c->setStatus(car::REDY);x.getREDY().enqueue(c);}
            if(x.getLATE().dequeue(c)&&c){c->setStatus(car::REDY);x.getREDY().enqueue(c);}
        }
        for(int i=0;i<5;i++){
            DiagBay* b=nullptr; car* c=nullptr;
            if(!x.getFreeDUBays().dequeue(b)) break;
            if(!x.getREDY().dequeue(c)){x.getFreeDUBays().enqueue(b);break;}
            b->assignCar(c);c->setDiagBay(b);c->setStatus(car::DIAG);x.getDIAG().enqueue(c,-(t+3));
        }
        while(!x.getDIAG().isEmpty()){
            car* c=nullptr;int p=0;if(!x.getDIAG().peek(c,p)||p < -t)break;
            x.getDIAG().dequeue(c,p);if(!c)continue;
            DiagBay* b=c->getDiagBay();if(b){b->releaseCar();c->setDiagBay(nullptr);x.getFreeDUBays().enqueue(b);} ToWait(x,c);
        }
        for(int i=0;i<4;i++){
            int choice=rand()%3;car* c=nullptr;Service* s=nullptr;bool started=false;
            for(int a=0;a<3&&!started;a++){
                int k=(choice+a)%3;
                if(k==0){MechBay* b=nullptr;if(x.getWAITMU().peek(c)&&x.getFreeMUBays().peek(b)){x.getWAITMU().dequeue(c);x.getFreeMUBays().dequeue(b);b->assignCar(c);c->setMechBay(b);started=true;}}
                else if(k==1){ElecBay* b=nullptr;if(x.getWAITEU().peek(c)&&x.getFreeEUBays().peek(b)){x.getWAITEU().dequeue(c);x.getFreeEUBays().dequeue(b);b->assignCar(c);c->setElecBay(b);started=true;}}
                else {WashBay* b=nullptr;if(x.getWAITWU().peek(c)&&x.getFreeWUBays().peek(b)){x.getWAITWU().dequeue(c);x.getFreeWUBays().dequeue(b);b->assignCar(c);c->setWashBay(b);started=true;}}
                if(started){c->getNextService(s);c->setStatus(car::SERV);x.getInService().enqueue(c,-(t+3));}
            }
        }
        while(!x.getInService().isEmpty()){
            car* c=nullptr;int p=0;if(!x.getInService().peek(c,p)||p < -t)break;
            x.getInService().dequeue(c,p);if(!c)continue;
            Service* s=nullptr;if(c->removeNextService(s))delete s;
            if(c->getMechBay()){MechBay* b=c->getMechBay();b->releaseCar();c->setMechBay(nullptr);x.getFreeMUBays().enqueue(b);}
            if(c->getElecBay()){ElecBay* b=c->getElecBay();b->releaseCar();c->setElecBay(nullptr);x.getFreeEUBays().enqueue(b);}
            if(c->getWashBay()){WashBay* b=c->getWashBay();b->releaseCar();c->setWashBay(nullptr);x.getFreeWUBays().enqueue(b);}
            Service* next=nullptr;if(c->getNextService(next))ToWait(x,c);else{c->setStatus(car::FNSH);x.getFinished().push(c);terminal++;}
        }
        if(rand()%4==0){car* c=nullptr;if(x.getLATE().CancelRandomCar(c)&&c){c->setStatus(car::CNCL);x.getCancelled().push(c);terminal++;}}
        if(t%25==0) cout<<"Timestep "<<t<<" | Finished "<<x.getFinished().Count()<<" | Cancelled "<<x.getCancelled().Count()<<" | IDLE "<<x.getIDLE().Count()<<endl;
    }
    cout<<"Simulation ended at timestep "<<t<<endl;
    cout<<"Finished: "<<x.getFinished().Count()<<" | Cancelled: "<<x.getCancelled().Count()<<" | Generated: "<<CAR_COUNT<<endl;
    x.PrintAll();
    for(int i=0;i<CAR_COUNT;i++) delete cars[i];
    return 0;
}
