#include "common.h"

/* Returns true when the checkpoint's pvars byte at +0xE is set, which marks it as one the course
   requires. */
s32 func_L02_004CD488(void *moby) {
    return *(u8*)(*(u32*)((u8*)moby + 0xAC) + 14) != 0;
}
