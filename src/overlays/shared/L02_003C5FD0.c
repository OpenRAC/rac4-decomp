/* cflags: @divpad */
/* Ported from func_L02_00310368 in OpenRAC rac3-decomp (src/levels/shared/L02_0030FA80.c at 88d1ecc5f9, GPL-3): the rac3-decomp contributors' C, renamed to rac4's symbols. */
#include "common.h"

typedef struct { f32 f0; f32 f4; } S_E4_00310368;
extern f32 D_00223598;
extern S_E4_00310368 D_0022359C;
extern f32 D_002235A4;
extern f32 D_0023CA60[];

void func_L02_003C5FD0(void *arg0) {
    u8 *p = arg0;
    f32 a = (100.0f - (f32)p[0x3D]) * 2.55f;
    f32 b = (100.0f - (f32)p[0x3E]) * 2.55f;
    f32 z0 = *(f32 *)(p + 0x40) * 1024.0f;
    f32 z1 = *(f32 *)(p + 0x44) * 1024.0f;
    f32 inv;

    D_0022359C.f0 = b;
    D_00223598 = a;
    inv = 1.0f / (z1 - z0);
    D_0022359C.f4 = (b - a) * D_0023CA60[0] * inv;
    D_002235A4 = (a * z1 - b * z0) * inv;
}
