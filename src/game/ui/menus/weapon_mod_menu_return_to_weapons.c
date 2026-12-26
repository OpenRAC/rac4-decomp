#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 text_get(s32);
extern void ui_play_sound(s32 arg0);
extern void ui_box_hide(s32 a, s32 b);
extern void ui_box_set_corners(s32 arg0, s32 arg1, s32 arg2);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void weapon_mod_menu_unhighlight_alpha_mod(void);
extern void weapon_mod_menu_unhighlight_omega_mod(void);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_context_current(void);
extern s32 D_00221888;
extern u8 weapon_mod_menus[];

/* Leaves a mod list: unhighlights the current mod of the active tab, plays sound 8, returns to
   phase 1 and sets flag bit 7. */
void weapon_mod_menu_return_to_weapons(void) {
    s32 context = gui_context_current();
    u8 *menu = weapon_mod_menus + context * 0x74;
    s32 tab;
    ui_box_set_corners(context, 0, 1);
    ui_box_set_corners(context, 1, 1);
    ui_box_hide(context, 2);
    ui_box_hide(context, 3);
    tab = *(s32 *)(menu + 0x10);
    switch (tab) {
    case 1:
        weapon_mod_menu_unhighlight_omega_mod();
        gui_element_set_text(ui_id_offset(&D_00221888, 0x51), (const char *)text_get(0x304F));
        break;
    case 2:
        weapon_mod_menu_unhighlight_alpha_mod();
        gui_element_set_text(ui_id_offset(&D_00221888, 0x50), (const char *)text_get(0x304E));
        break;
    }
    ui_play_sound(8);
    *(s32 *)menu = 1;
    *(s32 *)(menu + 8) |= 0x80;
}
