#include "common.h"

/* Stores the row color and returns 1. */
s32 func_L00_00714EF0(void *row, s32 color) {
    *(s32*)((u8*)row + 0x130) = color; return 0x1;
}
