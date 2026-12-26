#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* Registers the current owner's entry in `weapon_mod_menus_short` with `index_step_apply` using the callbacks, then calls `ui_play_sound` with 0x15 on success or 4 on failure. */
extern s32 index_step_apply(s32 *value_ptr, s32 param_a, s32 mode, void (*before)(void), void (*after)(void), s32 param_b);
extern void ui_play_sound(s32 arg0);
extern s32 gui_context_current(void);
extern u8 weapon_mod_menus_short[];
extern void weapon_mod_menu_unhighlight_alpha_mod(void);
extern void weapon_mod_menu_highlight_alpha_mod(void);
extern void weapon_mod_menu_alpha_mod_selectable(void);

/* Moves the alpha mod cursor over the selectable entries in direction arg0, playing sound 0x15
   on a move and sound 4 otherwise. */
void weapon_mod_menu_move_alpha_cursor(s32 direction) {
    s32 context;
    u32 menu_address;

    context = gui_context_current();
    menu_address = context * 0x74 + (u32)weapon_mod_menus_short;
    if (index_step_apply((s32 *)(menu_address + 0x18), 8, direction, weapon_mod_menu_unhighlight_alpha_mod, weapon_mod_menu_highlight_alpha_mod, (s32)weapon_mod_menu_alpha_mod_selectable) != 0) {
        ui_play_sound(0x15);
        return;
    }
    ui_play_sound(4);
}
