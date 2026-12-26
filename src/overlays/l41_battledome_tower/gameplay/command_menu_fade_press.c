/* cflags: -G16 */
#include "common.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

f32 command_menu_press_amounts_l41[4] = {0};

extern f32 command_menu_label_heights_l41[];
extern f32 command_menu_press_label_heights_l41[];
extern s32 ui_player_set_weapon_override_level(s32);
extern s32 gui_context_select(s32);
extern s32 gui_context_current(void);
extern void gui_element_set_visible(s32, s32);
extern void gui_element_set_color_level(s32, s32);
extern void gui_element_set_color_by_id_level(s32, s32);
extern void gui_element_get_position_level(s32, f32 *, f32 *);
extern f32 lerp_float(f32, f32, f32);
extern void gui_element_set_position_mp_menu(s32, f32, f32);

/* Decays one slot float and, while it is in (0, 1), drives the tint calls. */
void command_menu_fade_press(s32 index) {
    s32 saved;
    s32 which;
    f32 value;
    f32 bumped;
    f32 outs[2];

    saved = gui_context_current();
    gui_context_select(index);
    which = ui_player_set_weapon_override_level(index);
    value = command_menu_press_amounts_l41[index] - 0.05f;
    command_menu_press_amounts_l41[index] = value;
    if (value <= 0.0f) {
        gui_element_set_visible(0xA0001, 0);
    } else if (value < 1.0f) {
        gui_element_set_color_level(0xA0001, ((s32)(value * 128.0f) << 24) | 0x00D0D0D0);
        gui_element_set_color_by_id_level(0xA0001, (s32)(command_menu_press_amounts_l41[index] * 64.0f) << 24);
        gui_element_get_position_level(0xA0001, &outs[0], &outs[1]);
        bumped = lerp_float(command_menu_label_heights_l41[which], command_menu_press_label_heights_l41[which], command_menu_press_amounts_l41[index]) + 0.055f;
        outs[1] = bumped;
        gui_element_set_position_mp_menu(0xA0001, outs[0], bumped);
    }
    gui_context_select(saved);
}
