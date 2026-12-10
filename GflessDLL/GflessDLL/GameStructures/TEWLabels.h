#pragma once

#include "tlbswidget.h"

class TEWLabels : public TLBSWidget
{
public:
    char pad_0024[108]; //0x0024
}; //Size: 0x0090
static_assert(sizeof(TEWLabels) == 0x90, "Incorrect size for TEWLabels");
