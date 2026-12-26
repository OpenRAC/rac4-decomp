#include "common.h"
#include "pal/card_state_001719C8.h"
#include "names/pal/frontbin.h"
#include "names/pal/resident_data.h"

s32 frontend_banner_active_fb[1] = {0};
s32 frontend_banner_state = 7;
s32 frontend_banner_timer = 0;
extern void func_FB_00454410(s32);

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

    if (frontend_banner_timer < 0x7D) {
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
    func_FB_00454410(1);

    switch (frontend_banner_state) {
    case 7:
        advanceBanner(8);
        break;
    case 8:
        frontend_banner_active_fb[0] = 0;
        if (memcard_state_pal[0].f1C4 == 2 && memcard_state_pal[0].f1CC < 0) {
            memcard_state_pal[0].f1D0 = 0;
            memcard_state_pal[0].f1CC = 0x18;
        }
        break;
    }
}
