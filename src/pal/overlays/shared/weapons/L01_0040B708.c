#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    u8 x10[0x10];
    u8 x20[0x10];
    s32 x30;
    s32 x34;
    u8 pad38[0x44 - 0x38];
    s32 x44;
} Obj;

typedef struct {
    u8 pad0[0xAC];
    Obj *xAC;
} Mob;

typedef struct {
    u8 pad0[0x1AE0];
    s32 x1AE0;
} Ctx;

f32 D_00221018 = 0;
f32 D_0022101C = 0;
f32 D_00221020 = 0;
f32 D_00221024 = 0;
f32 D_00221028 = 0;
extern s32 D_0021E8A4;

extern void func_004EA3C8(Ctx *, void *, u128 *, f32, f32, s32, f32, f32, s32);
extern s32 func_L01_0063AC98(Ctx *, u128 *, void *, Obj *, void *, Mob *, s32, s32, s32, s32, f32);

void func_L01_0040B708(Mob *arg0, Ctx *arg1, u128 arg2) {
    Obj *o = arg0->xAC;
    u128 v = arg2;
    f32 f = 6.5f;

    if (arg1->x1AE0 != 0) {
        f = D_00221018;
    }
    if (D_0021E8A4 == 1) {
        func_004EA3C8(arg1, o->x20, &v, D_0022101C, f, o->x44, D_00221028 * 0.0200000014f,
                      D_00221020 * 0.000400000019f, 0);
    } else {
        func_004EA3C8(arg1, o->x20, &v, D_0022101C, f, o->x44, D_00221024 * 0.0200000014f,
                      D_00221020 * 0.000400000019f, 0);
    }
    o->x34 = func_L01_0063AC98(arg1, &v, o->x20, o, o->x10, arg0, 1, 0, 0, 0,
                               D_00221020 * 0.000400000019f);
}
