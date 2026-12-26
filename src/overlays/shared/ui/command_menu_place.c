#include "common.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

extern s32 command_menu_root_ids[];
extern f32 command_menu_label_heights[];
extern s32 ui_player_set_weapon_override_level(void);
extern s32 gui_context_current(void);
extern s32 gui_context_select(s32);
extern s32 gui_element_get_position_level(s32, f32 *, f32 *);
extern s32 gui_element_set_position_mp_menu(s32, f32, f32);

/* Positions the command menu's root and label elements for the player's screen; does nothing
   when the screen mode query returns 2. */
void command_menu_place(s32 context) {
    s32 idx = ui_player_set_weapon_override_level();

    if (idx != 2) {
        f32 position[2];
        s32 previous_context;
        idx = idx * 4;
        previous_context = gui_context_current();
        gui_context_select(context);
        gui_element_get_position_level(*(s32 *)((u8 *)command_menu_root_ids + idx), &position[0], &position[1]);
        gui_element_set_position_mp_menu(*(s32 *)((u8 *)command_menu_root_ids + idx), position[0], 0.0f);
        gui_element_set_position_mp_menu(0xA0001, 0.15f, *(f32 *)((u8 *)command_menu_label_heights + idx) + 0.055f);
        gui_context_select(previous_context);
    }
}
