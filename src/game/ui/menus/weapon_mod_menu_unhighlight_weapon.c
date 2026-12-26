#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* Looks up the record for the current owner in `weapon_mod_menus_short`, takes a value from `weapon_mod_menu_weapon_widgets` and D_221880, and passes the results to `gui_element_set_color`. */
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern u32 weapon_mod_menu_weapon_slot_color(s32 a0, s32 a1);
extern void gui_element_set_color(s32, s32);
extern s32 gui_context_current(void);
typedef struct { s32 element_id; s32 f4; s32 f8; } WeaponModWeaponWidget;
typedef struct { u8 pad[0xC]; s32 weapon_slot; u8 pad2[0x74 - 0x10]; } WeaponModMenu;
extern WeaponModWeaponWidget weapon_mod_menu_weapon_widgets[];
extern s32 D_221880[];
extern WeaponModMenu weapon_mod_menus_short[];

/* Gives the selected weapon slot widget its unhighlighted color. */
void weapon_mod_menu_unhighlight_weapon(void) {
    s32 widget;
    s32 slot;

    slot = weapon_mod_menus_short[gui_context_current()].weapon_slot;
    widget = ui_id_offset(D_221880, weapon_mod_menu_weapon_widgets[slot].element_id);
    gui_element_set_color(widget, weapon_mod_menu_weapon_slot_color(slot, 0));
}
