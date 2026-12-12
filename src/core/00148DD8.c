/* cflags: -fno-opt-stack */
#include "common.h"

extern f32 D_001A02C0[];
extern f32 D_001A02E0[];
extern f32 D_001A02F8[];

typedef union {
    f32 f;
    s32 i;
} FI;

f32 func_00148DD8(f32 x) {
    FI v;
    s32 i;
    f32 *c;
    f32 r;

    v.i = *(s32 *)&x;
    if (v.f <= D_001A02C0[6]) {
        v.f = D_001A02C0[6];
    }
    if (D_001A02C0[3] < v.f) {
        if (D_001A02C0[2] < v.f) {
            if (D_001A02C0[1] < v.f) {
                i = 0;
            } else {
                i = 1;
            }
        } else {
            i = 2;
        }
    } else {
        i = 3;
        if (v.f <= D_001A02C0[4]) {
            i = 4;
            if (v.f <= D_001A02C0[5]) {
                i = 5;
            }
        }
    }
    v.f = v.f * D_001A02E0[i];
    c = D_001A02F8 + i * 6;
    r = *c++;
    r *= v.f;
    r += *c++;
    r *= v.f;
    r += *c++;
    r *= v.f;
    r += *c++;
    r *= v.f;
    r += *c++;
    r *= v.f;
    r += *c;
    return r;
}
