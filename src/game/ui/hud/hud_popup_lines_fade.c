/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern f32 angle_add(f32, f32);
extern s32 gui_element_set_color_by_id(s32 handle, u32 value);
extern void gui_element_set_visible(s32, s32);
extern void gui_element_set_color(s32, s32);
extern s32 gui_context_current(void);
extern u8 hud_popups[];

/* Counts down the three-line popup and spins its angle, fading it out over the last unit and
   hiding it at zero. */
void hud_popup_lines_fade(void) {
    s32 offset;
    u8 *base;
    f32 *timer;
    f32 *angle;
    s32 a;
    u8 *t;
    u8 *t2;
    u8 *c;
    s32 *frames;

    offset = gui_context_current() * 0xEC;
    base = hud_popups;
    t = base + 0xDC;
    timer = (f32 *)(t + offset);
    c = base + 8;
    frames = (s32 *)(c + offset);
    t2 = base + 0xE0;
    angle = (f32 *)(t2 + offset);
    *timer -= 0.05f;
    (*frames)++;
    *angle = angle_add(*angle, 0.1f);
    if (*timer <= 0.0f) {
        gui_element_set_visible(0xE0009, 0);
        gui_element_set_visible(0xE000A, 0);
        gui_element_set_visible(0xE000B, 0);
        *(s32 *)(base + offset) &= ~8;
    } else if (*timer < 1.0f) {
        a = (s32)(*timer * 64.0f) << 24;
        gui_element_set_color(0xE0009, ((s32)(*timer * 128.0f) << 24) | 0xD0D0D0);
        gui_element_set_color_by_id(0xE0009, a);
        gui_element_set_color(0xE000A, ((s32)(*timer * 128.0f) << 24) | 0x20F0F0);
        gui_element_set_color_by_id(0xE000A, a);
        gui_element_set_color(0xE000B, ((s32)(*timer * 128.0f) << 24) | 0x20F0F0);
        gui_element_set_color_by_id(0xE000B, a);
    }
}
