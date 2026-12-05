#include "common.h"

// Return 0.0f when the linked object's +0x18 is below arg0's +0x18, else arg2.
f32 func_L41_003BD898(u8 *arg0, u8 *arg1, f32 arg2) {
    s32 t;
    f32 r;

    t = *(s32 *)(arg1 + 0x20);
    if (!(*(f32 *)((u8 *)t + 0x18) < *(f32 *)(arg0 + 0x18))) {
        t = 0;
    } else {
        t = 1;
    }
    r = 0.0f;
    if (!(t & 0xFF)) {
        r = arg2;
    }
    return r;
}
