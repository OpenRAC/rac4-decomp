#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
/* C adapted from public RAC4 `gui_text_box_set_size` at1e460f3a; layout offsets measured per destination. */

extern s32 gui_text_box_type;

/* If the element is a text box (type id `gui_text_box_type`), stores width and height as its size and
   returns 1; otherwise returns 0. */
s32 gui_text_box_set_size(void *element, f32 width, f32 height) {
    u8 *object = element;
    u8 *vtable = *(u8 **)(object + 8);
    s32 (*is_type)(void *, s32) = *(s32 (**)(void *, s32))(vtable + 0x14);
    if (is_type(element, gui_text_box_type) != 0) {
        *(f32 *)(object + 0x1C) = width;
        *(f32 *)(object + 0x20) = height;
        return 1;
    }
    return 0;
}
