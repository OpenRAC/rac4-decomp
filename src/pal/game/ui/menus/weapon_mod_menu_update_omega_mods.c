#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct State {
    u8 prefix[0x14];
    s32 omega_cursor;
} State;
extern u16 omega_mod_hint_record[];
extern u8 weapon_mod_menus[];
extern s32 message_voice_play_once(s16 message, s16 id);
extern s32 gui_context_current_pal(void);
extern s32 ui_take_menu_button(s32 mode);
extern void weapon_mod_menu_exit(void);
extern void weapon_mod_menu_apply_omega_mod(void);
extern s32 weapon_mod_menu_omega_mod_selectable(s32 level);
extern void weapon_mod_menu_move_omega_cursor(s32 next);
extern void weapon_mod_menu_return_to_weapons(void);
extern void ui_play_sound(s32 id);
extern void weapon_mod_menu_move_weapon_cursor(s32 next);
extern void weapon_mod_menu_enter_omega_mods(void);

/* Handles the omega mod phase: sets the button labels and acts on the menu event, including
   moving between selectable mods and applying one. */
void weapon_mod_menu_update_omega_mods(void)
{
    s32 lowest;
    s32 highest;
    State *menu;

    if (omega_mod_hint_record[0] != 0) {
        message_voice_play_once(0x2FA8, 0x67D);
        message_voice_play_once(0x2FA9, 0x67E);
        message_voice_play_once(0x2FAA, 0x67F);
        message_voice_play_once(0x2966, 0x2DD);
    }
    lowest = 0;
    menu = (State *)((u32)weapon_mod_menus + (u32)gui_context_current_pal() * 0x74u);
    highest = 9;
    switch (ui_take_menu_button(6)) {
    case 13:
        weapon_mod_menu_exit();
        break;
    case 1:
        weapon_mod_menu_apply_omega_mod();
    case 2:
    refresh:
        weapon_mod_menu_return_to_weapons();
        break;
    case 7:
        while (lowest < 9 && !weapon_mod_menu_omega_mod_selectable(lowest)) {
            lowest++;
        }
        if (lowest < menu->omega_cursor) {
            weapon_mod_menu_move_omega_cursor(1);
        } else {
            goto refresh;
        }
        break;
    case 8:
        while (highest >= 0 && !weapon_mod_menu_omega_mod_selectable(highest)) {
            highest--;
        }
        if (menu->omega_cursor < highest) {
            weapon_mod_menu_move_omega_cursor(0);
        } else {
            ui_play_sound(4);
        }
        break;
    case 9:
    case 10:
        weapon_mod_menu_move_weapon_cursor(1);
        weapon_mod_menu_enter_omega_mods();
        break;
    case 11:
    case 12:
        weapon_mod_menu_move_weapon_cursor(0);
        weapon_mod_menu_enter_omega_mods();
        break;
    }
}
