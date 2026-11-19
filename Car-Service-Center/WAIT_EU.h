#ifndef WAIT_EU_H
#define WAIT_EU_H

#include "WAIT_List.h"

// Cars waiting for a EB bay.
class WAIT_EU : public WAIT_List
{
public:
    WAIT_EU() : WAIT_List("EB") {}
};

#endif
