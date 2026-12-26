#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_box_clear_corners(s32, s32);
extern void weapon_mod_menu_enter_omega_mods(void);
extern void weapon_mod_menu_enter_alpha_mods(void);
extern s32 gui_context_current(void);
extern u8 weapon_mod_menus_short[];

// Run `weapon_mod_menu_enter_omega_mods` or `weapon_mod_menu_enter_alpha_mods` for type 1 or 2 of the current owner's
// entry (`weapon_mod_menus_short`, 0x74 bytes each). When its state is not 1, set bit 7 of its
// +8 flags and run `ui_box_clear_corners` for slots 0 and 1.
void weapon_mod_menu_enter_mods(void) {
    s32 index = gui_context_current();
    u8 *entry = weapon_mod_menus_short + index * 0x74;
    s32 type = *(s32 *)(entry + 0x10);
    switch (type) {
    case 1: weapon_mod_menu_enter_omega_mods(); break;
    case 2: weapon_mod_menu_enter_alpha_mods(); break;
    }
    if (*(s32 *)entry != 1) {
        *(s32 *)(entry + 8) |= 0x80;
        ui_box_clear_corners(index, 0);
        ui_box_clear_corners(index, 1);
    }
}
