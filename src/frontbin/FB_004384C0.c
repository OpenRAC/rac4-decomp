#include "common.h"

typedef struct {
    u8 pad00[8];
    s32 f08;
    u8 pad0C[4];
    s32 f10;
    u8 pad14[0x1B0 - 0x14];
    s32 selectedRecord;
    u8 pad1B4[0x10];
    s32 f1C4;
    s32 f1C8;
    s32 f1CC;
    s32 f1D0;
    s32 f1D4;
    u8 pad1D8[0x1E4 - 0x1D8];
    s32 f1E4;
} PalCardState;

extern PalCardState D_00171948[];

s32 D_FB_0021E1EC[1] = {0};
s32 D_FB_0021E1F0 = 7;
s32 D_FB_0021E1F4 = 0;
extern void func_FB_004539D0(s32);

static inline void advanceBanner(s32 state)
{
    D_FB_0021E1F4 = 0;
    D_FB_0021E1F0 = state;
}

/* Advance the frontend banner and request the pending card operation. */
void func_FB_004384C0(void)
{
    u8 buf[0x20];
    s32 v;

    if (D_FB_0021E1F4 < 0x96) {
        v = (D_FB_0021E1F4 - 12) * 0xE0 / 50;
    } else {
        v = (0xEE - D_FB_0021E1F4) * 0xE0 / 50;
    }
    if (v < 0) {
        v = 0;
    }
    D_FB_0021E1F4++;
    if (v > 0xE0) {
        v = 0xE0;
    }
    v = 0x80000000 | (v << 16) | (v << 8) | v;
    func_FB_004539D0(1);

    switch (D_FB_0021E1F0) {
    case 7:
        advanceBanner(8);
        break;
    case 8:
        D_FB_0021E1EC[0] = 0;
        if (D_00171948[0].f1C4 == 2 && D_00171948[0].f1CC < 0) {
            D_00171948[0].f1D0 = 0;
            D_00171948[0].f1CC = 0x18;
        }
        break;
    }
}
