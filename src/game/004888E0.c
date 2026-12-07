#include "common.h"

extern void *func_004765F0();

// Stores seven floats into the record func_004765F0 returns; 1 on success, 0 without a record.
s32 func_004888E0(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g) {
    u8 *p = (u8 *)func_004765F0();

    if (p == 0) {
        return 0;
    }
    *(f32 *)(p + 0xB0) = a;
    *(f32 *)(p + 0xB4) = b;
    *(f32 *)(p + 0x9C) = c;
    *(f32 *)(p + 0xA0) = d;
    *(f32 *)(p + 0xA4) = e;
    *(f32 *)(p + 0xA8) = f;
    *(f32 *)(p + 0xAC) = g;
    return 1;
}
