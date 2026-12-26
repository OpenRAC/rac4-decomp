#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct WeaponModWidgets { s32 icon_element; s32 frame_element; } WeaponModWidgets;
typedef struct OmegaModDef { u8 pad0[0x22]; s16 name_text; } OmegaModDef;
extern s32 text_get(s32);
extern void ui_box_set_rect_from_element(s32, s32, s32, s32);
extern s32 ui_id_offset(s32 *, s32);
extern void gui_element_set_text(s32, s32);
extern s32 gui_element_set_color(s32, u32);
extern s32 gui_context_current(void);
extern OmegaModDef *omega_mod_def_get(s32);
extern WeaponModWidgets weapon_mod_menu_omega_widgets[];
extern s32 D_221888;
extern u8 weapon_mod_menus_short[];
/* Highlights the current omega mod widget, attaches the cursor to it and shows the mod's name,
   or string 0x34B6 for entry 0. */
void weapon_mod_menu_highlight_omega_mod(void) {
    s32 first;
    s32 second;
    s32 context = gui_context_current();
    u8 *menu = context * 0x74 + weapon_mod_menus_short;
    ui_box_set_rect_from_element(context, 2, ui_id_offset(&D_221888, weapon_mod_menu_omega_widgets[*(s32 *)(menu + 0x14)].frame_element), 0);
    gui_element_set_color(ui_id_offset(&D_221888, weapon_mod_menu_omega_widgets[*(s32 *)(menu + 0x14)].icon_element), 0x80D0D0D0);
    if (*(s32 *)(menu + 0x14) > 0) {
        first = ui_id_offset(&D_221888, 0x51);
        gui_element_set_text(first, text_get(omega_mod_def_get(*(s32 *)(menu + 0x14))->name_text));
        return;
    }
    second = ui_id_offset(&D_221888, 0x51);
    gui_element_set_text(second, text_get(0x34B6));
}
