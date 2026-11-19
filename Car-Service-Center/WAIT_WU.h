#ifndef WAIT_WU_H
#define WAIT_WU_H

#include "WAIT_List.h"

// Cars waiting for a WB bay.
class WAIT_WU : public WAIT_List
{
public:
    WAIT_WU() : WAIT_List("WB") {}
};

#endif
