#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* If the object supports `gui_text_type` (checked with the method at +0x14 of its +8 table), call `gui_element_set_alignment` with the object and the two arguments and return 1; otherwise return 0. */
extern void gui_element_set_alignment(void *arg0, s32 arg1, s32 arg2);
extern s32 gui_text_type;
/* If the element is a text element (type id `gui_text_type`), sets its horizontal and vertical
   alignment fields and returns 1; otherwise returns 0. */
s32 gui_text_set_alignment(void *element, s32 horizontal, s32 vertical) {
    u8 *object = element;
    u8 *vtable = *(u8 **)(object + 8);
    s32 (*is_type)(void *, s32) = *(s32 (**)(void *, s32))(vtable + 0x14);
    if (is_type(element, gui_text_type) != 0) {
        gui_element_set_alignment(element, horizontal, vertical);
        return 1;
    }
    return 0;
}
