#include "common.h"

/* Stores 3 in the moby halfword at +0x74. */
void func_L01_00494FE0(u8 *moby) {
    *(s16 *)(moby + 0x74) = 3;
}
