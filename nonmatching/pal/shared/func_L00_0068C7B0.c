/* cflags: @divpad */
/* Not matched: PAL SCES_532.85.
 * BYTES 15/452 (13 words differ).
 * Only the loop register allocation differs: retail keeps x in a0, x|y0<<16 in a2
 * and the mfc1 result in a3, ours uses a1/a3/a0. Needs the @divpad profile.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_0068C7B0 nonmatching/pal/shared/func_L00_0068C7B0.c --diff
 */
#include "common.h"

typedef struct Rect {
    f32 v[8];
} Rect;

/* GIF sprite-strip emitter: a tag, then four qwords per segment of the strip. */
void func_L00_0068C7B0(u64 **pp, s32 x0, s32 y0, s32 x1, s32 y1, Rect *rc) {
    f32 uv0[4];
    f32 duv0[4];
    f32 uv1[4];
    f32 duv1[4];
    f32 scale;
    s32 n;
    s32 step;
    s32 i;
    s32 x;

    x1 -= x0;
    n = x1 >> 9;
    step = x1 / n;
    scale = 1.0f / (f32)n;
    uv0[0] = rc->v[0];
    uv0[1] = rc->v[1];
    duv0[0] = (rc->v[2] - rc->v[0]) * scale;
    duv0[1] = (rc->v[3] - rc->v[1]) * scale;
    uv1[0] = rc->v[4];
    uv1[1] = rc->v[5];
    duv1[0] = (rc->v[6] - rc->v[4]) * scale;
    duv1[1] = (rc->v[7] - rc->v[5]) * scale;
    *(*pp)++ = (u64)(((n + 1) * 2) | 0x8000) | 0x2400000000000000ULL;
    *(*pp)++ = 0x5353;
    x = x0;
    for (i = 0; i <= n; i++) {
        *(*pp)++ = ((u64)(s32)uv0[1] << 16) | (u64)(s32)uv0[0];
        *(*pp)++ = (u64)x | ((u64)y0 << 16);
        *(*pp)++ = ((u64)(s32)uv1[1] << 16) | (u64)(s32)uv1[0];
        *(*pp)++ = (u64)x | ((u64)y1 << 16);
        x += step;
        uv0[0] += duv0[0];
        uv0[1] += duv0[1];
        uv1[0] += duv1[0];
        uv1[1] += duv1[1];
    }
}
