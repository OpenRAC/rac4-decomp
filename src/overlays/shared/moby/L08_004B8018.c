#include "common.h"
#include "names/level_08.h"

extern s32 func_L01_00591BD8(s32, s32, s32);
extern s32 moby_list;

/* Puts each of the six child mobys listed at pvars+0x10 into state 1. */
void func_L08_004B8018(u8 *moby) {
    s32 *child_index = (s32 *)(*(u8 **)(moby + 0xAC) + 0x10);
    s32 i;

    for (i = 5; i >= 0; i--) {
        func_L01_00591BD8(moby_list + (*child_index << 8), 1, -1);
        child_index++;
    }
}
