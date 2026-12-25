#include "common.h"
/* Returns 1.0 when the object is in state 3, else 0.0. */
f32 func_L01_00492D08(void *moby) {
    f32 result;

    result = 0.0f;
    if ((*(u8 *)((u8 *)(moby) + 0x20)) == 3) {
        result = 1.0f;
    }
    return result;
}
