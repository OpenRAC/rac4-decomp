#include "common.h"

extern u8 D_003D9528_[];
#define D_003D9528 (D_003D9528_[0])

/* Returns the enabled byte of the tab with the given index on the second options page. */
u8 func_004BA600(s32 tab) {
    return *((tab * 0x14) + (u8 *)&D_003D9528);
}
