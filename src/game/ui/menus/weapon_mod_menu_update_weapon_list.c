/* cflags: */
/* C from the PAL source src/pal/game/ui/menus/weapon_mod_menu_update_weapon_list.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Menu {
    u8 pad0[0xC];
    s32 weapon_slot;
    s32 tab;
    u8 pad14[0x60];
} Menu;

typedef struct Item {
    s32 id;
    u8 pad4[0x8];
} Item;

extern u16 D_001F620C[];
extern Menu weapon_mod_menus[];
extern Item weapon_mod_menu_weapon_widgets[];
extern s32 D_00221880;
extern void message_voice_play_once(s32, s32);
extern s32 gui_context_current(void);
extern s32 ui_take_menu_button(s32);
extern s32 ui_menu_input_player_get(void);
extern s32 weapon_menu_slot_get_weapon(s32);
extern s32 ui_player_try_equip_weapon(s32, s32);
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_get_rect(s32, f32 *, f32 *, f32 *, f32 *);
extern void gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_visible(s32, s32);
extern u32 weapon_mod_menu_weapon_slot_color(s32, s32);
extern s32 gui_element_set_color(s32, u32);
extern void ui_play_sound(s32);
extern void weapon_mod_menu_close_screen(void);
extern void weapon_mod_menu_move_tab(s32);
extern void weapon_mod_menu_enter_mods(void);
extern void weapon_mod_menu_move_weapon_cursor(s32);
extern void weapon_mod_menu_exit(void);

// Per-frame update of a list menu: sets its labels and, for each list
// event, moves the cursor and recolours the entries or calls the handler.
void weapon_mod_menu_update_weapon_list(void)
{
    Menu *menu;
    s32 event_slot;
    s32 slot;
    s32 widget;
    f32 x;
    f32 y;
    f32 z;

    if (D_001F620C[0]) {
        message_voice_play_once(0x2FAD, 0x682);
        message_voice_play_once(0x2FAE, 0x683);
    } else {
        message_voice_play_once(0x2FA3, 0x678);
        message_voice_play_once(0x2FA4, 0x679);
        message_voice_play_once(0x2FA5, 0x67A);
        message_voice_play_once(0x2FA6, 0x67B);
        message_voice_play_once(0x2FA7, 0x67C);
    }
    menu = &weapon_mod_menus[gui_context_current()];
    switch (ui_take_menu_button(6)) {
    case 1:
        if (menu->tab) {
            weapon_mod_menu_enter_mods();
        } else {
            event_slot = ui_menu_input_player_get();
            if (!ui_player_try_equip_weapon(event_slot, weapon_menu_slot_get_weapon(menu->weapon_slot))) {
                ui_play_sound(4);
            } else {
                gui_element_get_rect(ui_id_offset(&D_00221880, weapon_mod_menu_weapon_widgets[menu->weapon_slot].id), &x, &y, &z, &z);
                gui_element_set_position(ui_id_offset(&D_00221880, event_slot + 0xDC), x, y);
                gui_element_set_visible(ui_id_offset(&D_00221880, event_slot + 0xDC), 1);
                for (slot = 0; slot < 10; slot++) {
                    widget = ui_id_offset(&D_00221880, weapon_mod_menu_weapon_widgets[slot].id);
                    gui_element_set_color(widget, weapon_mod_menu_weapon_slot_color(slot, slot == menu->weapon_slot));
                }
                ui_play_sound(0x21);
            }
        }
        break;
    case 2:
        weapon_mod_menu_close_screen();
        break;
    case 5:
        weapon_mod_menu_move_tab(1);
        break;
    case 6:
        weapon_mod_menu_move_tab(0);
        break;
    case 7:
        if (menu->tab) {
            ui_play_sound(4);
        } else {
            weapon_mod_menu_move_weapon_cursor(1);
        }
        break;
    case 8:
        if (menu->tab) {
            weapon_mod_menu_enter_mods();
        } else {
            weapon_mod_menu_move_weapon_cursor(0);
        }
        break;
    case 9:
    case 10:
        weapon_mod_menu_move_weapon_cursor(1);
        break;
    case 11:
    case 12:
        weapon_mod_menu_move_weapon_cursor(0);
        break;
    case 13:
        weapon_mod_menu_exit();
        break;
    }
}
