#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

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

extern u16 D_001F628C[];
extern Menu weapon_mod_menus[];
extern Item D_003D21F0[];
extern s32 D_00221980;
extern void func_0045E478(s32, s32);
extern s32 func_00506BB8(void);
extern s32 func_00499120(s32);
extern s32 func_00499118(void);
extern s32 func_00498518(s32);
extern s32 func_00498F30(s32, s32);
extern s32 func_004A2798(s32 *, s32);
extern s32 func_005061B0(s32, f32 *, f32 *, f32 *, f32 *);
extern void func_005052D0(s32, f32, f32);
extern s32 func_00506000(s32, s32);
extern u32 func_004C3D08(s32, s32);
extern s32 func_005063C0(s32, u32);
extern void func_004985F0(s32);
extern void func_004C52B8(void);
extern void weapon_mod_menu_move_tab(s32);
extern void func_004C4C70(void);
extern void weapon_mod_menu_move_weapon_cursor(s32);
extern void func_004C52E0(void);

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

    if (D_001F628C[0]) {
        func_0045E478(0x2FAD, 0x682);
        func_0045E478(0x2FAE, 0x683);
    } else {
        func_0045E478(0x2FA3, 0x678);
        func_0045E478(0x2FA4, 0x679);
        func_0045E478(0x2FA5, 0x67A);
        func_0045E478(0x2FA6, 0x67B);
        func_0045E478(0x2FA7, 0x67C);
    }
    menu = &weapon_mod_menus[func_00506BB8()];
    switch (func_00499120(6)) {
    case 1:
        if (menu->tab) {
            func_004C4C70();
        } else {
            event_slot = func_00499118();
            if (!func_00498F30(event_slot, func_00498518(menu->weapon_slot))) {
                func_004985F0(4);
            } else {
                func_005061B0(func_004A2798(&D_00221980, D_003D21F0[menu->weapon_slot].id), &x, &y, &z, &z);
                func_005052D0(func_004A2798(&D_00221980, event_slot + 0xDC), x, y);
                func_00506000(func_004A2798(&D_00221980, event_slot + 0xDC), 1);
                for (slot = 0; slot < 10; slot++) {
                    widget = func_004A2798(&D_00221980, D_003D21F0[slot].id);
                    func_005063C0(widget, func_004C3D08(slot, slot == menu->weapon_slot));
                }
                func_004985F0(0x21);
            }
        }
        break;
    case 2:
        func_004C52B8();
        break;
    case 5:
        weapon_mod_menu_move_tab(1);
        break;
    case 6:
        weapon_mod_menu_move_tab(0);
        break;
    case 7:
        if (menu->tab) {
            func_004985F0(4);
        } else {
            weapon_mod_menu_move_weapon_cursor(1);
        }
        break;
    case 8:
        if (menu->tab) {
            func_004C4C70();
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
        func_004C52E0();
        break;
    }
}
