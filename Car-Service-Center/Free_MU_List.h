#ifndef FREE_MU_LIST_H
#define FREE_MU_LIST_H

#include "Free_List.h"
#include "MechBay.h"

class Free_MU_List : public Free_List<MechBay>
{
public:
    Free_MU_List() : Free_List<MechBay>("MB free", 'M') {}
};

#endif
