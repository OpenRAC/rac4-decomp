#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x22];
    u8 x22;
} Vars;

typedef struct {
    u8 pad0[0x10];
    u128 x10;
    u8 pad20[0xAC - 0x20];
    Vars *xAC;
    u8 padB0[0xC0 - 0xB0];
    u128 xC0[3];
} Mob;

extern u8 D_003AB250[];
extern void func_L01_004CAE18(Mob *, void *, s32, u128 *, s32, s32, s32, s32, s32,
                              f32, f32, f32, f32, f32, f32, f32);

void func_L01_004CB058(Mob *arg0) {
    u128 buf[4];
    Vars *v = arg0->xAC;
    s32 max = 33;
    f32 t;

    u128 *p = arg0->xC0;
    u128 *b = buf;

    b[0] = p[2];
    b[1] = arg0->xC0[0];
    b[2] = p[1];
    b[3] = arg0->x10;
    if (v->x22 <= max) {
        t = (f32)v->x22 / (f32)max;
    } else {
        t = 1.0f;
    }
    func_L01_004CAE18(arg0, D_003AB250, 3, buf, 0x45, 2, 0x597B98, 0x162A3C, 0x10,
                      0.7f, 2.5f, (f32)v->x22 / 33.0f, t, 5.0f, 1.25f, 1.75f);
}
