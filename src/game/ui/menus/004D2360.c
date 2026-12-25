#include "common.h"

extern s32 D_31B6B0_[];
#define D_31B6B0 (D_31B6B0_[0])

/* Returns whether the player's difficulty screen is in state 0 or 1, that is, open. */
s32 func_004D2360(s32 arg0) {
    return (u32) *((s32 *)((u32)&D_31B6B0 + (arg0 * 0x1C))) < 2U;
}
