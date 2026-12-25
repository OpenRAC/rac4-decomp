#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* If the object supports `gui_text_box_type` (checked with the method at +0x14 of its +8 table), store the float at +0x14 into *out_x and the float at +0x18 into *out_y and return 1; otherwise return 0. */
extern s32 gui_text_box_type;
/* If the element is a text box (type id `gui_text_box_type`), writes its position to the two outputs and
   returns 1; otherwise returns 0. */
s32 gui_text_box_get_position(void *element, f32 *out_x, f32 *out_y) {
    u8 *object = element;
    u8 *vtable = *(u8 **)(object + 8);
    s32 (*is_type)(void *, s32) = *(s32 (**)(void *, s32))(vtable + 0x14);
    if (is_type(element, gui_text_box_type) != 0) {
        *out_x = *(f32 *)(object + 0x14);
        *out_y = *(f32 *)(object + 0x18);
        return 1;
    }
    return 0;
}
