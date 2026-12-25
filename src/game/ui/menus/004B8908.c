#include "common.h"

extern u8 D_003D9370_[];
#define D_003D9370 (D_003D9370_[0])

/* Returns the enabled byte of the options tab with the given index (0x14-byte entries). */
u8 func_004B8908(s32 tab) {
    return *((tab * 0x14) + (u8 *)&D_003D9370);
}
