#ifndef FREE_DU_LIST_H
#define FREE_DU_LIST_H

#include "Free_List.h"
#include "DiagBay.h"

class Free_DU_List : public Free_List<DiagBay>
{
public:
    Free_DU_List() : Free_List<DiagBay>("Diag Bays", 'D') {}
};

#endif
