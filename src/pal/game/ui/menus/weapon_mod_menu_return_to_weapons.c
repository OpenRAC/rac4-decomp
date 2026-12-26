#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
typedef struct {
    s32 mode, a, flags, b, selection;
    char rest[0x60];
} State;
extern State weapon_mod_menus[];
extern s32 D_00221988;
extern s32 gui_context_current_pal(void), ui_id_offset_pal(s32 *, s32), gui_element_set_text(s32, const char *);
extern const char *text_get(s32);
extern void ui_box_set_corners_pal(s32, s32, s32), ui_box_hide_pal(s32, s32), weapon_mod_menu_unhighlight_omega_mod(void), weapon_mod_menu_unhighlight_alpha_mod(void), ui_play_sound(s32);
/* Leaves a mod list: unhighlights the current mod of the active tab, plays sound 8, returns to
   phase 1 and sets flag bit 7. */
void weapon_mod_menu_return_to_weapons(void)
{
    s32 index = gui_context_current_pal();
    State *p = weapon_mod_menus + index;
    ui_box_set_corners_pal(index, 0, 1);
    ui_box_set_corners_pal(index, 1, 1);
    ui_box_hide_pal(index, 2);
    ui_box_hide_pal(index, 3);
    switch (p->selection) {
    case 1: {
        s32 handle;
        weapon_mod_menu_unhighlight_omega_mod();
        handle = ui_id_offset_pal(&D_00221988, 0x51);
        gui_element_set_text(handle, text_get(0x304F));
    } break;
    case 2: {
        s32 handle;
        weapon_mod_menu_unhighlight_alpha_mod();
        handle = ui_id_offset_pal(&D_00221988, 0x50);
        gui_element_set_text(handle, text_get(0x304E));
    } break;
    }
    ui_play_sound(8);
    p->mode = 1;
    p->flags |= 0x80;
}
