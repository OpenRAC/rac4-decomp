#include "common.h"

extern void *func_004765F0();

/* Stores seven movement floats (+0x9C to +0xB4) in the motion data of a moby; returns 0 without
   it. */
s32 func_004888E0(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g) {
    u8 *motion = (u8 *)func_004765F0();

    if (motion == 0) {
        return 0;
    }
    *(f32 *)(motion + 0xB0) = a;
    *(f32 *)(motion + 0xB4) = b;
    *(f32 *)(motion + 0x9C) = c;
    *(f32 *)(motion + 0xA0) = d;
    *(f32 *)(motion + 0xA4) = e;
    *(f32 *)(motion + 0xA8) = f;
    *(f32 *)(motion + 0xAC) = g;
    return 1;
}
