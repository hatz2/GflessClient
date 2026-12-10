#pragma once

#include "tewstringlistview.h"

class TEWListView : public TEWStringListView
{
public:
    char pad_00B8[24]; //0x00B8
}; //Size: 0x00D0
static_assert(sizeof(TEWListView) == 0xD0, "Incorrect size for TEWListView");
