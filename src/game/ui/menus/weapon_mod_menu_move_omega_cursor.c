#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 index_step_apply(s32 *value_ptr, s32 param_a, s32 mode, void (*before)(void), void (*after)(void), s32 param_b);
extern void ui_play_sound(s32 arg0);
extern s32 gui_context_current(void);
extern void weapon_mod_menu_unhighlight_omega_mod(void);
extern void weapon_mod_menu_highlight_omega_mod(void);
extern void weapon_mod_menu_omega_mod_selectable(void);
extern u8 weapon_mod_menus_short[];

// Register the owner's entry (0x74 bytes each in `weapon_mod_menus_short`, its field at 0x14) with the callbacks `weapon_mod_menu_unhighlight_omega_mod`, `weapon_mod_menu_highlight_omega_mod` and `weapon_mod_menu_omega_mod_selectable`, then run `ui_play_sound` (0x15).
void weapon_mod_menu_move_omega_cursor(s32 arg0) {
    s32 idx;
    u8 *entry;

    idx = gui_context_current();
    entry = (u8 *)((u32)weapon_mod_menus_short + idx * 0x74);
    index_step_apply((s32 *)(entry + 0x14), 9, arg0, weapon_mod_menu_unhighlight_omega_mod, weapon_mod_menu_highlight_omega_mod, (s32)weapon_mod_menu_omega_mod_selectable);
    ui_play_sound(0x15);
}
