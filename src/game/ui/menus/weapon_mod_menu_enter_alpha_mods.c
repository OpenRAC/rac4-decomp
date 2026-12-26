#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 weapon_menu_slot_get_weapon(s32);
extern void ui_play_sound(s32);
extern void ui_box_set_corners(s32, s32, s32);
extern void ui_box_clear_corners(s32, s32);
extern void weapon_mod_menu_highlight_alpha_mod(void);
extern s32 gui_context_current(void);
extern void *local_hero_get(s32);
extern s32 alpha_mod_total_count(s32, s32);
extern s32 alpha_mod_allows_weapon(s32, s32);
extern u8 weapon_mod_menus[];

/* Looks for the first alpha mod the hero holds that fits the selected weapon; if there is one,
   switches to phase 2 and returns 1, else plays sound 4 and returns 0. */
s32 weapon_mod_menu_enter_alpha_mods(void) {
    s32 i = 0;
    s32 found = 0;
    s32 context = gui_context_current();
    u8 *menu = weapon_mod_menus + context * 0x74;
    void *hero = local_hero_get(context);
    s32 weapon = weapon_menu_slot_get_weapon(*(s32 *)(menu + 0xC));
    *(s32 *)(menu + 0x18) = -1;
    *(u8 *)(menu + 0x62) = 1;
    for (; i < 8; i++) {
        if (alpha_mod_total_count(*(s32 *)((u8 *)hero + 0x26E4), i + 1) > 0 && alpha_mod_allows_weapon(weapon, i + 1) != 0) {
            *(s32 *)(menu + 0x18) = i;
            break;
        }
    }
    if (*(s32 *)(menu + 0x18) >= 0) {
        found = 1;
        *(s32 *)menu = 2;
    }
    if (found) {
        ui_play_sound(0x13);
        if (*(u8 *)(menu + 0x62)) {
            ui_box_set_corners(context, 3, 1);
            ui_box_clear_corners(context, 2);
        } else {
            ui_box_set_corners(context, 2, 1);
            ui_box_clear_corners(context, 3);
        }
        weapon_mod_menu_highlight_alpha_mod();
    } else {
        ui_play_sound(4);
    }
    return found;
}
