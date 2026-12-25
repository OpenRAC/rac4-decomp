#include "common.h"

/* Adds one to the moby's state timer (the halfword at 0x6A). */
void func_L01_004AD6E8(u8 *moby) {
    *(u16 *)(moby + 0x6A) += 1;
}
