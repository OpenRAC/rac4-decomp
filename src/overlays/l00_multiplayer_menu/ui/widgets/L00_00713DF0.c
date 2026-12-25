#include "common.h"

/* Stores a width, turns on fitting and returns 1. */
s32 func_L00_00713DF0(u8 *list, f32 width) {
    *(f32 *)(list + 0x54) = width;
    *(s32 *)(list + 0x50) = 1;
    return 1;
}
