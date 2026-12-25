#include "common.h"

s32 func_L01_00512A48(u8 *a0);

/* Returns 1.0 when func_L01_00512A48 returns non-zero for the argument, else 0.0. */
f32 func_L01_00512A18(u8 *a0) {
    if (!func_L01_00512A48(a0)) {
        return 0.0f;
    }
    return 1.0f;
}
