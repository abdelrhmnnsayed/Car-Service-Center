#ifndef FREE_EU_LIST_H
#define FREE_EU_LIST_H

#include "Free_List.h"
#include "ElecBay.h"

class Free_EU_List : public Free_List<ElecBay>
{
public:
    Free_EU_List() : Free_List<ElecBay>("EB free", 'E') {}
};

#endif
