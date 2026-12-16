#include "common.h"
#include "pal/card_state_001719C8.h"

s32 D_FB_0021E26C[1] = {0};
s32 D_FB_0021E270 = 7;
s32 D_FB_0021E274 = 0;
extern void func_FB_00454410(s32);

static inline void advanceBanner(s32 state)
{
    D_FB_0021E274 = 0;
    D_FB_0021E270 = state;
}

/* Advance the frontend banner and request the pending card operation. */
void func_FB_00438A90(void)
{
    u8 buf[0x20];
    s32 v;

    if (D_FB_0021E274 < 0x7D) {
        v = (D_FB_0021E274 - 12) * 0xE0 / 50;
    } else {
        v = (0xEE - D_FB_0021E274) * 0xE0 / 50;
    }
    if (v < 0) {
        v = 0;
    }
    D_FB_0021E274++;
    if (v > 0xE0) {
        v = 0xE0;
    }
    v = 0x80000000 | (v << 16) | (v << 8) | v;
    func_FB_00454410(1);

    switch (D_FB_0021E270) {
    case 7:
        advanceBanner(8);
        break;
    case 8:
        D_FB_0021E26C[0] = 0;
        if (D_001719C8[0].f1C4 == 2 && D_001719C8[0].f1CC < 0) {
            D_001719C8[0].f1D0 = 0;
            D_001719C8[0].f1CC = 0x18;
        }
        break;
    }
}
