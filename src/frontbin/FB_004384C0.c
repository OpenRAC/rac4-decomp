#include "common.h"
#include "names/frontbin.h"
#include "names/resident_data.h"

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

extern PalCardState memcard_state[];

s32 D_FB_0021E1EC[1] = {0};
s32 frontend_banner_state = 7;
s32 frontend_banner_timer = 0;
extern void func_FB_004539D0(s32);

static inline void advanceBanner(s32 state)
{
    frontend_banner_timer = 0;
    frontend_banner_state = state;
}

/* Advance the frontend banner and request the pending card operation. */
void func_FB_004384C0(void)
{
    u8 buf[0x20];
    s32 brightness;

    if (frontend_banner_timer < 0x96) {
        brightness = (frontend_banner_timer - 12) * 0xE0 / 50;
    } else {
        brightness = (0xEE - frontend_banner_timer) * 0xE0 / 50;
    }
    if (brightness < 0) {
        brightness = 0;
    }
    frontend_banner_timer++;
    if (brightness > 0xE0) {
        brightness = 0xE0;
    }
    brightness = 0x80000000 | (brightness << 16) | (brightness << 8) | brightness;
    func_FB_004539D0(1);

    switch (frontend_banner_state) {
    case 7:
        advanceBanner(8);
        break;
    case 8:
        D_FB_0021E1EC[0] = 0;
        if (memcard_state[0].f1C4 == 2 && memcard_state[0].f1CC < 0) {
            memcard_state[0].f1D0 = 0;
            memcard_state[0].f1CC = 0x18;
        }
        break;
    }
}
