#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    char pad[0x10];
    s32 tab;
    char tail[0x74 - 0x14];
} WeaponModMenu;
typedef struct {
    s32 first, second;
} Resource;
extern WeaponModMenu weapon_mod_menus_short[];
extern Resource weapon_mod_menu_tab_elements[];
extern s32 D_221880;
extern s32 gui_context_current(void), ui_id_offset(s32 *, s32);
extern s32 gui_element_set_color(s32, u32);
extern void ui_box_set_rect_from_element(s32, s32, s32, s32);
/* Gives the current tab's widget the highlight color and attaches the second cursor to it. */
void weapon_mod_menu_highlight_tab(void)
{
    s32 tab = weapon_mod_menus_short[gui_context_current()].tab;
    s32 context;
    gui_element_set_color(ui_id_offset(&D_221880, weapon_mod_menu_tab_elements[tab].first), 0x80D0D0D0);
    context = gui_context_current();
    ui_box_set_rect_from_element(context, 1, ui_id_offset(&D_221880, weapon_mod_menu_tab_elements[tab].second), 0);
}
