/* cflags: @divpad -ffast-math */
#include "common.h"

extern void func_L01_004D9A80(u8 *);
extern void func_00473A88(u8 *, s32, s32);
extern f32 func_L01_004D98B0(u8 *);
extern s32 func_L01_00626740(void *, u8 *);
extern s32 func_L00_005A00F8(void);
extern s32 func_004E2038(s32, s32, u8 *, s32);
extern s32 func_004E2118(s32, s32, u8 *, void *, s32);
extern void func_004757A0(f32 *, f32, f32);
extern void func_L01_004D96A0(u8 *, s32, f32);
extern void func_L01_004D94D0(u8 *, s32);
extern void func_004E1A58(u8 *, s32);

extern s32 D_0021DDB4;

typedef struct {
    s32 f0[4];
    s32 f10[4];
    s32 f20[4];
    u8 pad30[8];
    u8 f38;
    u8 pad39;
    s16 f3A;
    f32 f3C;
    s32 f40;
} L01_4D9288_Vars;

void func_L01_004D9288(u8 *arg0) {
    L01_4D9288_Vars *s0 = *(L01_4D9288_Vars **)(arg0 + 0xAC);

    switch (arg0[0x20]) {
    case 0:
        func_L01_004D9A80(arg0);
        func_00473A88(arg0, 1, -1);
        break;
    case 1: {
        f32 f20 = func_L01_004D98B0(arg0);
        s32 i;

        f20 = (f20 < 1.0f) ? f20 : 1.0f;
        f20 = (f20 > 0.0f) ? f20 : 0.0f;

        for (i = 0; i < 4; i++) {
            if (s0->f0[i] != -1 && s0->f10[i] != -1 && s0->f20[i] != -1 &&
                (s0->f38 != 0 || f20 <= 0.0f || f20 >= 1.0f) &&
                f20 != s0->f3C) {
                f32 rate;
                f32 step;
                if (func_L01_00626740(NULL, arg0) == 0) {
                    if (func_L00_005A00F8() != 0 || D_0021DDB4 == 1) {
                        s0->f40 = func_004E2038(0, 0x114, arg0, 0x1BE5);
                    } else {
                        s0->f40 = func_004E2118(0, 4, arg0, arg0 + 0x10, 0x1BE5);
                    }
                }
                rate = (s0->f3A > 0) ? (f32)s0->f3A : 180.0f;
                step = __builtin_fabsf(f20 - s0->f3C);
                step /= rate;
                step = (step > 0.0003f) ? step : 0.0003f;
                func_004757A0(&s0->f3C, f20, step);
                func_L01_004D96A0(arg0, i, s0->f3C);
                func_L01_004D94D0(arg0, i);
            } else {
                func_004E1A58(arg0, 1);
            }
        }
        break;
    }
    }
}
