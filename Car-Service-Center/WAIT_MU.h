#ifndef WAIT_MU_H
#define WAIT_MU_H

#include "WAIT_List.h"

// Cars waiting for a MB bay.
class WAIT_MU : public WAIT_List
{
public:
    WAIT_MU() : WAIT_List("MB") {}
};

#endif
