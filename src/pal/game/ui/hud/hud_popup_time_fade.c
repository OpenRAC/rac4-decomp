#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
typedef struct {
    s32 flags;
    char pad[0xD4];
    f32 timer;
    char rest[0x10];
} State;
extern u8 hud_popups[];
extern s32 gui_context_current_pal(void), gui_element_set_visible(s32, s32), gui_element_set_color(s32, u32), gui_element_set_color_by_id(s32, u32);
/* Counts down the time popup, fading it over the last unit and hiding it at zero. */
void hud_popup_time_fade(void)
{
    s32 offset = gui_context_current_pal() * 0xEC;
    u8 *base = hud_popups;
    f32 *first = &((State *)base)->timer;
    f32 *timer = (f32 *)((char *)first + offset);
    *timer -= 0.05f;
    if (*timer <= 0) {
        gui_element_set_visible(0xE0007, 0);
        gui_element_set_visible(0xE0008, 0);
        ((State *)(offset + base))->flags &= ~4;
    } else if (*timer < 1) {
        u32 color = (u32)(s32)(*timer * 128.0f) << 24;
        u32 shadow = (u32)(s32)(*timer * 64.0f) << 24;
        gui_element_set_color(0xE0007, color | 0xD0D0D0);
        gui_element_set_color_by_id(0xE0007, shadow);
        gui_element_set_color(0xE0008, ((u32)(s32)(*timer * 128.0f) << 24) | 0x20F0F0);
        gui_element_set_color_by_id(0xE0008, shadow);
    }
}
