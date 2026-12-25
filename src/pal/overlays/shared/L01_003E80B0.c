/* cflags: @divpad */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Vars {
    u8 pad0[0x21];
    u8 x21;
    u8 pad22;
    u8 x23;
    u8 pad24[0x20];
    s32 x44;
} Vars;

typedef struct Moby {
    u8 pad0[0x10];
    u128 pos;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x10];
    u128 mtx[3];
} Moby;

f32 D_00220E4C = 0;
f32 D_L01_00220E50 = 0;
extern u8 D_003A4B10[];

extern s32 func_0047F640(s32);
extern void func_L01_003E7E70(Moby *m, void *fx, s32 n, u128 *v, s32 a, s32 b, s32 c1, s32 c2, s32 d,
                              f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00454328(f32, f32);

void func_L01_003E80B0(Moby *m) {
    u128 v[4];
    Vars *s;
    s32 max;
    f32 ratio;
    f32 scale;
    s32 c1;
    s32 c2;
    f32 k;
    u128 *mt;
    u128 *d;

    max = 0x21;
    mt = m->mtx;
    d = v;
    d[0] = mt[2];
    d[1] = mt[0];
    d[2] = mt[1];
    d[3] = m->pos;
    s = m->vars;
    if (s->x23 <= max) {
        ratio = (f32)s->x23 / (f32)max;
    } else {
        ratio = 1.0f;
    }
    c1 = 0x597B98;
    c2 = 0x162A3C;
    scale = s->x23 / 33.0f;
    if (s->x44 == 2) {
        c1 = c2 = func_0047F640(0);
    }
    if (s->x21 != 0) {
        func_L01_003E7E70(m, D_003A4B10, 3, v, 0x45, 2, c1, c2, 0x10,
                          0.7f, 2.5f, scale, ratio, 5.0f, 1.25f, 1.75f);
    }
    k = 0.017453292f;
    D_00220E4C = func_00454328(D_00220E4C, func_00472EB8(1.0f, 2.0f) * k);
    D_L01_00220E50 = func_00454328(D_L01_00220E50, func_00472EB8(-1.0f, -3.0f) * k);
}
