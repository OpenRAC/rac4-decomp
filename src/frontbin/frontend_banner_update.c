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
    s32 queued_state;
    s32 f1D0;
    s32 f1D4;
    u8 pad1D8[0x1E4 - 0x1D8];
    s32 f1E4;
} MemcardState;

extern MemcardState memcard_state[];

s32 frontend_banner_active_fb[1] = {0};
s32 frontend_banner_state = 7;
s32 frontend_banner_timer = 0;
extern void func_FB_004539D0(s32);

static inline void advanceBanner(s32 state)
{
    frontend_banner_timer = 0;
    frontend_banner_state = state;
}

/* Advance the frontend banner and request the pending card operation. */
void frontend_banner_update(void)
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
        frontend_banner_active_fb[0] = 0;
        if (memcard_state[0].f1C4 == 2 && memcard_state[0].queued_state < 0) {
            memcard_state[0].f1D0 = 0;
            memcard_state[0].queued_state = 0x18;
        }
        break;
    }
}
