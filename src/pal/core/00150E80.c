/* cflags: -fno-opt-stack @divpad */
#include "common.h"

typedef struct Type1 {
    u8 unk0[0x2C];
    f32 f2C;
    f32 f30;
    u8 unk34[8];
    f32 f3C;
    f32 f40;
    u8 unk44[0x28];
    f32 f6C;
    f32 f70;
} Type1;

typedef struct Type2 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC[1];
} Type2;

typedef struct Type4 {
    f32 f0;
    f32 f4;
} Type4;

typedef struct Type3 {
    f32 f0;
    f32 f4;
    Type4 f8;
    f32 f10;
    s32 f14[1];
} Type3;

extern f32 D_001A3A38[];
extern f32 D_001A3A58[];
extern f32 func_00147E20(f32 x);
extern void func_0014F900__pal(f32 x, s32 *src, s32 *dst, s32 n, void *arg);

void func_00150E80__pal(Type1 *a0, Type2 *a1, void *a2, Type3 *out) {
    f32 lo;
    f32 hi;
    f32 cur;
    f32 rate;
    f32 res;
    f32 t;
    s32 bit;
    s32 idx;
    s32 sel;
    Type4 *s;

    s = &out->f8;
    lo = a0->f6C;
    hi = a0->f70;
    bit = a1->f4 & 8;
    idx = a1->f4 - bit;
    if (idx >= 8) {
        idx = 0;
    }
    s->f4 = D_001A3A38[idx];
    if (bit == 0) {
        out->f4 = hi;
    } else {
        out->f4 = s->f4;
    }
    s->f0 = func_00147E20(5.075174f - (f32)a1->f8 * 0.01174797f);
    t = 8000.0f / s->f0;
    t = t * a0->f2C * a0->f3C + a0->f30;
    s->f0 = 8000.0f / t;
    if (s->f0 < 8.0f) {
        s->f0 = 8.0f;
    }
    if (s->f0 > 160.0f) {
        s->f0 = 160.0f;
    }
    cur = s->f0;
    rate = s->f4;
    if (cur <= lo * 1.25f && lo * 0.8f <= cur) {
        res = (lo + cur) * 0.5f;
    } else {
        if (rate < hi) {
            res = lo;
            rate = hi;
        } else {
            res = cur;
        }
        if (res < 30.0f && rate * res * 0.5f < 1.0f) {
            res = lo < cur ? cur : lo;
        }
    }
    out->f0 = res;
    sel = a1->f0;
    if (sel >= 64) {
        sel = 0;
    }
    out->f10 = D_001A3A58[sel];
    func_0014F900__pal(s->f4, a1->fC, out->f14, 12, a2);
    s->f4 = s->f4 * a0->f40;
}
