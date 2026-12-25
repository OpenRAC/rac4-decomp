#include "common.h"
#include "names/game.h"

extern u8 D_00306F2C[];
extern u8 D_003070D8[];
extern void func_0049BAB0(s32, s32);
extern void gui_element_get_position(s32, void *, f32 *);
extern void gui_context_select(s32 a);
extern s32 gui_context_current(void);
extern s32 gui_group_append_element(u32 id, s32 amount);
extern s32 gui_group_remove_element(u32 id, u32 child);

/* Detaches a box from a GUI element, putting it back under the context's box root, shifting its
   position to match and redrawing it. */
void func_0049C4B0(s32 context, s32 box_index, s32 parent_id, s32 mode) {
    f32 pos[2];
    s32 saved_owner;
    s32 slot_bits;
    s32 first_id;
    s32 second_id;
    s32 base;
    s32 shared;
    u8 *box;

    shared = 4;
    saved_owner = gui_context_current();
    gui_context_select((mode != 0) ? shared : context);
    if (context == shared) {
        box = D_00306F2C + box_index * 0x34;
    } else {
        box = D_003070D8 + (context << 9) + box_index * 0x34;
    }
    gui_element_get_position(parent_id, &pos[0], &pos[1]);
    slot_bits = context << 6;
    base = 0x100001;
    first_id = slot_bits + base;
    *(f32 *)(box + 0x14) += pos[0];
    *(f32 *)(box + 0x18) += pos[1];
    gui_element_get_position(first_id, &pos[0], &pos[1]);
    second_id = slot_bits + ((box_index << 3) + base) + 1;
    *(f32 *)(box + 0x14) -= pos[0];
    *(f32 *)(box + 0x18) -= pos[1];
    gui_group_remove_element(parent_id, second_id);
    gui_group_append_element(first_id, second_id);
    gui_context_select(saved_owner);
    func_0049BAB0(context, box_index);
}
