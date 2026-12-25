#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_image_type;
extern void gui_element_set_alignment(void *, s32, s32);

/* If the element is an image (type id `gui_image_type`), sets its horizontal and vertical alignment
   fields and returns 1; otherwise returns 0. */
s32 gui_image_set_alignment(void *element, s32 horizontal, s32 vertical) {
    u8 *object = element;
    u8 *vtable = *(u8 **)(object + 8);
    s32 (*is_type)(void *, s32) = *(s32 (**)(void *, s32))(vtable + 0x14);
    if (is_type(element, gui_image_type) != 0) {
        gui_element_set_alignment(element, horizontal, vertical);
        return 1;
    }
    return 0;
}
