#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
typedef struct { s32 a; s32 b; u8 c; u8 pad[3]; } Entry;
typedef struct { s32 a; s32 b; s32 id; } Slot;
typedef struct {
    u8 pad0[0x14];
    f32 panel_pulse;
    f32 item_pulses[4];
    s32 t28[4];
    f32 flash_pulses[4];
    s32 t48[4];
    s32 v58;
    f32 f5C;
    s32 v60;
} DpadHud;
extern Entry dpad_commands[];
extern Slot dpad_hud_slot_elements[];
extern s32 dpad_hud_widgets;
extern DpadHud dpad_hud_states[];
extern s32 is_online_game;
extern s32 D_0021EE58;
/* Parameter order as in src/game/ui/hud/quick_select_pulse_text_colors.c (the float goes in $f12 either way). */
extern s32 ui_color_pulse(f32 *a, s32 b, f32 x, s32 c);
extern u32 ui_player_get_color(s32 a0, s32 a1);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern u8 dpad_hud_is_direction_disabled_ntsc(s32 arg0);
extern u32 dpad_hud_get_entry_color_ntsc(s32 arg0);
extern s32 gui_element_set_color_ntsc(s32 handle, u32 value);
extern s32 gui_element_set_corner_colors_ntsc(s32 handle, s32 a, s32 b, s32 c, s32 d);
extern s32 gui_context_current(void);

/* Colors the four d-pad entries of the current player, pulsing those whose highlight timers run,
   and draws the gradient of the bottom panel. */
void dpad_hud_update_colors(void)
{
    s32 player = gui_context_current();
    DpadHud *state = &dpad_hud_states[player];
    s32 i;
    s32 color;
    s32 color_alt;
    s32 pulse_color;

    for (i = 0; i < 4; i++) {
        if (dpad_hud_is_direction_disabled_ntsc(i)) {
            gui_element_set_color_ntsc(ui_id_offset(&dpad_hud_widgets, dpad_hud_slot_elements[i].b), 0x40000000);
            continue;
        }
        color = dpad_hud_get_entry_color_ntsc(i);
        if (state->t28[i] != 0) {
            state->t28[i]--;
            color = ui_color_pulse(&state->item_pulses[i], color, 0.2f, ui_player_get_color(player, 1));
        }
        gui_element_set_color_ntsc(ui_id_offset(&dpad_hud_widgets, dpad_hud_slot_elements[i].id), color);
        color = 0x40000000;
        if (dpad_commands[i].a == 1) {
            state->t48[i] = 0;
        } else if (state->t48[i] != 0) {
            state->t48[i]--;
            color = ui_color_pulse(&state->flash_pulses[i], 0x40000000, 0.05f, 0x80FFFFFF);
        }
        gui_element_set_color_ntsc(ui_id_offset(&dpad_hud_widgets, dpad_hud_slot_elements[i].b), color);
    }
    color = ui_player_get_color(player, 1);
    color_alt = ui_player_get_color(player, 2);
    if (state->f5C >= 1.0f) {
        pulse_color = ui_player_get_color(player, 3);
        color = ui_color_pulse(&state->panel_pulse, color, 0.04f, pulse_color);
        if ((is_online_game != 0 || D_0021EE58 != 1) && dpad_commands[2].a == 12) {
            gui_element_set_color_ntsc(ui_id_offset(&dpad_hud_widgets, dpad_hud_slot_elements[2].b), color);
        }
    }
    if (state->v58 == 0) {
        gui_element_set_corner_colors_ntsc(ui_id_offset(&dpad_hud_widgets, 6), color_alt, color, color_alt, color);
    } else {
        gui_element_set_corner_colors_ntsc(ui_id_offset(&dpad_hud_widgets, 6), color, color, color_alt, color_alt);
    }
}
