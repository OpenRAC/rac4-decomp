#include "common.h"

extern u8 D_0020B9C0[];

/* When streaming is ready, stores a value in the pending halfword for stream 'index'. */
void func_00439B00(u32 value, s32 index)
{
    if (*(u32 *)D_0020B9C0 & 1)
        *(u16 *)((u32)D_0020B9C0 + ((u32)index << 1) + 4) = value;
}
