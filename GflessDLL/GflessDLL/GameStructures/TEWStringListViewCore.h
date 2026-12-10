#pragma once

#include "tewlabels.h"

class TEWStringListViewCore : public TEWLabels
{
public:
    char pad_0090[8]; //0x0090
    class TStringList *stringList; //0x0098
    char pad_009C[28]; //0x009C
}; //Size: 0x00B8
static_assert(sizeof(TEWStringListViewCore) == 0xB8, "Incorrect size for TEWStringListViewCore");

