#include "battledome_effect_slot.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

extern s32 command_menu_root_ids[];
extern s32 ui_player_set_weapon_override_level(s32);
extern s32 gui_context_select(s32);
extern s32 gui_context_current(void);
extern void gui_element_set_alpha_level(s32, f32);

/* Writes one stride-12 row and, when the flag is clear, resets that slot's effect. */
void command_menu_set_open(s32 index, s32 flag)
{
    u8 *flagp = &command_menu_flash_slots[index].flag;
    BattledomeEffectWord *scale = &command_menu_flash_slots[index].at4;
    s32 saved;
    s32 which;

    *flagp = (u8)flag;
    if (flag != 0)
        scale->value = 0.6f;
    else
        scale->bits = 0;
    command_menu_flash_slots[index].at8.bits = 0;
    if (flag != 0)
        return;
    saved = gui_context_current();
    gui_context_select(index);
    which = ui_player_set_weapon_override_level(index);
    gui_element_set_alpha_level(command_menu_root_ids[which], 1.0f);
    gui_context_select(saved);
}
