/* cflags: -mvu0-use-vf0-vf9 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"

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
s32 command_menu_button_widget_offsets_l41[4] __attribute__((weak, section(".sdata"))) = {6, 9, 8, 7};
extern s32 gui_context_current_pal(void);
extern s32 func_00506B70__pal(s32);
extern s32 func_L00_005C9620(s32);
extern s32 command_menu_entry_is_empty(s32, s32);
extern f32 lerp_float_pal(f32, f32, f32);
extern s32 gui_element_set_scale_level(s32, f32, f32);

/* Pulses the four icons of a slot that are still running, drawing each at the size for its phase. */
void command_menu_pulse_icons(s32 index) {
    s32 saved, which, i;
    f32 step = 0.18f;
    f32 from = 0.15f;

    saved = gui_context_current_pal();
    func_00506B70__pal(index);
    which = func_L00_005C9620(index);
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
            size = lerp_float_pal(command_menu_element_scales[which], from, v);
            gui_element_set_scale_level(command_menu_root_ids_l41[which] + command_menu_button_widget_offsets_l41[i], size, size * 1.33333f);
        }
    }
    func_00506B70__pal(saved);
}
