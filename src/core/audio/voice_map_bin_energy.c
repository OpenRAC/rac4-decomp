/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"

extern f32 D_001A02C0[];
extern f32 D_001A02E0[];
extern f32 D_001A02F8[];

typedef union {
    f32 f;
    s32 i;
} FI;

/* Maps x, clamped to a floor, through one of six fifth-degree polynomials chosen by range, after
   scaling it for that range. */
f32 voice_map_bin_energy(f32 energy) {
    FI v;
    s32 range;
    f32 *coeff;
    f32 result;

    v.i = *(s32 *)&energy;
    if (v.f <= D_001A02C0[6]) {
        v.f = D_001A02C0[6];
    }
    if (D_001A02C0[3] < v.f) {
        if (D_001A02C0[2] < v.f) {
            if (D_001A02C0[1] < v.f) {
                range = 0;
            } else {
                range = 1;
            }
        } else {
            range = 2;
        }
    } else {
        range = 3;
        if (v.f <= D_001A02C0[4]) {
            range = 4;
            if (v.f <= D_001A02C0[5]) {
                range = 5;
            }
        }
    }
    v.f = v.f * D_001A02E0[range];
    coeff = D_001A02F8 + range * 6;
    result = *coeff++;
    result *= v.f;
    result += *coeff++;
    result *= v.f;
    result += *coeff++;
    result *= v.f;
    result += *coeff++;
    result *= v.f;
    result += *coeff++;
    result *= v.f;
    result += *coeff;
    return result;
}
