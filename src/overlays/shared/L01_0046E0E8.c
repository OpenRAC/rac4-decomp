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

f32 D_002218E4 = 0;
f32 D_002218E8 = 0;
f32 D_002218EC = 0;
f32 D_002218F0 = 0;

extern void func_004E9498(void *, void *, u128 *, f32, f32, s32, f32, f32, s32);
extern s32 func_L01_00635CA8(void *, u128 *, void *, Obj *, void *, Mob *, s32, s32, s32, s32, f32);

void func_L01_0046E0E8(Mob *arg0, void *arg1, u128 arg2) {
    u128 v[1];
    Obj *o;
    u128 *pv = v;

    v[0] = arg2;
    o = arg0->xAC;

    func_004E9498(arg1, o->x20, pv, D_002218E8, D_002218E4, o->x44,
                  D_002218F0 * 0.016666668f, D_002218EC * 0.00027777778f, 0);
    o->x30 = func_L01_00635CA8(arg1, pv, o->x20, o, o->x10, arg0, 1, 0, 0, 0, D_002218EC * 0.00027777778f);
}
