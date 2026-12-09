#include "common.h"

extern s32 func_L01_00524DD0(void *);
extern u8 *D_222990;
extern u8 D_230280[];

/* Arms this object's slot: flags it, clears its byte, and sets two timers when the callee accepts it. */
void func_L01_00524D18(u8 *arg0) {
    s32 n = *(s32 *)(arg0 + 0x94) * 0x470;
    u8 *s2 = D_230280 + n;
    u8 *s1 = *(u8 **)(D_222990 + (*(s16 *)(arg0 + 0x84) << 5) + 0x1C);

    if (func_L01_00524DD0(arg0) != 0) {
        s1[0x2C] = 1;
        s2[0x2B3] = 0;
        *(s16 *)(arg0 + 0x7E) = 2;
        *(f32 *)(D_230280 + *(s32 *)(arg0 + 0x94) * 0x470 + 0x2D8) = 0.045f;
        *(f32 *)(D_230280 + *(s32 *)(arg0 + 0x94) * 0x470 + 0x2C8) = 0.045f;
    }
}
