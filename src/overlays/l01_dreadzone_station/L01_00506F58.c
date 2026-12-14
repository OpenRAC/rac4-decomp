#include "common.h"

extern u8 *func_00474DD0(u8 *, s32, s32);
typedef struct { u8 pad[0x3C]; u8 *f3C; } T1;
extern T1 D_002423C0[];

/* scales the speed (0x2C) of the object found for the owner when its type id matches */
void func_L01_00506F58(u8 *arg0) {
    u8 *p;
    s32 a;

    a = *(s32 *)(*(u8 **)(arg0 + 0xAC) + 0x2F8);
    if (arg0[0x2C] == 0xFF || (&D_002423C0[0] + arg0[0x2C])->f3C != arg0) {
        p = 0;
    } else {
        p = func_00474DD0(arg0, a, 0);
    }
    if (p != 0 && *(u8 **)(p + 0x20) != 0) {
        s32 t2;
        s32 t = *(s16 *)(*(u8 **)(p + 0x20) + 0xBC);
        if (t == 0x1087 || t == 0x108C) {
            *(f32 *)(p + 0x2C) = *(f32 *)(p + 0x2C) * 0.66f;
        }
        t2 = *(s16 *)(*(u8 **)(p + 0x20) + 0xBC);
        if (t2 == 0x20AB || t2 == 0x20E3) {
            *(f32 *)(p + 0x2C) = *(f32 *)(p + 0x2C) * 0.2f;
        }
    }
}
