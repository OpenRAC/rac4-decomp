#include "common.h"
/* Returns the fraction of health the vehicle has lost, from 0 to 1. */
f32 func_L02_004C3908(void *moby) {
    void *vars;

    vars = (*(void **)((u8 *)(moby) + 0xAC));
    return 1.0f - ((*(f32 *)((u8 *)(vars) + 0x50)) / (f32) (*(s32 *)((u8 *)(vars) + 0x54)));
}
