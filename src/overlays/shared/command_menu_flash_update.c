#include "common.h"
#include "battledome_effect_slot.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

extern s32 command_menu_root_ids[];
extern s32 overlay_voice_done_level(s32);
extern s32 gui_context_select(s32);
extern s32 gui_context_current(void);
extern void gui_element_set_alpha_level(s32, f32);

extern f32 command_menu_label_heights_l41[];
extern s32 timer_tick_seconds(void *);
extern f32 math_sin(f32);
extern f32 angle_add(f32, f32);
extern s32 func_L00_0069FB20(s32, f32 *, f32 *);
extern s32 func_L00_0069F6B8(s32, f32, f32);

/* While a slot flag is set, pulses its effect scale or clears the slot. */
void command_menu_flash_update(s32 index) {
    s32 saved;
    s32 which;
    f32 scale;

    if (command_menu_flash_slots[index].flag == 0) {
        return;
    }
    saved = gui_context_current();
    scale = 1.0f;
    gui_context_select(index);
    which = overlay_voice_done_level(index);
    if (timer_tick_seconds(&command_menu_flash_slots[index].at4) != 0) {
        command_menu_flash_slots[index].flag = 0;
    } else {
        scale = __builtin_fabsf(math_sin(command_menu_flash_slots[index].at8.value) * 0.5f + 0.5f) * 0.9f + 0.1f;
        command_menu_flash_slots[index].at8.value = angle_add(command_menu_flash_slots[index].at8.value, 0.5235988f);
    }
    gui_element_set_alpha_level(command_menu_root_ids[which], scale);
    gui_context_select(saved);
}
