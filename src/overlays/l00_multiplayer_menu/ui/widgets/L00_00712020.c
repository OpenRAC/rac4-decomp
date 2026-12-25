#include "common.h"

/* Stores the image index and returns 1. */
s32 func_L00_00712020(void *widget, s32 image) {
    *(s32*)((u8*)widget + 0x60) = image; return 0x1;
}
