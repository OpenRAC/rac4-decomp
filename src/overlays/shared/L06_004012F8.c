/* cflags: @divpad -ffast-math */
#include "common.h"

extern f32 func_L05_0063C670(u8 *, s32);

/* Reads the value at object+0x10, maps it with (v - 20) / 10 and clamps the result to 0..1. */
f32 func_L06_004012F8(u8 *object) {
    f32 r;
    f32 scale;

    r = func_L05_0063C670(object + 0x10, 0);
    scale = 10.0f;
    r = (r - 20.0f) / scale;
    r = (r < 1.0f) ? r : 1.0f;
    return (r > 0.0f) ? r : 0.0f;
}
