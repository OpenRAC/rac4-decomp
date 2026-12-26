/* cflags: @divpad */
#include "common.h"
#include "names/pal/levels.h"

typedef struct Rect {
    f32 v[8];
} Rect;

/* GIF sprite-strip emitter: a tag, then four qwords (texture and screen corner, top and bottom) for every
 * 512 units of the strip's width. rc holds the texture corners: top left, top right, bottom left, bottom right. */
void screen_layer_draw_strip(u64 **pp, s32 x0, s32 y0, s32 x1, s32 y1, Rect *rc) {
    f32 uv0[4];
    f32 duv0[4];
    f32 uv1[4];
    f32 duv1[4];
    f32 scale;
    s32 n;
    s32 step;
    s32 i;
    s32 x;
    s32 u;
    s32 v;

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
        u = (s32)uv0[0];
        v = (s32)uv0[1];
        *(*pp)++ = (u64)u | ((u64)v << 16);
        *(*pp)++ = (u64)x | ((u64)y0 << 16);
        u = (s32)uv1[0];
        v = (s32)uv1[1];
        *(*pp)++ = (u64)u | ((u64)v << 16);
        *(*pp)++ = (u64)x | ((u64)y1 << 16);
        x += step;
        uv0[0] += duv0[0];
        uv0[1] += duv0[1];
        uv1[0] += duv1[0];
        uv1[1] += duv1[1];
    }
}
