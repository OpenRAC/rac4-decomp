#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 shop_menu_widgets_short;
extern void gui_context_select(s32);
extern s32 gui_context_current(void);
extern void gui_group_insert_element_before(s32, s32, s32);
extern void gui_group_remove_element(s32, s32);

// Under a temporarily switched owner (slot, or 4 when mode is nonzero) compute
// two packed ids from slot and offset, pass them to `gui_group_remove_element`, run
// `gui_group_insert_element_before` with param_a, the second id and param_b, then restore the
// owner.
void ui_box_attach_before(s32 slot, s32 offset, s32 param_a, s32 param_b, s32 mode) {
    s32 slot_bits;
    s32 second_id;
    s32 offset_bits;
    s32 first_id;
    s32 saved_owner;
    saved_owner = gui_context_current();
    gui_context_select((mode == 0) ? slot : 4);
    offset_bits = (offset << 3) + 0x100001;
    slot_bits = slot << 6;
    first_id = slot_bits + 0x100001;
    second_id = slot_bits + offset_bits + 1;
    gui_group_remove_element(first_id, second_id);
    gui_group_insert_element_before(param_a, second_id, param_b);
    gui_context_select(saved_owner);
}
