/* cflags: -mvu0-use-vf0-vf9 */
#include "common.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct {
    u8 flag;
    u8 pad1[3];
    s32 f4;
    s32 f8;
    s32 fC;
    f32 phase;
    u8 active;
    u8 pad15[3];
} Slot18;

extern Slot18 command_menu_entries_l41[][4];
extern s32 command_menu_root_ids_l41[];
extern f32 command_menu_element_scales[];
s32 command_menu_button_widget_offsets[4] __attribute__((section(".sdata"))) = {6, 9, 8, 7};
extern s32 gui_context_current(void);
extern s32 gui_context_select(s32);
extern s32 overlay_voice_done_level(s32);
extern s32 command_menu_entry_is_empty(s32, s32);
extern f32 lerp_float(f32, f32, f32);
extern s32 gui_element_set_scale_level(s32, f32, f32);

/* Pulses the four icons of a slot that are still running, drawing each at the size for its phase. */
void command_menu_pulse_icons(s32 index) {
    s32 saved, which, i;
    f32 step = 0.15f;

    saved = gui_context_current();
    gui_context_select(index);
    which = overlay_voice_done_level(index);
    for (i = 0; i < 4; i++) {
        if (command_menu_entry_is_empty(index, i) == 0 && command_menu_entries_l41[index][i].active != 0) {
            f32 v;
            f32 size;
            command_menu_entries_l41[index][i].phase += step;
            if (command_menu_entries_l41[index][i].phase >= 2.0f) {
                command_menu_entries_l41[index][i].phase = 0.0f;
                command_menu_entries_l41[index][i].active = 0;
            }
            if (command_menu_entries_l41[index][i].phase < 1.0f) {
                v = command_menu_entries_l41[index][i].phase;
            } else {
                v = 2.0f - command_menu_entries_l41[index][i].phase;
            }
            size = lerp_float(command_menu_element_scales[which], step, v);
            gui_element_set_scale_level(command_menu_root_ids_l41[which] + command_menu_button_widget_offsets[i], size, size * 1.33333f);
        }
    }
    gui_context_select(saved);
}
