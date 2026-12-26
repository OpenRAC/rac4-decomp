#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct WeaponModWidgets { s32 icon_element; s32 f4; } WeaponModWidgets;
extern s32 ui_id_offset(s32 *, s32);
extern s32 weapon_mod_menu_omega_mod_color(s32);
extern void gui_element_set_color(s32, s32);
extern s32 gui_context_current(void);
extern WeaponModWidgets weapon_mod_menu_omega_widgets[];
extern s32 D_221888;
extern u8 weapon_mod_menus_short[];

/* Passes the owner's `weapon_mod_menu_omega_widgets` entry (via `ui_id_offset`) and `weapon_mod_menu_omega_mod_color`'s value to `gui_element_set_color`. */
void weapon_mod_menu_unhighlight_omega_mod(void) {
    s32 owner = gui_context_current();
    u8 *root = owner * 0x74 + weapon_mod_menus_short;
    gui_element_set_color(ui_id_offset(&D_221888, weapon_mod_menu_omega_widgets[*(s32 *)(root + 0x14)].icon_element), weapon_mod_menu_omega_mod_color(*(s32 *)(root + 0x14)));
}
