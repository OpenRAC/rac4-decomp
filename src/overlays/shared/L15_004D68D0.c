#include "common.h"

extern void func_L00_005C9638(s32 a, s32 b, s32 c, void *d, f32 e, f32 f, f32 g, f32 h);
extern s32 func_L15_004D6800(s32 *arg0, s32 arg1, ...);
extern s32 D_0021DDB8;
extern s16 D_24788C[];

/* Retries a random variadic slot id into the object's record and, when it is valid, calls func_L00_005C9638. */
void func_L15_004D68D0(u8 *arg0, s32 arg1) {
    u8 *s0;
    s32 v;

    s0 = *(u8 **)(arg0 + 0xAC);
    if (arg1 != 0 || ((D_0021DDB8 - 0xE10) >= *(s32 *)(s0 + 0x220) && (D_0021DDB8 - 0x384) >= *(s32 *)(s0 + 0x21C) && D_24788C[0] == 0)) {
        v = func_L15_004D6800((s32 *)(s0 + 0x224), 0x11, 0x2B01, 0x2B07, 0x2B06, 0x2B23, 0x2B24, 0x2B25, 0x2B26, 0x2B2C, 0x2B2E, 0x2B30, 0x2B32, 0x2B37, 0x2B38, 0x2B3F, 0x2B40, 0x2B41, 0x2B04);
        *(s32 *)(s0 + 0x218) = v;
        if (v >= 0) {
            *(s32 *)(s0 + 0x220) = D_0021DDB8;
            *(s32 *)(s0 + 0x21C) = D_0021DDB8;
            func_L00_005C9638(*(s16 *)(s0 + 0x218), -1, 2, 0, 0.75f, 1.0f, 0.0f, 64.0f);
        }
    }
}
