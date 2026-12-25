#include "common.h"

/* Stores the color and returns 1. */
s32 func_L00_00712030(void *widget, s32 color) {
    *(s32*)((u8*)widget + 0x74) = color; return 0x1;
}
