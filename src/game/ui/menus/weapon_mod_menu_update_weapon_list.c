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
extern Item D_003D2180[];
extern s32 D_00221880;
extern void func_0045DC60(s32, s32);
extern s32 gui_context_current(void);
extern s32 func_004983E8(s32);
extern s32 func_004983E0(void);
extern s32 func_004978C0(s32);
extern s32 func_004981F8(s32, s32);
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_get_rect(s32, f32 *, f32 *, f32 *, f32 *);
extern void gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_visible(s32, s32);
extern u32 func_004C2EE0(s32, s32);
extern s32 gui_element_set_color(s32, u32);
extern void func_00497980(s32);
extern void func_004C4490(void);
extern void weapon_mod_menu_move_tab(s32);
extern void func_004C3E48(void);
extern void weapon_mod_menu_move_weapon_cursor(s32);
extern void func_004C44B8(void);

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
        func_0045DC60(0x2FAD, 0x682);
        func_0045DC60(0x2FAE, 0x683);
    } else {
        func_0045DC60(0x2FA3, 0x678);
        func_0045DC60(0x2FA4, 0x679);
        func_0045DC60(0x2FA5, 0x67A);
        func_0045DC60(0x2FA6, 0x67B);
        func_0045DC60(0x2FA7, 0x67C);
    }
    menu = &weapon_mod_menus[gui_context_current()];
    switch (func_004983E8(6)) {
    case 1:
        if (menu->tab) {
            func_004C3E48();
        } else {
            event_slot = func_004983E0();
            if (!func_004981F8(event_slot, func_004978C0(menu->weapon_slot))) {
                func_00497980(4);
            } else {
                gui_element_get_rect(ui_id_offset(&D_00221880, D_003D2180[menu->weapon_slot].id), &x, &y, &z, &z);
                gui_element_set_position(ui_id_offset(&D_00221880, event_slot + 0xDC), x, y);
                gui_element_set_visible(ui_id_offset(&D_00221880, event_slot + 0xDC), 1);
                for (slot = 0; slot < 10; slot++) {
                    widget = ui_id_offset(&D_00221880, D_003D2180[slot].id);
                    gui_element_set_color(widget, func_004C2EE0(slot, slot == menu->weapon_slot));
                }
                func_00497980(0x21);
            }
        }
        break;
    case 2:
        func_004C4490();
        break;
    case 5:
        weapon_mod_menu_move_tab(1);
        break;
    case 6:
        weapon_mod_menu_move_tab(0);
        break;
    case 7:
        if (menu->tab) {
            func_00497980(4);
        } else {
            weapon_mod_menu_move_weapon_cursor(1);
        }
        break;
    case 8:
        if (menu->tab) {
            func_004C3E48();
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
        func_004C44B8();
        break;
    }
}
