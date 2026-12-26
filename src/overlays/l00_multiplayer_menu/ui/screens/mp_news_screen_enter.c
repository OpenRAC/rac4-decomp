#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 func_L00_005C9F50(s32 arg0);
extern s32 func_L00_0069D028(s32, s32);
extern void mp_screen_start_widgets(void *arg0);
extern void mp_screen_setup_frame(s32 arg0, s32 arg1, u32 arg2);
extern void mp_screen_set_image(void *, s32, s32, s32, u32);
extern u8 language_setting[];

/* Enters the screen with the scrolling list at +0xB8: sets its frame and text, the states of its
   widgets, shrinks two of them when `language_setting` is 5, and hides three elements. */
void mp_news_screen_enter(u8 *screen) {
    u8 *o;
    u8 *vt;
    s32 temp_v0;

    mp_screen_setup_frame((s32)screen, 0x14, 0xFFFFFFFF);
    vt = *(u8 **)(*(u8 **)(screen + 0xB8) + 0x58);
    temp_v0 = func_L00_005C9F50(0x1014);
    (*(void (**)(void *, s32))(vt + 0xE8))(*(void **)(screen + 0xB8), temp_v0);
    o = *(u8 **)(screen + 0xB8);
    (*(void (**)(void *, s32))(*(u8 **)(o + 0x58) + 0x54))(o, 0);
    o = *(u8 **)(screen + 0xB8);
    (*(void (**)(void *, s32, s32))(*(u8 **)(o + 0x58) + 0x20))(o, 2, 0);
    o = *(u8 **)(screen + 0xBC);
    (*(void (**)(void *, s32, s32))(*(u8 **)(o + 0x58) + 0x20))(o, 2, 0);
    o = *(u8 **)(screen + 0xB0);
    (*(void (**)(void *, s32, s32))(*(u8 **)(o + 0x58) + 0x20))(o, 1, 0);
    o = *(u8 **)(screen + 0xB4);
    (*(void (**)(void *, s32, s32))(*(u8 **)(o + 0x58) + 0x20))(o, 1, 0);
    o = *(u8 **)(screen + 0xC0);
    (*(void (**)(void *, s32))(*(u8 **)(o + 0x58) + 0x54))(o, 0);
    o = *(u8 **)(screen + 0xC0);
    (*(void (**)(void *, s32, s32))(*(u8 **)(o + 0x58) + 0x20))(o, 2, 0);
    o = *(u8 **)(screen + 0xC4);
    (*(void (**)(void *, s32))(*(u8 **)(o + 0x58) + 0x54))(o, 0);
    o = *(u8 **)(screen + 0xC4);
    (*(void (**)(void *, s32, s32))(*(u8 **)(o + 0x58) + 0x20))(o, 2, 0);
    o = *(u8 **)(screen + 0xC8);
    (*(void (**)(void *, s32))(*(u8 **)(o + 0x58) + 0x54))(o, 0);
    o = *(u8 **)(screen + 0xC8);
    (*(void (**)(void *, s32, s32))(*(u8 **)(o + 0x58) + 0x20))(o, 2, 0);
    o = *(u8 **)(screen + 0xCC);
    (*(void (**)(void *, s32))(*(u8 **)(o + 0x58) + 0x54))(o, 0);
    o = *(u8 **)(screen + 0xCC);
    (*(void (**)(void *, s32, s32))(*(u8 **)(o + 0x58) + 0x20))(o, 2, 0);
    if (language_setting[0] == 5) {
        o = *(u8 **)(screen + 0xC8);
        (*(void (**)(void *, f32, f32))(*(u8 **)(o + 0x58) + 0x48))(o, 0.9f, 0.9f);
        o = *(u8 **)(screen + 0xC4);
        (*(void (**)(void *, f32, f32))(*(u8 **)(o + 0x58) + 0x48))(o, 0.9f, 0.9f);
    }
    func_L00_0069D028(*(s32 *)(screen + 0x240) | 0x10, 0);
    func_L00_0069D028(*(s32 *)(screen + 0x240) | 0x11, 0);
    func_L00_0069D028(*(s32 *)(screen + 0x240) | 0xF, 0);
    mp_screen_set_image(screen, 0, 1, 9, 10);
    mp_screen_set_image(screen, 1, 2, 3, 0xFFFFFFFF);
    mp_screen_start_widgets(screen);
    *(u8 *)(screen + 0x260) = 1;
    *(u8 *)(screen + 0x270) = 1;
}
