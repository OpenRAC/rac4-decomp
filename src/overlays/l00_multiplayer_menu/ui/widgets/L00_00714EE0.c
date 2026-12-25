#include "common.h"

/* Stores the byte at +0x134 and returns 1. */
s32 func_L00_00714EE0(u8 *row, u8 value) {
    *(u8 *)(row + 0x134) = value;
    return 1;
}
