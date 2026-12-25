#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* If the object supports `gui_element_type` (checked with the method at +0x14 of its +8 table), store the float at +0x1C into *out_width and the float at +0x20 into *out_height and return 1; otherwise return 0. */
extern s32 gui_element_type;
/* If the element is a plain element (type id `gui_element_type`), writes its width and height to the two
   outputs and returns 1; otherwise returns 0. */
s32 gui_base_get_size(void *element, f32 *out_width, f32 *out_height) {
    u8 *object = element;
    u8 *vtable = *(u8 **)(object + 8);
    s32 (*is_type)(void *, s32) = *(s32 (**)(void *, s32))(vtable + 0x14);
    if (is_type(element, gui_element_type) != 0) {
        *out_width = *(f32 *)(object + 0x1C);
        *out_height = *(f32 *)(object + 0x20);
        return 1;
    }
    return 0;
}
