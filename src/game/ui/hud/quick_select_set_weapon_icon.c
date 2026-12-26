#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 quick_select_widgets_short;
extern u8 ui_player_get_weapon_override(s32);
extern s32 ui_id_offset(void *, s32);
extern s32 quick_select_weapon_color(s32);
extern void gui_element_set_visible(s32, s32);
extern void gui_element_set_color(s32, s32);
extern void gui_element_set_image_index(s32, u16);
extern s32 gui_context_current(void);
extern void *weapon_def_get(s32, s32);

// Set up slot arg0 for the current owner: when kind is zero only call
// `gui_element_set_visible` (slot, 0); otherwise enable it when `ui_player_get_weapon_override`(owner) is
// zero or the slot equals `ui_id_offset` (&`quick_select_widgets_short`, 0x33), then run
// `gui_element_set_visible`, `gui_element_set_color` and `gui_element_set_image_index` with the lookups for kind.
void quick_select_set_weapon_icon(s32 slot, s32 kind) {
    s32 index = gui_context_current();
    s32 enabled;
    if (kind == 0) {
        gui_element_set_visible(slot, 0);
        return;
    }
    enabled = 0;
    if (ui_player_get_weapon_override(index) == 0 || slot == ui_id_offset(&quick_select_widgets_short, 0x33)) enabled = 1;
    gui_element_set_visible(slot, enabled);
    gui_element_set_color(slot, quick_select_weapon_color(kind));
    gui_element_set_image_index(slot, *(u16 *)((u8 *)weapon_def_get(kind, 0) + 0x36));
}
