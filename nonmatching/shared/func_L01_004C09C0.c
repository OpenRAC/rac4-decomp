/* Not matching yet: BYTES 9/432 (tools/try_func.py func_L01_004C09C0 --diff). Not part of the build. */
/* cflags: -mno-split-addresses -ffast-math */
#include "common.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x2C8];
    f32 f2C8;
    u8 pad2CC[0x334 - 0x2CC];
    s32 f334;
    u8 pad338[0x33C - 0x338];
    s32 f33C;
    u8 pad340[0x498 - 0x340];
    f32 f498;
    union { s32 w; s16 h[2]; } f49C;
    u8 pad4A0[0x4BD - 0x4A0];
    u8 f4BD;
    u8 pad4BE[0x4DD - 0x4BE];
    u8 f4DD;
    u8 pad4DE[0x4E0 - 0x4DE];
    u128 f4E0;
} Vars_4C09C0;

typedef struct {
    u8 pad0[0x10];
    union { u128 q; f32 f[4]; } pos;
    u8 pad20[0x74 - 0x20];
    s16 f74;
    u8 pad76[0xAC - 0x76];
    Vars_4C09C0 *fAC;
} Moby_4C09C0;

extern float D_00222BFC[];
extern s32 func_L00_005E60D0(s32, s32);
extern f32 func_L00_005E6118(f32, f32);
extern void func_L01_005A8A28(u8 *obj);
extern s32 func_L01_005B4FE8(void *object, s32 arg1, s32 arg2);

void func_L01_004C09C0(Moby_4C09C0 *moby) {
    Vars_4C09C0 *v = moby->fAC;
    s32 a;
    s32 b;
    s32 i;

    v->f4E0 = moby->pos.q;
    func_L01_005A8A28((u8 *)moby);
    v->f334 = 0;
    v->f33C = 3;
    a = func_L00_005E60D0(0, 4);
    b = func_L00_005E60D0(0, 3);
    v->f49C.w = (1 << a) | (1 << (b + 16));
    if (func_L00_005E6118(0.0f, 1.0f) < 0.1f) {
        s32 hi = v->f49C.h[1];
        v->f49C.w = hi << 16;
    }
    {
        s32 lo = v->f49C.h[0];
        s32 hi = v->f49C.h[1];
        moby->f74 = lo | (hi << 5);
    }
    v->f4DD = func_L00_005E6118(0.0f, 1.0f) < 0.1f;
    {
        s32 j = 5;
        while (--j >= 0) {
        }
    }
    v->f4BD = func_L00_005E60D0(1, 2);
    v->f498 = func_L00_005E6118(1.7f, 2.3f);
    v->f2C8 = MIN(moby->pos.f[2] - 10.0f, D_00222BFC[0]);
    for (i = 1; i < 4; i++) {
        func_L01_005B4FE8(moby, i, v->f4BD == i);
    }
}
