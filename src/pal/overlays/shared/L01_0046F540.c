#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    u8 x10[0x10];
    u8 x20[0x10];
    s32 x30;
    u8 pad34[0x44 - 0x34];
    s32 x44;
} Obj;

typedef struct {
    u8 pad0[0xAC];
    Obj *xAC;
} Mob;

f32 D_00221994 = 0;
f32 D_00221998 = 0;
f32 D_0022199C = 0;
f32 D_002219A0 = 0;

extern void func_004EA3C8(void *, void *, u128 *, f32, f32, s32, f32, f32, s32);
extern s32 func_L01_0063AC98(void *, u128 *, void *, Obj *, void *, Mob *, s32, s32, s32, s32, f32);

void func_L01_0046F540(Mob *arg0, void *arg1, u128 arg2) {
    u128 v[1];
    Obj *o;
    u128 *pv = v;

    v[0] = arg2;
    o = arg0->xAC;

    func_004EA3C8(arg1, o->x20, pv, D_00221998, D_00221994, o->x44,
                  D_002219A0 * 0.0200000014f, D_0022199C * 0.000400000019f, 0);
    o->x30 = func_L01_0063AC98(arg1, pv, o->x20, o, o->x10, arg0, 1, 0, 0, 0, D_0022199C * 0.000400000019f);
}
