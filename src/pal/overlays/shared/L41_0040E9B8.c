/* cflags: -G16 */
#include "common.h"
#include "pal/profile_001721E0.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

f32 D_L41_00221388[4] = {0};
s32 D_L41_00221398[4] = {0};

s32 func_L41_0040E9B8(s32 index)
{
    s32 *entry = &D_L41_00221398[index];
    u32 clock = online_session_state_pal.region20.words.f218;
    s32 time = *entry;

    s32 elapsed = (s32)(clock - (u32)time);
    if (time == 0 || elapsed >= 2001)
        return 0;
    return 1;
}

extern f32 command_menu_label_heights_l41[];
extern f32 command_menu_press_label_heights_l41[];
extern s32 func_L00_005C8380(s32);
extern s32 gui_context_select(s32);
extern s32 gui_context_current(void);
extern void gui_element_set_visible(s32, s32);
extern void gui_element_set_color_level_pal(s32, s32);
extern void gui_element_set_color_by_id_level(s32, s32);
extern void gui_element_get_position_level_pal(s32, f32 *, f32 *);
extern f32 lerp_float_pal(f32, f32, f32);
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
    which = func_L00_005C8380(index);
    value = D_L41_00221388[index] - 0.05f;
    D_L41_00221388[index] = value;
    if (value <= 0.0f) {
        gui_element_set_visible(0xA0001, 0);
    } else if (value < 1.0f) {
        gui_element_set_color_level_pal(0xA0001, ((s32)(value * 128.0f) << 24) | 0x00D0D0D0);
        gui_element_set_color_by_id_level(0xA0001, (s32)(D_L41_00221388[index] * 64.0f) << 24);
        gui_element_get_position_level_pal(0xA0001, &outs[0], &outs[1]);
        bumped = lerp_float_pal(command_menu_label_heights_l41[which], command_menu_press_label_heights_l41[which], D_L41_00221388[index]) + 0.055f;
        outs[1] = bumped;
        gui_element_set_position_mp_menu(0xA0001, outs[0], bumped);
    }
    gui_context_select(saved);
}
