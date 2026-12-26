#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    char pad[0xC];
    s32 selection;
    char tail[0x64];
} State;
typedef struct {
    s32 first, second, third;
} Resource;
extern State weapon_mod_menus[];
extern Resource weapon_mod_menu_weapon_widgets[];
extern s32 D_00221880;
extern s32 gui_context_current(void), ui_id_offset(s32 *, s32);
extern u32 weapon_mod_menu_weapon_slot_color(s32, s32);
extern s32 gui_element_set_color(s32, u32);
extern void ui_box_set_rect_from_element(s32, s32, s32, s32);
/* Gives the selected weapon slot widget its highlighted color and attaches the cursor to it. */
void weapon_mod_menu_highlight_weapon(void)
{
    s32 slot = weapon_mod_menus[gui_context_current()].selection;
    s32 widget = ui_id_offset(&D_00221880, weapon_mod_menu_weapon_widgets[slot].first);
    gui_element_set_color(widget, weapon_mod_menu_weapon_slot_color(slot, 1));
    {
        s32 context = gui_context_current();
        ui_box_set_rect_from_element(context, 0, ui_id_offset(&D_00221880, weapon_mod_menu_weapon_widgets[slot].second), 0);
    }
}
