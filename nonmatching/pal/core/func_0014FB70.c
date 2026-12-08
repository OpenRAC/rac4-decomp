/* cflags: @divpad */
/* Not matched: PAL SCES_532.85.
 * BYTES 2/368 (1 words differ).
 * One word: retail computes &src[idx[1]] as addu $v1,$t0,$v1, ours as addu $v1,$v1,$t0 (operand order).
 * Reproduce: python3 tools/check_func.py --version pal func_0014FB70 nonmatching/pal/core/func_0014FB70.c --diff
 */
#include "common.h"

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;

typedef struct Table1 {
    s32 unk0;
    Vec2f *f4;
    Vec2f *f8;
    s32 unkC;
    Vec2f *f10;
    Vec2f *f14;
    s32 f18;
    s32 *f1C;
} Table1;

/* Looks up idx[0] in table n, then adds the product of a selected point and the reciprocal of a
 * reference point to out. */
void func_0014FB70(Table1 **tabs, s32 n, s32 *idx, Vec2f *out) {
    Vec2f p;
    Vec2f *base;
    Vec2f *src;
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
    p.x = src[idx[1]].x;
    p.y = src[idx[1]].y;
    q = &tabs[n]->f8[idx[0]];
    inv = q->x * q->x + q->y * q->y;
    inv = 1.0f / inv;
    out->x += inv * (p.x * q->x - p.y * q->y);
    out->y += inv * (p.y * q->x + p.x * q->y);
}
