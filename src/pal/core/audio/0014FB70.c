/* cflags: @divpad */
#include "common.h"

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;

typedef struct PointTable {
    s32 unk0;
    Vec2f *f4;
    Vec2f *f8;
    s32 unkC;
    Vec2f *f10;
    Vec2f *f14;
    s32 f18;
    s32 *f1C;
} PointTable;

/* Add the complex product of the selected and reference points, scaled by the
 * inverse squared length of the reference point, to the base coordinates. */
void func_0014FB70__pal(PointTable **tabs, s32 n, s32 *idx, Vec2f *out)
{
    Vec2f p;
    Vec2f *base;
    Vec2f *src;
    Vec2f *point;
    Vec2f *q;
    f32 inv;
    s32 i;
    s32 found;

    base = &tabs[n]->f4[idx[0]];
    out->x = base->x;
    out->y = base->y;
    found = 0;
    for (i = 0; i < tabs[n]->f18; i++) {
        if (tabs[n]->f1C[i] == idx[0]) {
            found = 1;
            break;
        }
    }
    if (found == 1) {
        src = tabs[n]->f14;
    } else {
        src = tabs[n]->f10;
    }
    point = src + idx[1];
    p.x = point->x;
    p.y = point->y;
    q = &tabs[n]->f8[idx[0]];
    inv = q->x * q->x + q->y * q->y;
    inv = 1.0f / inv;
    out->x += inv * (p.x * q->x - p.y * q->y);
    out->y += inv * (p.y * q->x + p.x * q->y);
}
