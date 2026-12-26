#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 weapon_menu_slot_get_weapon(s32);
extern void ui_play_sound(s32);
extern void ui_box_show(s32, s32);
extern void ui_box_set_corners(s32, s32, s32);
extern void weapon_mod_menu_highlight_omega_mod(void);
extern s32 gui_context_current(void);
extern void *local_hero_get(s32);
extern s32 weapon_get_omega_mod(s32, s32);
extern u8 weapon_mod_menus_short[];

// Set up the entry for the current owner (`gui_context_current`): store the
// `weapon_get_omega_mod` result at +0x14, run `ui_play_sound` (0x13) and `weapon_mod_menu_highlight_omega_mod`,
// run `ui_box_set_corners` and `ui_box_show` for slot 2 and set the entry state to 3.
void weapon_mod_menu_enter_omega_mods(void) {
    s32 index = gui_context_current();
    u8 *entry = weapon_mod_menus_short + index * 0x74;
    void *player = local_hero_get(index);
    *(s32 *)(entry + 0x14) = weapon_get_omega_mod(*(s32 *)((u8 *)player + 0x26E4), weapon_menu_slot_get_weapon(*(s32 *)(entry + 0xC)));
    ui_play_sound(0x13);
    weapon_mod_menu_highlight_omega_mod();
    ui_box_set_corners(index, 2, 1);
    ui_box_show(index, 2);
    *(s32 *)entry = 3;
}
