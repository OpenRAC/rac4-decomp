#include "common.h"

typedef struct {
    u8 pad0[0x60];
    s32 f60;
    u8 pad64[0x58];
    s16 fBC;
} Type1;

typedef struct {
    u8 pad0[0x74];
    s32 f74;
    u8 pad78[0x178];
    Type1 *f1F0[1];
} Type2;

typedef struct {
    u8 pad0[9];
    u8 f9;
} Type3;

extern Type2 D_0023BF00[];
extern f32 func_00454328(f32 angle, f32 step);
extern f32 func_00454158(f32 angle);
extern u32 func_00454480(u32 color, u32 target, f32 blend);
extern void func_0046D258(void *, s32, void *);
extern Type3 *func_L00_006195F0__pal(void *pos, s32 a1, s32 color, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3,
                                s32 s0, s32 s1, f32 f12, f32 f13, f32 f14);

static inline f32 noise(s32 seed)
{
    s32 h = seed ^ (seed << 13);

    return 1.0f - (f32)((h * (h * h * 0x3D73 + 0xC0AE5) + 0x5208DD0D) & 0x7FFFFFFF) * 9.31322575e-10f;
}

/* Blend moby index's colour between color and target (0 picks 0x60606060/0x20202020) by the sine of an angle
 * stepped from D_0023BF00[0].f74 % count; if its fBC is 10, spawn a particle at its bone 1 with that sine as alpha. */
void func_L00_00597628(s32 index, s32 count, u32 color, u32 target)
{
    f32 angle;
    Type1 *moby;
    Type3 *p;
    f32 buf[4];
    f32 *pos;

    angle = func_00454328((f32)(D_0023BF00[0].f74 % count) / count * 2.0f * 3.14159274f - 3.14159274f,
                          noise(index * count) * 3.14159274f);
    moby = D_0023BF00[0].f1F0[index];
    moby->f60 = func_00454480(color ? color : 0x60606060, target ? target : 0x20202020,
                              (func_00454158(angle) + 1.0f) * 0.5f);
    if (moby->fBC == 10) {
        pos = buf;
        func_0046D258(moby, 1, pos);
        p = func_L00_006195F0__pal(pos, 0, (s32)((func_00454158(angle) + 1.0f) * 0.5f * 112.0f) << 24 | 0x202080,
                              -1, 1, 2, 0, -1, 0, 0, 8400.0f, 0.1f, 1.0f);
        if (p != NULL) {
            p->f9 = 0x30;
        }
    }
}
