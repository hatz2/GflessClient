#pragma once

#include <cstdint>

class TStringItem
{
public:
    char *string; //0x0000
    uint32_t object; //0x0004 Pointer to TObject linked to this entry item
}; //Size: 0x0008
static_assert(sizeof(TStringItem) == 0x8, "Incorrect size for TStringItem");
