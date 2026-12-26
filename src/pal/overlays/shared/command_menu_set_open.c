#include "battledome_effect_slot.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"

extern s32 command_menu_root_ids[];
extern s32 func_L00_005C8380(s32);
extern s32 gui_context_select(s32);
extern s32 gui_context_current(void);
extern void gui_element_set_alpha_level_pal(s32, f32);

extern f32 command_menu_label_heights_l41[];
extern s32 timer_tick_seconds(void *);
extern f32 math_sin(f32);
extern f32 angle_add_pal(f32, f32);
extern s32 gui_element_get_position_level_pal(s32, f32 *, f32 *);
extern s32 gui_element_set_position_mp_menu(s32, f32, f32);

/* Writes one stride-12 row and, when the flag is clear, resets that slot's effect. */
void command_menu_set_open(s32 index, s32 flag)
{
    u8 *flagp = &command_menu_flash_slots[index].flag;
    BattledomeEffectWord *scale = &command_menu_flash_slots[index].at4;
    s32 saved;
    s32 which;

    *flagp = (u8)flag;
    if (flag != 0)
        scale->value = 0.8333333f;
    else
        scale->bits = 0;
    command_menu_flash_slots[index].at8.bits = 0;
    if (flag != 0)
        return;
    saved = gui_context_current();
    gui_context_select(index);
    which = func_L00_005C8380(index);
    gui_element_set_alpha_level_pal(command_menu_root_ids[which], 1.0f);
    gui_context_select(saved);
}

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
    which = func_L00_005C8380(index);
    if (timer_tick_seconds(&command_menu_flash_slots[index].at4) != 0) {
        command_menu_flash_slots[index].flag = 0;
    } else {
        scale = __builtin_fabsf(math_sin(command_menu_flash_slots[index].at8.value) * 0.5f + 0.5f) * 0.9f + 0.1f;
        command_menu_flash_slots[index].at8.value = angle_add_pal(command_menu_flash_slots[index].at8.value, 0.5235988f);
    }
    gui_element_set_alpha_level_pal(command_menu_root_ids[which], scale);
    gui_context_select(saved);
}

/* Reads a slot position and shifts it, unless the slot index is 2. */
void command_menu_place(s32 context) {
    s32 index = func_L00_005C8380(context);
    s32 saved;
    f32 pos[2];

    if (index == 2) {
        return;
    }
    saved = gui_context_current();
    gui_context_select(context);
    gui_element_get_position_level_pal(command_menu_root_ids[index], &pos[0], &pos[1]);
    gui_element_set_position_mp_menu(command_menu_root_ids[index], pos[0], 0.0f);
    gui_element_set_position_mp_menu(0xA0001, 0.15f, command_menu_label_heights_l41[index] + 0.055f);
    gui_context_select(saved);
}
