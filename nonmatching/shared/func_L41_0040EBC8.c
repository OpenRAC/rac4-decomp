/* Not matching yet: BYTES 12/420 (tools/try_func.py func_L41_0040EBC8 --diff). Not part of the build. */
/* cflags: -O2 -G8 -fno-gcse */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    f32 f10;
    u8 f14;
} Type1;

extern s32 func_00540020(s32);
extern void func_005C2048(s32, f32, f32);
extern f32 func_L00_005E99A0(f32, f32, f32);
extern s32 func_L00_0069DC48(s32);
extern s32 func_L00_0069DC90(void);
extern s32 func_L41_0040E4E8(s32, s32);
extern Type1 D_00375B50[][4];
extern s32 D_00381550[];
extern f32 D_00381568[];
s32 D_002212B0[4] __attribute__((section(".sdata"))) = {6, 9, 8, 7};

void func_L41_0040EBC8(s32 arg0) {
    s32 i;
    s32 *base;
    f32 *scale;
    s32 old;
    s32 idx;
    f32 f;
    f32 step;

    old = func_L00_0069DC90();
    step = 0.15f;
    func_L00_0069DC48(arg0);
    idx = func_00540020(arg0);
    scale = &D_00381568[idx];
    base = &D_00381550[idx];
    for (i = 0; i < 4; i++) {
        if (func_L41_0040E4E8(arg0, i) == 0 && D_00375B50[arg0][i].f14 != 0) {
            D_00375B50[arg0][i].f10 += step;
            if (D_00375B50[arg0][i].f10 >= 2.0f) {
                D_00375B50[arg0][i].f10 = 0.0f;
                D_00375B50[arg0][i].f14 = 0;
            }
            f = D_00375B50[arg0][i].f10;
            if (!(f < 1.0f)) {
                f = 2.0f - f;
            }
            f = func_L00_005E99A0(*scale, 0.15f, f);
            func_005C2048(*base + D_002212B0[i], f, f * 1.33333f);
        }
    }
    func_L00_0069DC48(old);
}
