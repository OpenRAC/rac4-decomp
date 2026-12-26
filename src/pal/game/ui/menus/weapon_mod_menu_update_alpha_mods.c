#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct State {
    u8 prefix[0x18];
    s32 alpha_cursor;
} State;
extern u16 D_001F628C[];
extern u8 weapon_mod_menus[];
extern s32 message_voice_play_once(s16 message, s16 id);
extern s32 gui_context_current_pal(void);
extern s32 ui_take_menu_button(s32 mode);
extern void weapon_mod_menu_exit(void);
extern void weapon_mod_menu_install_selected_alpha_mod(void);
extern void weapon_mod_menu_uninstall_alpha_mod(void);
extern void func_004C5020(void);
extern s32 weapon_mod_menu_alpha_mod_selectable(s32 level);
extern void weapon_mod_menu_move_alpha_cursor(s32 next);
extern void weapon_mod_menu_return_to_weapons(void);
extern void ui_play_sound(s32 id);
extern void weapon_mod_menu_move_weapon_cursor(s32 next);
extern void weapon_mod_menu_enter_alpha_mods(void);

/* Handles the alpha mod phase: sets the button labels and acts on the menu event, including
   moving to the previous or next selectable mod and installing one. */
void weapon_mod_menu_update_alpha_mods(void)
{
    s32 lowest;
    s32 highest;
    State *menu;

    if (D_001F628C[0] != 0) {
        message_voice_play_once(0x2FAF, 0x684);
        message_voice_play_once(0x2FB0, 0x685);
        message_voice_play_once(0x2FB1, 0x686);
    }
    lowest = 0;
    menu = (State *)((u32)weapon_mod_menus + (u32)gui_context_current_pal() * 0x74u);
    highest = 7;
    switch (ui_take_menu_button(6)) {
    case 13:
        weapon_mod_menu_exit();
        break;
    case 1:
        weapon_mod_menu_install_selected_alpha_mod();
        break;
    case 3:
        weapon_mod_menu_uninstall_alpha_mod();
        break;
    case 4:
        func_004C5020();
        break;
    case 7:
        while (lowest < 8 && !weapon_mod_menu_alpha_mod_selectable(lowest)) {
            lowest++;
        }
        if (lowest < menu->alpha_cursor) {
            weapon_mod_menu_move_alpha_cursor(1);
            break;
        }
    case 2:
        weapon_mod_menu_return_to_weapons();
        break;
    case 8:
        while (highest >= 0 && !weapon_mod_menu_alpha_mod_selectable(highest)) {
            highest--;
        }
        if (menu->alpha_cursor < highest) {
            weapon_mod_menu_move_alpha_cursor(0);
        } else {
            ui_play_sound(4);
        }
        break;
    case 9:
    case 10:
        weapon_mod_menu_move_weapon_cursor(1);
        weapon_mod_menu_enter_alpha_mods();
        break;
    case 11:
    case 12:
        weapon_mod_menu_move_weapon_cursor(0);
        weapon_mod_menu_enter_alpha_mods();
        break;
    }
}
