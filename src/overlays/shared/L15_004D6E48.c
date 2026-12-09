#include "common.h"

extern s32 func_L15_004D6800(s32 *arg0, s32 arg1, ...);
extern void func_L00_005C9638(s32 a, s32 b, s32 c, void *d, f32 e, f32 f, f32 g, f32 h);
extern s32 D_0021DDB8;
extern s16 D_24788C[];

/* Starts the request on the object at +0xAC when the two timers have run out and D_24788C is clear, then stamps both timers. */
void func_L15_004D6E48(u8 *arg0) {
    u8 *s0;
    s32 v;

    s0 = *(u8 **)(arg0 + 0xAC);
    if (D_0021DDB8 - 0x4650 >= *(s32 *)(s0 + 0x248) && D_0021DDB8 - 0x384 >= *(s32 *)(s0 + 0x21C) && D_24788C[0] == 0) {
        v = func_L15_004D6800((s32 *)(s0 + 0x24C), 0xA, 0x2AFF, 0x2B02, 0x2B03, 0x2B08, 0x2B0A, 0x2B0B, 0x2B0E, 0x2B0F, 0x2B22, 0x2B2F);
        *(s32 *)(s0 + 0x218) = v;
        if (v >= 0) {
            *(s32 *)(s0 + 0x248) = D_0021DDB8;
            *(s32 *)(s0 + 0x21C) = D_0021DDB8;
            func_L00_005C9638((s16)*(s32 *)(s0 + 0x218), -1, 2, 0, 0.75f, 1.0f, 0.0f, 64.0f);
        }
    }
}
