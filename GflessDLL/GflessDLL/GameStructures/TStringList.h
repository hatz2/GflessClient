#pragma once

#include <cstdint>

class TStringList
{
public:
    char pad_0000[16]; //0x0000
    class TStringItem *list; //0x0010
    int32_t size; //0x0014
    int32_t capacity; //0x0018
    char pad_001C[20]; //0x001C
}; //Size: 0x0030
static_assert(sizeof(TStringList) == 0x30, "Incorrect size for TStringList");
