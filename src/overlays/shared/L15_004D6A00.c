#include "common.h"

extern void func_L00_005C9638(s32 a, s32 b, s32 c, void *d, f32 e, f32 f, f32 g, f32 h);
extern s32 func_L15_004D6800(s32 *arg0, s32 arg1, ...);
extern s32 D_0021DDB8;
extern s16 D_24788C[];

/* Picks a random id from six into +0x218 and plays it when both timers have elapsed. */
void func_L15_004D6A00(u8 *arg0) {
    u8 *s0;
    s32 v;

    s0 = *(u8 **)(arg0 + 0xAC);
    if ((D_0021DDB8 - 0xE10) >= *(s32 *)(s0 + 0x228) && (D_0021DDB8 - 0x384) >= *(s32 *)(s0 + 0x21C) && D_24788C[0] == 0) {
        v = func_L15_004D6800((s32 *)(s0 + 0x22C), 6, 0x2B00, 0x2B05, 0x2B2B, 0x2B2D, 0x2B3E, 0x2B42);
        *(s32 *)(s0 + 0x218) = v;
        if (v >= 0) {
            *(s32 *)(s0 + 0x228) = D_0021DDB8;
            *(s32 *)(s0 + 0x21C) = D_0021DDB8;
            func_L00_005C9638(*(s16 *)(s0 + 0x218), -1, 2, 0, 0.75f, 1.0f, 0.0f, 64.0f);
        }
    }
}
