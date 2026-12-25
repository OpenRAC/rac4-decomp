#include "common.h"

s32 func_L01_003D0B20(u8 *a0);

/* Returns 1.0 when the trigger's done test passes, else 0.0. */
f32 func_L01_003D09C8(u8 *a0) {
    if (!func_L01_003D0B20(a0)) {
        return 0.0f;
    }
    return 1.0f;
}
