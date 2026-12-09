#include "common.h"

/* Starts the request on the object at +0xAC when the two timers have run out and D_24788C is clear, then stamps both timers. */
extern void func_L00_005C9638(s32 a, s32 b, s32 c, void *d, f32 e, f32 f, f32 g, f32 h);
extern s32 func_L15_004D6800(s32 *arg0, s32 arg1, ...);
extern s16 D_24788C[];
extern s32 D_0021DDB8;

void func_L15_004D6CF0(u8 *arg0, f32 fparg0)
{
    u8 *s0;
    s32 now;

    s0 = *(u8 **)(arg0 + 0xAC);
    now = D_0021DDB8;
    if (now - 0x1518 >= *(s32 *)(s0 + 0x240) && now - 0x384 >= *(s32 *)(s0 + 0x21C) && D_24788C[0] == 0) {
        if (fparg0 > 50.0f) {
            *(s32 *)(s0 + 0x218) = func_L15_004D6800((s32 *)(s0 + 0x244), 3, 0x2B10, 0x2B11, 0x2B12);
        } else if (*(f32 *)(s0 + 0x50) / (f32)*(s32 *)(s0 + 0x54) < 0.1f) {
            *(s32 *)(s0 + 0x218) = func_L15_004D6800((s32 *)(s0 + 0x244), 2, 0x2B13, 0x2B14);
        } else {
            *(s32 *)(s0 + 0x218) = func_L15_004D6800((s32 *)(s0 + 0x244), 7, 0x2B1C, 0x2B1D, 0x2B1E, 0x2B1F, 0x2B20, 0x2B21, 0x2B1B);
        }
        if (*(s32 *)(s0 + 0x218) >= 0) {
            *(s32 *)(s0 + 0x240) = D_0021DDB8;
            *(s32 *)(s0 + 0x21C) = D_0021DDB8;
            func_L00_005C9638((s16)*(s32 *)(s0 + 0x218), -1, 2, 0, 0.75f, 1.0f, 0.0f, 64.0f);
        }
    }
}
