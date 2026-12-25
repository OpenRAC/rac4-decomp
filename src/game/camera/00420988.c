#include "common.h"

s32 D_0021E570 = 0;

/* Returns the word at this index of the table that starts at D_0021E570. */
s32 func_00420988(s32 index)
{
    return *(s32 *)((u32)&D_0021E570 + ((u32)index << 2));
}
