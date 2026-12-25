#include "common.h"
#include "names/game.h"

extern u8 D_221650;
extern u8 func_00498100(s32);
extern s32 ui_id_offset(void *, s32);
extern s32 func_004A89E8(s32);
extern void gui_element_set_visible(s32, s32);
extern void gui_element_set_color(s32, s32);
extern void gui_element_set_image_index(s32, u16);
extern s32 gui_context_current(void);
extern void *weapon_def_get(s32, s32);

// Set up slot arg0 for the current owner: when kind is zero only call
// `gui_element_set_visible` (slot, 0); otherwise enable it when func_00498100(owner) is
// zero or the slot equals `ui_id_offset` (&D_221650, 0x33), then run
// `gui_element_set_visible`, `gui_element_set_color` and `gui_element_set_image_index` with the lookups for kind.
void func_004A8B10(s32 slot, s32 kind) {
    s32 index = gui_context_current();
    s32 enabled;
    if (kind == 0) {
        gui_element_set_visible(slot, 0);
        return;
    }
    enabled = 0;
    if (func_00498100(index) == 0 || slot == ui_id_offset(&D_221650, 0x33)) enabled = 1;
    gui_element_set_visible(slot, enabled);
    gui_element_set_color(slot, func_004A89E8(kind));
    gui_element_set_image_index(slot, *(u16 *)((u8 *)weapon_def_get(kind, 0) + 0x36));
}
