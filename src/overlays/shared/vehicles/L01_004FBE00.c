#include "common.h"

/* Returns whether the turret has an owner moby. */
s32 func_L01_004FBE00(s32 unused, u8 *vars) {
    return *(s32 *)(vars + 0x254) != 0;
}
