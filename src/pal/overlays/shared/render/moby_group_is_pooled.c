/* C adapted from OpenRAC/rac3-decomp func_L01_0043B960. */
#include "common.h"
#include "names/pal/game.h"

extern s32 D_00221540;

s32 moby_group_is_pooled(s32 a0) {
    if (a0 == 0xFF) return 0;
    return a0 >= D_00221540;
}
