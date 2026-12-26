#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    s32 flags;
    u8 pad4[0xE0];
    s32 duration;
    s32 active;
} Entry;

extern Entry hud_indicator_slots[];
extern f32 hud_indicator_scale_by_mode[];
extern s32 multiplayer_match_mode, coop_campaign_active;
extern s32 gui_context_current(void);
extern s32 gui_context_select(s32);
extern s32 quick_select_clear_weapon_override_level(s32);
extern s32 gui_element_set_text_level(s32, u32);
extern s32 gui_element_get_text_size_level(s32, f32 *, f32 *);
extern s32 gui_element_set_x_level(s32, f32);
extern s32 gui_element_set_y_level(s32, f32);
extern s32 gui_element_set_scale_level(s32, f32, f32);
extern void ui_plate_set_rect_from_element_level(s32, s32, s32);

/* Set the display duration and fit the indicator to the current viewport. */
void hud_indicator_show_timed(s32 index, u32 value, s32 duration)
{
    s32 saved, mode;
    f32 x, y;

    if (multiplayer_match_mode != 1) return;
    saved = gui_context_current();
    gui_context_select(index);
    mode = quick_select_clear_weapon_override_level(index);
    if (duration < 0) duration = 300;
    hud_indicator_slots[index].duration = duration;
    hud_indicator_slots[index].flags |= 0x10;
    gui_element_set_text_level(0xE000C, 0);
    gui_element_set_text_level(0xE000C, value);
    x = 0.0f;
    y = 0.0f;
    gui_element_get_text_size_level(0xE000C, &x, &y);
    if (multiplayer_match_mode == 0 && coop_campaign_active == 1) {
        gui_element_set_y_level(0xE000C, 0.5f);
    } else if (multiplayer_match_mode == 1) {
        f32 left = 0.5f;
        f32 top = 0.5f;

        switch (mode) {
        case 2:
            top = 0.95f - y * 0.5f;
            break;
        case 3:
            top = 0.45f - y * 0.5f;
            break;
        case 4:
            left = 0.25f;
            top = 0.45f - y * 0.5f;
            break;
        }
        gui_element_set_x_level(0xE000C, left);
        gui_element_set_y_level(0xE000C, top);
    } else {
        gui_element_set_y_level(0xE000C, 0.95f - y * 0.5f);
    }
    gui_element_set_scale_level(0xE000C, hud_indicator_scale_by_mode[mode], y);
    if (hud_indicator_slots[index].active) {
        ui_plate_set_rect_from_element_level(index, 0, 0xE000C);
    }
    gui_context_select(saved);
}
