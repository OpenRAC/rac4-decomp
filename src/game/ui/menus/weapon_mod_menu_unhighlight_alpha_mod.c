#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct WeaponModMenu {
    u8 pad0[0x18];
    s32 alpha_cursor;
    u8 pad1C[0x58 - 0x1C];
    s8 slot_mods[10];
    u8 pad62[0x74 - 0x62];
} WeaponModMenu;

typedef struct WeaponModWidgets {
    s32 icon_element;
    s32 unk4;
} WeaponModWidgets;

extern WeaponModMenu weapon_mod_menus[];
extern s32 D_00221888;
extern WeaponModWidgets weapon_mod_menu_alpha_widgets[];
extern s32 weapon_mod_menu_alpha_count_widgets[];
extern WeaponModWidgets weapon_mod_menu_weapon_mod_icons[];
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_set_color(s32, u32);
extern s32 gui_context_current(void);

/* Gives the current alpha mod's widgets, and every weapon mod slot holding that mod, the normal
   color. */
void weapon_mod_menu_unhighlight_alpha_mod(void) {
    WeaponModMenu *menu;
    s32 i;

    menu = &weapon_mod_menus[gui_context_current()];
    gui_element_set_color(ui_id_offset(&D_00221888, weapon_mod_menu_alpha_widgets[menu->alpha_cursor].icon_element), 0x80808080);
    gui_element_set_color(ui_id_offset(&D_00221888, weapon_mod_menu_alpha_count_widgets[menu->alpha_cursor]), 0x80808080);
    for (i = 0; i < 10; i++) {
        if (menu->slot_mods[i] == menu->alpha_cursor + 1) {
            gui_element_set_color(ui_id_offset(&D_00221888, weapon_mod_menu_weapon_mod_icons[i].icon_element), 0x80808080);
        }
    }
}
