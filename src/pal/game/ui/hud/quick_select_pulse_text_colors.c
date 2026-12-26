#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct State {
    u8 pad0[12];
    s32 direction;
    f32 phase0, phase1;
    u8 pad18[0x5C];
    s32 first;
    u8 pad78[0x1C];
    s32 second;
} State;
extern u8 quick_select_pal[];
extern s32 quick_select_widgets_pal;
extern s32 gui_context_current_pal(void);
extern u32 ui_palette_get_color(s32 selector, s32 mode);
extern u32 ui_color_pulse_pal(f32 *phase, u32 first, f32 step, u32 second);
extern s32 ui_id_offset_pal(s32 *base, s32 offset);
extern s32 gui_element_set_color(s32 handle, u32 color);
extern s32 ui_player_get_color_pal(s32 context, s32 mode);
/* Pulses the colors of two quick select texts, depending on the menu's direction and counter
   words. */
void quick_select_pulse_text_colors(void)
{
    s32 player = gui_context_current_pal();
    State *menu = (State *)((u32)quick_select_pal + (u32)player * 0xB8);
    u32 color = 0x40000000;
    s32 value = menu->direction;
    if (value != 0) {
        u32 target;
        if (value > 0)
            target = ui_palette_get_color(0, 1);
        else
            target = ui_palette_get_color(1, 1);
        target = (target & 0x00FFFFFF) | 0x40000000;
        color = ui_color_pulse_pal(&menu->phase0, 0x40000000, 0.01f, target);
    }
    gui_element_set_color(ui_id_offset_pal(&quick_select_widgets_pal, 0x2C), color);
    color = 0x80D0D0D0;
    if (menu->first <= 0 && menu->second > 0) {
        u32 target = ui_player_get_color_pal(player, 0);
        color = ui_color_pulse_pal(&menu->phase1, target, 0.05f, 0x80D0D0D0);
    }
    gui_element_set_color(ui_id_offset_pal(&quick_select_widgets_pal, 0x30), color);
}
