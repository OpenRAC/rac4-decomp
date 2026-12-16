#include "common.h"

extern s32 D_0021DDB8;
extern struct {
    u8 pad[0xC];
    s16 unkC;
} D_00247880;
extern s32 func_L15_004D6800(u8 *, s32, s32, s32, s32);
extern void func_0045D7B0(s32, s32, s32, s32, f32, f32, f32, f32);

void func_L15_004D6C28(u8 *arg0) {
    u8 *s0 = *(u8 **)(arg0 + 0xAC);
    s32 a0 = D_0021DDB8;
    s32 v0;

    if (a0 - 0x708 < *(s32 *)(s0 + 0x238)) {
        return;
    }
    if (a0 - 0x384 < *(s32 *)(s0 + 0x21C)) {
        return;
    }
    if (D_00247880.unkC != 0) {
        return;
    }

    v0 = func_L15_004D6800(s0 + 0x23C, 3, 0x2B17, 0x2B18, 0x2B19);
    *(s32 *)(s0 + 0x218) = v0;
    if (v0 >= 0) {
        *(s32 *)(s0 + 0x238) = D_0021DDB8;
        *(s32 *)(s0 + 0x21C) = D_0021DDB8;
        func_0045D7B0(*(s16 *)(s0 + 0x218), -1, 2, 0, 0.75f, 1.0f, 0.0f, 64.0f);
    }
}
